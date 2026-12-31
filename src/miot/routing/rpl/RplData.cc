// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/routing/rpl/Rpl.h"
#include "miot/linklayer/lowpan/LowpanNativeBoundary.h"
#include "inet/common/ProtocolTag_m.h"
#include "inet/common/packet/Message.h"
#include "inet/common/packet/chunk/BytesChunk.h"
#include "inet/linklayer/common/InterfaceTag_m.h"
#include "inet/networklayer/common/Icmpv6ErrorTag_m.h"
#include "inet/networklayer/common/L3AddressTag_m.h"
#include "inet/networklayer/common/L3Tools.h"
#include "inet/networklayer/contract/ipv6/Ipv6Consts.h"
#include "inet/networklayer/ipv6/Ipv6Header.h"
#include "inet/networklayer/ipv6/Ipv6InterfaceData.h"

namespace inet::rpl {

using Bytes = std::vector<uint8_t>;
static constexpr uint8_t DOWN = 0x80, RANK_ERROR = 0x40, FORWARDING_ERROR = 0x20;

static Ipv6Address linkLocal(Ipv6Address address)
{
    address.setPrefix(Ipv6Address("fe80::"), 64);
    return address;
}

// Follow only active parent advertisements. An incomplete chain is not a
// direct route, even when the link domain has an address mapping for it.
std::vector<Ipv6Address> Rpl::sourceRoute(Ipv6Address target) const
{
    std::vector<Ipv6Address> reverse;
    while (target != global) {
        auto it = paths.find(target);
        if (it == paths.end() || it->second.expires <= simTime() || reverse.size() >= 128 ||
                std::find(reverse.begin(), reverse.end(), target) != reverse.end())
            return {};
        reverse.push_back(target);
        target = it->second.next;
    }
    return {reverse.rbegin(), reverse.rend()};
}

static uint8_t octet(const Ipv6Address& address, int i)
{
    return address.words()[i / 4] >> (24 - 8 * (i % 4));
}

struct SegmentResult {
    bool valid;
    int problemOffset = -1; // Byte within RH3, or no Parameter Problem.
};

// RFC 6554 sections 3 and 4. Prefix octets are implicit in the current
// IPv6 destination. Swap in place so the reverse portion remains on wire.
static SegmentResult advanceSegment(Bytes& bytes, Ipv6Address& destination,
        const Ipv6RoutingTable *localTable, Ipv6Address *finalDestination = nullptr)
{
    int intermediate = bytes[4] >> 4, final = bytes[4] & 15, padding = bytes[5] >> 4;
    int length = 8 * bytes[1] - padding - (16 - final);
    if (padding > 7 || (!intermediate && !final && padding) || length < 0 || length % (16 - intermediate))
        return {false};
    int count = 1 + length / (16 - intermediate);
    if (count > 255 || !destination.isGlobal())
        return {false};
    if (bytes[3] > count)
        return {false, 3};
    int offset = 8;
    bool seenLocal = false, leftLocal = false, duplicate = false;
    int loopOffset = -1;
    Ipv6Address next;
    std::set<Ipv6Address> seen{destination};
    for (int i = 0; i < count; i++) {
        int entry = offset;
        int omitted = i == count - 1 ? final : intermediate;
        auto address = destination.getPrefix(8 * omitted);
        for (int j = omitted; j < 16; ++j) {
            address.words()[j / 4] |= uint32_t(bytes[offset]) << (24 - 8 * (j % 4));
            if (i == count - bytes[3])
                bytes[offset] = octet(destination, j);
            ++offset;
        }
        if (!address.isGlobal())
            return {false};
        if (!seen.insert(address).second)
            duplicate = true;
        // The loop test concerns the address vector before the swap.
        // A quoted route belongs to the reporting router, not this node.
        if (localTable && bytes[3]) {
            if (localTable->isLocalAddress(address)) {
                if (leftLocal && loopOffset < 0)
                    loopOffset = entry;
                seenLocal = true;
            }
            else if (seenLocal)
                leftLocal = true;
        }
        if (finalDestination && i == count - 1)
            *finalDestination = bytes[3] ? address : destination;
        if (i == count - bytes[3])
            next = address;
    }
    if (duplicate || loopOffset >= 0)
        return {false, loopOffset};
    if (bytes[3]) {
        --bytes[3];
        destination = next;
    }
    return {true};
}

static void replaceExtensions(Packet *packet, B remove, const Bytes& extensions,
        IpProtocolId protocol, const Ipv6Address& destination)
{
    packet->trim();
    auto header = removeNetworkProtocolHeader<Ipv6Header>(packet);
    if (remove != B(0))
        packet->eraseAtFront(remove);
    if (!extensions.empty())
        packet->insertAtFront(makeShared<BytesChunk>(extensions));
    header->setPayloadLength(B(packet->getDataLength()));
    header->setProtocolId(protocol);
    header->setDestAddress(destination);
    insertNetworkProtocolHeader(packet, Protocol::ipv6, header);
}

void Rpl::reportSourceRouteError(Packet *packet, B extensions, IpProtocolId protocol, RouteError reason, int problemOffset)
{
    // RFC 4443 section 2.4. This profile originates RH3 only at the root,
    // for UDP or ICMPv6. Never respond to errors, redirects or broadcasts.
    auto ingress = packet->findTag<LowpanAddressInd>();
    auto header = packet->peekAtFront<Ipv6Header>();
    if (root || preferred.isUnspecified() || header->getSrcAddress() != dodag || !dodag.isGlobal() ||
            !ingress || ingress->getDestAddress().isBroadcast())
        return;
    if (protocol == IP_PROT_IPv6_ICMP) {
        if (header->getPayloadLength() < extensions + ICMPv6_HEADER_BYTES)
            return;
        auto type = packet->peekDataAt<BytesChunk>(IPv6_HEADER_BYTES + extensions, B(1))->getBytes()[0];
        if (type < 128 || type == ICMPv6_REDIRECT)
            return;
    }
    else if (protocol != IP_PROT_UDP)
        return;
    // Allow bursts, bounded here to four errors in any one-second window.
    while (!recentRouteErrors.empty() && simTime() - recentRouteErrors.front() >= 1)
        recentRouteErrors.pop_front();
    if (recentRouteErrors.size() >= 4)
        return;
    recentRouteErrors.push_back(simTime());

    Packet *response;
    if (reason == RouteError::InvalidHeader) {
        auto error = makeShared<Icmpv6ParamProblemMsg>();
        error->setCode(ERROREOUS_HDR_FIELD);
        // RFC 4443 section 3.4 counts from the invoking IPv6 header.
        error->setPointer(IPv6_HEADER_BYTES.get() + 8 + problemOffset);
        error->setChecksumMode(CHECKSUM_COMPUTED);
        response = new Packet("RPL parameter problem", error);
    }
    else if (reason == RouteError::HopLimit) {
        auto error = makeShared<Icmpv6TimeExceededMsg>();
        error->setCode(ND_HOP_LIMIT_EXCEEDED);
        error->setChecksumMode(CHECKSUM_COMPUTED);
        response = new Packet("RPL time exceeded", error);
    }
    else {
        auto error = makeShared<Icmpv6DestUnreachableMsg>();
        error->setCode(SOURCE_ROUTE_ERROR);
        error->setChecksumMode(CHECKSUM_COMPUTED);
        response = new Packet("RPL source route error", error);
        ++routeErrorsSent;
        EV_INFO << "Sending source route error to " << dodag << " failedHop=" << header->getDestAddress() << endl;
    }
    // Reserve room for the return RPI as well as the IPv6 and ICMPv6 headers.
    b quoteLimit = B(IPv6_MIN_MTU) - IPv6_HEADER_BYTES - B(8) - ICMPv6_HEADER_BYTES;
    response->insertAtBack(packet->peekDataAt(b(0), std::min(packet->getDataLength(), quoteLimit)));
    auto addresses = response->addTag<L3AddressReq>();
    addresses->setSrcAddress(global);
    addresses->setDestAddress(dodag);
    controlBytes += response->getDataLength().get<B>();
    send(response, "out");
}

bool Rpl::processSourceRouteError(Packet *packet, const Ipv6Address& sender)
{
    // The quote can be truncated after RH3. Check this instance's downward
    // RPI and the complete route before reporting the failed destination.
    const B payload = ICMPv6_HEADER_BYTES + IPv6_HEADER_BYTES;
    if (packet->getDataLength() < payload + B(16))
        return false;
    auto header = packet->peekDataAt<Ipv6Header>(ICMPv6_HEADER_BYTES, IPv6_HEADER_BYTES, Chunk::PF_ALLOW_INCORRECT);
    if (header->isIncorrect() || header->getSrcAddress() != global || header->getProtocolId() != IP_PROT_IPv6EXT_HOP)
        return false;
    auto rpi = packet->peekDataAt<BytesChunk>(payload, B(8))->getBytes();
    if (rpi[0] != IP_PROT_IPv6EXT_ROUTING || rpi[1] != 0 || (rpi[2] != 0x63 && rpi[2] != 0x23) ||
            rpi[3] != 4 || !(rpi[4] & DOWN) || rpi[5] != instance)
        return false;
    auto fixed = packet->peekDataAt<BytesChunk>(payload + B(8), B(8))->getBytes();
    B extensions(16 + 8 * fixed[1]);
    if (fixed[2] != 3 || packet->getDataLength() < payload + extensions || header->getPayloadLength() < extensions)
        return false;
    auto routing = packet->peekDataAt<BytesChunk>(payload + B(8), extensions - B(8))->getBytes();
    auto destination = header->getDestAddress();
    Ipv6Address final;
    if (!advanceSegment(routing, destination, nullptr, &final).valid)
        return false;
    ++routeErrorsReceived;
    if (fixed[0] == IP_PROT_UDP) {
        ++udpRouteErrorsReceived;
        // RFC 4443 section 3.1. INET dispatches by the quoted IPv6 Next
        // Header, so unwrap RPI and RH3 for the local socket indication.
        // Preserve the actual error's quote, including the failed hop.
        auto udpLength = header->getPayloadLength() - extensions;
        auto available = packet->getDataLength() - payload - extensions;
        if (udpLength >= B(8) && available >= B(8)) {
            auto ipv6 = staticPtrCast<Ipv6Header>(header->dupShared());
            ipv6->setDestAddress(final);
            ipv6->setProtocolId(IP_PROT_UDP);
            ipv6->setPayloadLength(udpLength);
            auto original = new Packet("Quoted UDP datagram");
            original->insertAtFront(ipv6);
            original->insertAtBack(packet->peekDataAt(payload + extensions, std::min(b(udpLength), available)));
            original->addTag<PacketProtocolTag>()->setProtocol(&Protocol::ipv6);
            auto indication = new Indication("ICMPv6-error");
            auto error = indication->addTag<Icmpv6ErrorInd>();
            error->setType(ICMPv6_DESTINATION_UNREACHABLE);
            error->setCode(SOURCE_ROUTE_ERROR);
            error->setOriginalPacket(original);
            indication->addTag<DispatchProtocolReq>()->setProtocol(&Protocol::ipv6);
            send(indication, "out");
        }
    }
    EV_INFO << "Received source route error from " << sender << " failedHop=" << header->getDestAddress()
            << " segmentsLeft=" << int(fixed[3]) << " protocol=" << int(fixed[0]) << endl;
    return true;
}

bool Rpl::receiveData(Packet *packet, const NetworkInterface *&out, Ipv6Address& next, bool fromHL)
{
    Enter_Method_Silent();
    if (!isUp() || start->isScheduled())
        return true;
    auto header = packet->peekAtFront<Ipv6Header>();
    auto destination = header->getDestAddress();
    if (fromHL) {
        if (root && mode == 1 && paths.count(destination) && !out && next.isUnspecified() &&
                (header->getProtocolId() == IP_PROT_UDP || header->getProtocolId() == IP_PROT_IPv6_ICMP)) {
            auto path = sourceRoute(destination);
            if (path.empty())
                return false;
            out = interface;
            next = linkLocal(path.front());
        }
        return true;
    }
    auto ingress = packet->findTag<InterfaceInd>();
    if (!ingress || ingress->getInterfaceId() != interface->getInterfaceId())
        return true;
    auto leaf = leaves.find(header->getSrcAddress());
    if (leaf != leaves.end() && destination == dodag && header->getProtocolId() == IP_PROT_UDP) {
        // RFC 9008 section 8.1.4. The registrar adds the RPI in a tunnel.
        // Leave the transport checksum and the leaf's addresses untouched.
        if (leaf->second.expires <= simTime() || preferred.isUnspecified() || header->getHopLimit() <= 1 ||
                packet->getDataLength() + B(48) > B(interface->getMtu()))
            return false;
        packet->trim();
        auto inner = removeNetworkProtocolHeader<Ipv6Header>(packet);
        inner->setHopLimit(inner->getHopLimit() - 1);
        packet->insertAtFront(inner);
        Bytes option{IP_PROT_IPv6, 0, getRpiType(), 4, 0, instance, 0, 0};
        packet->insertAtFront(makeShared<BytesChunk>(option));
        auto outer = makeShared<Ipv6Header>();
        outer->setProtocolId(IP_PROT_IPv6EXT_HOP);
        outer->setSrcAddress(global);
        outer->setDestAddress(dodag);
        outer->setHopLimit(header->getHopLimit());
        outer->setPayloadLength(B(packet->getDataLength()));
        insertNetworkProtocolHeader(packet, Protocol::ipv6, outer);
        EV_INFO << "RPL tunnel from registered leaf " << inner->getSrcAddress() << endl;
        return true;
    }
    if (header->getProtocolId() != IP_PROT_IPv6EXT_HOP || header->getPayloadLength() < B(8))
        return true;
    auto ext = packet->peekDataAt<BytesChunk>(B(40), B(8))->getBytes();
    if (ext[2] != 0x63 && ext[2] != 0x23)
        return true;
    if (ext[1] != 0 || ext[3] != 4 || ext[5] != instance || rank == INFINITE_RANK)
        return false;
    int sender = 256 * ext[6] + ext[7];
    bool down = ext[4] & DOWN;
    bool returned = ext[4] & FORWARDING_ERROR;
    if (returned) {
        if (!down || (mode != 2 && mode != 3))
            return false;
        // A report from a former child must never remove its replacement.
        auto child = paths.find(destination);
        auto link = dynamic_cast<lowpan::LowpanNativeBoundary *>(interface->getSubmodule("boundary"));
        auto source = packet->findTag<LowpanAddressInd>();
        if (child != paths.end() && link && source) {
            auto via = link->resolveNeighbor(child->second.next);
            if (via && *via == source->getSrcAddress()) {
                setRoute(destination, {});
                paths.erase(child);
                inconsistent();
            }
        }
        ext[4] &= ~FORWARDING_ERROR;
    }
    if (!returned && sender && sender != INFINITE_RANK && (down ? sender > rank / minHop : sender < rank / minHop)) {
        rankErrors++;
        inconsistent();
        if (ext[4] & RANK_ERROR)
            return false;
        ext[4] |= RANK_ERROR;
    }
    bool localDelivery = table->isLocalAddress(destination);
    bool compressed = packet->findRegionTag<RplCompressed>(packet->getFrontOffset(), B(1)) != nullptr;
    B incomingLength(8);
    auto protocol = IpProtocolId(ext[0]);
    if (protocol == IP_PROT_IPv6EXT_ROUTING) {
        if (!localDelivery || !down || mode != 1 || header->getPayloadLength() < B(16))
            return false;
        auto fixed = packet->peekDataAt<BytesChunk>(B(48), B(8))->getBytes();
        auto length = B(8 + 8 * fixed[1]);
        if (fixed[2] != 3 || B(8) + length > header->getPayloadLength())
            return false;
        auto routing = packet->peekDataAt<BytesChunk>(B(48), length)->getBytes();
        protocol = IpProtocolId(fixed[0]);
        localDelivery = fixed[3] == 0;
        auto result = advanceSegment(routing, destination, table);
        if (!result.valid) {
            // Quote the original packet before the failed hop is consumed.
            if (result.problemOffset >= 0)
                reportSourceRouteError(packet, incomingLength + length, protocol, RouteError::InvalidHeader, result.problemOffset);
            return false;
        }
        if (!localDelivery) {
            if (header->getHopLimit() <= 1) {
                // This drop precedes normal IPv6 forwarding and its Hop Limit check.
                reportSourceRouteError(packet, incomingLength + length, protocol, RouteError::HopLimit);
                return false;
            }
            out = interface;
            next = linkLocal(destination);
        }
        EV_INFO << "RH3 segmentsLeft=" << int(routing[3]) << " destination=" << destination
                << " hopLimit=" << header->getHopLimit() << endl;
        incomingLength += length;
        if (!localDelivery && routing[3] == 0 && leaves.count(destination)) {
            if (leaves.at(destination).expires <= simTime())
                return false;
            // The final link uses the ND registration, not a derived IID.
            next = destination;
            replaceExtensions(packet, incomingLength, {}, protocol, destination);
            EV_INFO << "RPL delivery to registered leaf " << destination << endl;
            return true;
        }
        if (!localDelivery) {
            auto link = dynamic_cast<lowpan::LowpanNativeBoundary *>(interface->getSubmodule("boundary"));
            if (link && !link->resolveNeighbor(next)) {
                // RFC 6550 section 11.2.2.3. Consume the failed segment
                // before quoting the packet. Never use a default route.
                ext.insert(ext.end(), routing.begin(), routing.end());
                replaceExtensions(packet, incomingLength, ext, IP_PROT_IPv6EXT_HOP, destination);
                reportSourceRouteError(packet, incomingLength, protocol, RouteError::MissingHop);
                return false;
            }
        }
        if (compressed && !localDelivery) {
            // RFC 8138 consumes a hop instead of retaining the reverse path.
            if (routing[3] == 0) {
                ext[0] = fixed[0];
                routing.clear();
            }
            else {
                routing.erase(routing.begin() + 8, routing.begin() + 24);
                routing[1] -= 2;
            }
        }
        ext.insert(ext.end(), routing.begin(), routing.end());
    }
    else if (!localDelivery && down && !paths.count(destination)) {
        if ((mode != 2 && mode != 3) || !par("recoverStaleRoutes").boolValue() || preferred.isUnspecified())
            return false;
        // Forward the error to the actual ingress parent. This profile
        // maintains one upward path, so a failed return ends locally.
        auto link = dynamic_cast<lowpan::LowpanNativeBoundary *>(interface->getSubmodule("boundary"));
        auto source = packet->findTag<LowpanAddressInd>();
        auto via = link ? link->resolveNeighbor(preferred) : nullptr;
        if (!returned && (!via || !source || *via != source->getSrcAddress()))
            return false;
        ext[4] |= FORWARDING_ERROR;
        out = interface;
        next = preferred;
    }
    EV_INFO << "RPI senderRank=" << sender << " rank=" << rank / minHop << " down=" << down
            << " rankError=" << bool(ext[4] & RANK_ERROR) << endl;
    if (localDelivery && protocol == IP_PROT_IPv6) {
        if (!root || down || header->getPayloadLength() < incomingLength + B(40))
            return false;
        packet->trim();
        removeNetworkProtocolHeader<Ipv6Header>(packet);
        packet->eraseAtFront(incomingLength);
        auto inner = packet->removeAtFront<Ipv6Header>();
        auto route = paths.find(inner->getSrcAddress());
        if (inner->getDestAddress() != dodag || inner->getProtocolId() != IP_PROT_UDP ||
                route == paths.end() || route->second.rovr.empty() || route->second.next != header->getSrcAddress() ||
                route->second.expires <= simTime() || packet->getDataLength() != inner->getPayloadLength())
            return false;
        EV_INFO << "RPL decapsulated registered leaf " << inner->getSrcAddress() << endl;
        insertNetworkProtocolHeader(packet, Protocol::ipv6, inner);
    }
    else if (localDelivery)
        replaceExtensions(packet, incomingLength, {}, protocol, destination);
    else {
        ext[6] = (rank / minHop) >> 8;
        ext[7] = rank / minHop;
        replaceExtensions(packet, incomingLength, ext, IP_PROT_IPv6EXT_HOP, destination);
        if (compressed)
            packet->addTagIfAbsent<RplCompressed>();
    }
    return true;
}

// The UDP and ICMPv6 checksums have already been computed against the final
// destination in POST_ROUTING. Only now substitute the first RH3 segment.
void Rpl::prepareData(Packet *packet, const Ipv6Address& next)
{
    if (!isUp() || start->isScheduled() || packet->findTag<InterfaceInd>() || next.isUnspecified() ||
            packet->getTag<InterfaceReq>()->getInterfaceId() != interface->getInterfaceId())
        return;
    auto header = packet->peekAtFront<Ipv6Header>();
    auto destination = header->getDestAddress();
    bool down = paths.count(destination);
    if (!down && (destination != dodag || next != preferred))
        return;
    auto protocol = header->getProtocolId();
    if (protocol != IP_PROT_UDP && protocol != IP_PROT_IPv6_ICMP)
        return;
    Bytes ext{uint8_t(protocol), 0, getRpiType(), 4, uint8_t(down ? DOWN : 0), instance, 0, 0};
    if (down && mode == 1) {
        auto path = sourceRoute(destination);
        if (path.empty() || next != linkLocal(path.front()))
            return;
        destination = path.front();
        if (path.size() > 1) {
            uint8_t segments = path.size() - 1;
            ext[0] = IP_PROT_IPv6EXT_ROUTING;
            int intermediate = par("cmprI"), final = par("cmprE");
            // Fall back to full addresses if the requested common prefixes
            // do not hold. 6LoRH starts from the complete unconsumed path.
            for (size_t i = 1; i < path.size(); ++i) {
                if ((configurationFlags & 0x20) || !path[i].matches(destination, 8 * std::max(intermediate, final)))
                    intermediate = final = 0;
            }
            int bytes = (segments - 1) * (16 - intermediate) + 16 - final;
            int pad = (8 - bytes % 8) % 8;
            ext.insert(ext.end(), {uint8_t(protocol), uint8_t((bytes + pad) / 8), 3, segments,
                    uint8_t((intermediate << 4) | final), uint8_t(pad << 4), 0, 0});
            for (size_t i = 1; i < path.size(); ++i)
                for (int j = i + 1 == path.size() ? final : intermediate; j < 16; ++j)
                    ext.push_back(octet(path[i], j));
            ext.resize(ext.size() + pad, 0);
            EV_INFO << "RH3 segmentsLeft=" << int(segments) << " first=" << destination << endl;
        }
    }
    replaceExtensions(packet, B(0), ext, IP_PROT_IPv6EXT_HOP, destination);
    if (configurationFlags & 0x20)
        packet->addTagIfAbsent<RplCompressed>();
}

} // namespace inet::rpl
