// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/linklayer/lowpan/wire/Ipv6DuplicateAddressHeader_m.h"
#include "miot/linklayer/lowpan/wire/LowpanAddressTagBase_m.h"
#include "miot/linklayer/lowpan/LowpanAddressValidity.h"
#include "miot/linklayer/lowpan/LowpanIpv6.h"
#include "miot/routing/rpl/Rpl.h"

#include "inet/common/ProtocolTag_m.h"
#include "inet/transportlayer/udp/UdpHeader_m.h"
#include "inet/common/packet/chunk/BytesChunk.h"
#include "inet/linklayer/common/MacAddressTag_m.h"
#include "miot/linklayer/lowpan/LowpanProtocol.h"
#include "miot/linklayer/lowpan/LowpanIpv6NeighbourDiscovery.h"
#include "miot/linklayer/lowpan/LowpanNativeBoundary.h"
#include "miot/linklayer/lowpan/LowpanPacketDropDetails_m.h"
#include "inet/networklayer/icmpv6/Icmpv6Header_m.h"
#include "inet/networklayer/ipv6/Ipv6Header.h"
#include "inet/networklayer/ipv6/Ipv6ExtensionHeaders.h"
#include "inet/networklayer/ipv6/Ipv6InterfaceData.h"
#include "inet/linklayer/common/InterfaceTag_m.h"
#include "inet/networklayer/common/NextHopAddressTag_m.h"
#include "inet/networklayer/common/L3Tools.h"
#include "inet/networklayer/common/FragmentationTag_m.h"
#include "inet/common/TlvOptions_m.h"

namespace inet { namespace lowpan {

Define_Module(LowpanIpv6);

namespace {
const Ipv6Address threadAllRouters("ff03::2");

bool isThreadRloc(const Ipv6Address& address)
{
    return address.isUnicast() && !address.isLinkLocal() &&
        address.getSuffix(64).getPrefix(112) == Ipv6Address("::ff:fe00:0");
}

// This bounded profile carries only an implicit IPv6-source MPL seed and UDP.
bool threadMplSequenceOf(const Packet *packet, uint8_t& sequence)
{
    try {
        auto ip = packet->peekAtFront<Ipv6Header>();
        if (ip->getDestAddress() != threadAllRouters || !isThreadRloc(ip->getSrcAddress()) ||
                ip->getProtocolId() != IP_PROT_IPv6EXT_HOP || packet->getDataLength() < B(56)) return false;
        auto hop = packet->peekDataAt<Ipv6HopByHopOptionsHeader>(B(40), B(8));
        if (hop->isIncorrect() || hop->getChunkLength() != B(8) || hop->getNextHeaderProtocol() != IP_PROT_UDP) return false;
        auto& options = hop->getTlvOptions();
        for (size_t i = 0; i < options.getTlvOptionArraySize(); i++) {
            int type = options.getTlvOption(i)->getType();
            if (type != 0 && type != 1 && type != 0x6d) return false;
        }
        auto index = options.findByType(0x6d);
        if (index < 0 || options.findByType(0x6d, index + 1) >= 0) return false;
        auto option = dynamic_cast<const TlvOptionRaw *>(options.getTlvOption(index));
        if (!option || option->getBytesArraySize() != 2 || (uint8_t(option->getBytes(0)) & 0xd0) != 0) return false;
        auto udp = packet->peekDataAt<UdpHeader>(B(48), B(8));
        if (udp->getDestinationPort() != 61631) return false;
        sequence = uint8_t(option->getBytes(1));
        return true;
    }
    catch (const cRuntimeError&) { return false; }
}

bool rplMplSequenceOf(const Packet *packet, const Ipv6Address& group, uint8_t& sequence)
{
    try {
        auto ip = packet->peekAtFront<Ipv6Header>();
        if (ip->getDestAddress() != group || !ip->getSrcAddress().isGlobal() ||
                ip->getProtocolId() != IP_PROT_IPv6EXT_HOP || packet->getDataLength() < B(56))
            return false;
        auto hop = packet->peekDataAt<Ipv6HopByHopOptionsHeader>(B(40), B(8));
        if (hop->isIncorrect() || hop->getChunkLength() != B(8) || hop->getNextHeaderProtocol() != IP_PROT_UDP)
            return false;
        auto& options = hop->getTlvOptions();
        auto index = options.findByType(0x6d);
        if (index < 0 || options.findByType(0x6d, index + 1) >= 0)
            return false;
        for (size_t i = 0; i < options.getTlvOptionArraySize(); ++i) {
            int type = options.getTlvOption(i)->getType();
            if (type != 0 && type != 1 && type != 0x6d)
                return false;
        }
        auto option = dynamic_cast<const TlvOptionRaw *>(options.getTlvOption(index));
        if (!option || option->getBytesArraySize() != 2 || uint8_t(option->getBytes(0)) != 0)
            return false;
        sequence = uint8_t(option->getBytes(1));
        return true;
    }
    catch (const cRuntimeError&) { return false; }
}
}

bool LowpanIpv6::isThreadMplInterface(const NetworkInterface *interface) const
{
    if (!interface || interface->getProtocol() != &lowpanProtocol) return false;
    auto layer = interface->getSubmodule("lowpan");
    return layer && layer->hasPar("threadMesh") && layer->par("threadMesh").boolValue();
}

bool LowpanIpv6::rememberThreadMpl(const Ipv6Address& source, uint8_t sequence)
{
    for (auto it = threadMplSeen.begin(); it != threadMplSeen.end(); ) {
        if (it->second <= simTime()) it = threadMplSeen.erase(it);
        else ++it;
    }
    auto key = std::make_pair(source, sequence);
    if (threadMplSeen.count(key) || threadMplSeen.size() >= 256) return false;
    threadMplSeen.emplace(key, simTime() + SimTime(60));
    return true;
}

bool LowpanIpv6::rememberRplMpl(const Ipv6Address& source, uint8_t sequence)
{
    for (auto it = rplMplSeen.begin(); it != rplMplSeen.end(); ) {
        if (it->second <= simTime()) it = rplMplSeen.erase(it);
        else ++it;
    }
    auto key = std::make_pair(source, sequence);
    if (rplMplSeen.count(key) || rplMplSeen.size() >= 256) return false;
    rplMplSeen.emplace(key, simTime() + SimTime(60));
    return true;
}

void LowpanIpv6::routeMulticastPacket(Packet *packet, const NetworkInterface *destIE,
        const NetworkInterface *fromIE, bool fromHL)
{
    auto destination = packet->peekAtFront<Ipv6Header>()->getDestAddress();
    auto routing = dynamic_cast<rpl::Rpl *>(getParentModule()->getSubmodule("rpl"));
    auto rplInterface = routing ? routing->getInterface() : nullptr;
    if (routing && routing->handlesMulticast(destination) && rplInterface &&
            (fromHL || fromIE == rplInterface)) {
        auto ip = packet->peekAtFront<Ipv6Header>();
        auto hopLimit = ip->getHopLimit();
        auto ingress = packet->findTag<LowpanAddressInd>();
        auto boundary = dynamic_cast<LowpanNativeBoundary *>(rplInterface->getSubmodule("boundary"));
        auto data = rplInterface->findProtocolData<Ipv6InterfaceData>();
        if (!fromHL && data && data->isMemberOfMulticastGroup(destination)) {
            auto local = packet->dup();
            numLocalDeliver++;
            localDeliver(local);
        }
        if (fromHL || (rt->isRouter() && hopLimit > 1)) {
            for (const auto& next : routing->getMulticastNextHops(destination)) {
                auto link = boundary ? boundary->resolveNeighbor(next) : nullptr;
                if (!link || (ingress && *link == ingress->getSrcAddress()))
                    continue;
                auto copy = packet->dup();
                if (!fromHL) {
                    copy->trim();
                    auto header = removeNetworkProtocolHeader<Ipv6Header>(copy);
                    header->setHopLimit(hopLimit - 1);
                    insertNetworkProtocolHeader(copy, Protocol::ipv6, header);
                }
                copy->addTagIfAbsent<NextHopAddressReq>()->setNextHopAddress(next);
                resolveMACAddressAndSendPacket(copy, rplInterface->getInterfaceId(), next, fromHL);
            }
        }
        delete packet;
        return;
    }
    uint8_t sequence;
    const char *groupText = par("rplMplGroup");
    if (!fromHL && fromIE && fromIE->getProtocol() == &lowpanProtocol && *groupText) {
        Ipv6Address group(groupText);
        if ((group.words()[0] >> 16) != 0xff03)
            throw cRuntimeError("rplMplGroup must be an IPv6 realm-local multicast address (ff03::/16)");
        if (rplMplSequenceOf(packet, group, sequence)) {
            auto ip = packet->peekAtFront<Ipv6Header>();
            auto source = ip->getSrcAddress();
            auto hopLimit = ip->getHopLimit();
            if (!rememberRplMpl(source, sequence)) {
                delete packet;
                return;
            }
            auto data = fromIE->findProtocolData<Ipv6InterfaceData>();
            if (rt->isLocalAddress(group) || (data && data->isMemberOfMulticastGroup(group))) {
                auto local = packet->dup();
                local->trim();
                auto header = removeNetworkProtocolHeader<Ipv6Header>(local);
                local->eraseAtFront(B(8));
                header->setProtocolId(IP_PROT_UDP);
                header->setPayloadLength(header->getPayloadLength() - B(8));
                insertNetworkProtocolHeader(local, Protocol::ipv6, header);
                numLocalDeliver++;
                localDeliver(local);
            }
            if (!rt->isRouter() || hopLimit <= 1) {
                delete packet;
                return;
            }
            ip = nullptr;
            packet->trim();
            auto header = removeNetworkProtocolHeader<Ipv6Header>(packet);
            header->setHopLimit(hopLimit - 1);
            insertNetworkProtocolHeader(packet, Protocol::ipv6, header);
            EV_INFO << "RPL MPL relay source=" << source << " sequence=" << int(sequence) << "\n";
            fragmentPostRouting(packet, fromIE, group.mapToMulticastMacAddress(), false);
            return;
        }
    }
    if (fromHL || !isThreadMplInterface(fromIE) || !threadMplSequenceOf(packet, sequence)) {
        Ipv6::routeMulticastPacket(packet, destIE, fromIE, fromHL);
        return;
    }
    auto ip = packet->peekAtFront<Ipv6Header>();
    auto source = ip->getSrcAddress();
    auto hopLimit = ip->getHopLimit();
    if (!rememberThreadMpl(source, sequence)) {
        EV_INFO << "Thread MPL duplicate or cache full source=" << source << " sequence=" << int(sequence) << "\n";
        delete packet;
        return;
    }
    auto data = fromIE->findProtocolData<Ipv6InterfaceData>();
    if (rt->isLocalAddress(threadAllRouters) || (data && data->isMemberOfMulticastGroup(threadAllRouters))) {
        auto local = packet->dup();
        local->trim();
        auto header = removeNetworkProtocolHeader<Ipv6Header>(local);
        local->eraseAtFront(B(8));
        header->setProtocolId(IP_PROT_UDP);
        header->setPayloadLength(header->getPayloadLength() - B(8));
        insertNetworkProtocolHeader(local, Protocol::ipv6, header);
        numLocalDeliver++;
        localDeliver(local);
    }
    if (!rt->isRouter() || hopLimit <= 1) {
        EV_INFO << "Thread MPL no relay source=" << source << " sequence=" << int(sequence)
                << " hopLimit=" << int(hopLimit) << " router=" << rt->isRouter() << "\n";
        delete packet;
        return;
    }
    ip = nullptr;
    packet->trim();
    auto header = removeNetworkProtocolHeader<Ipv6Header>(packet);
    header->setHopLimit(hopLimit - 1);
    insertNetworkProtocolHeader(packet, Protocol::ipv6, header);
    EV_INFO << "Thread MPL relay source=" << source << " sequence=" << int(sequence)
            << " hopLimit=" << int(hopLimit - 1) << " interface=" << fromIE->getInterfaceName() << "\n";
    fragmentPostRouting(packet, fromIE, threadAllRouters.mapToMulticastMacAddress(), false);
}

void LowpanIpv6::handleReceivedIcmp(Packet *packet)
{
    constexpr int PEEK_FLAGS = Chunk::PF_ALLOW_INCORRECT | Chunk::PF_ALLOW_INCOMPLETE;
    if (packet->getDataLength() >= B(1)) {
        auto type = packet->peekDataAt<BytesChunk>(b(0), B(1), PEEK_FLAGS)->getBytes()[0];
        int minimumLength = 0;
        switch (type) {
            case ICMPv6_RPL: minimumLength = 4; break;
            case ICMPv6_ROUTER_SOL: minimumLength = 8; break;
            case ICMPv6_ROUTER_AD: minimumLength = 16; break;
            case ICMPv6_NEIGHBOUR_SOL:
            case ICMPv6_NEIGHBOUR_AD: minimumLength = 24; break;
            case ICMPv6_REDIRECT: minimumLength = 40; break;
            case ICMPv6_DUPLICATE_ADDRESS_REQUEST:
            case ICMPv6_DUPLICATE_ADDRESS_CONFIRMATION: minimumLength = 32; break;
        }
        if (minimumLength != 0) {
            bool malformed = packet->getDataLength() < B(minimumLength);
            if (!malformed) {
                auto header = packet->peekAtFront<Icmpv6Header>(b(-1), PEEK_FLAGS);
                malformed = header->isIncorrect() || header->isIncomplete();
            }
            if (malformed) {
                // Malformed ND options and incomplete headers must not reach ordinary dispatch's checked peek.
                LowpanPacketDropDetails details;
                details.setReason(OTHER_PACKET_DROP);
                details.setLowpanReason(LOWPAN_MALFORMED);
                emit(packetDroppedSignal, packet, &details);
                numDropped++;
                delete packet;
                return;
            }
        }
    }
    Ipv6::handleReceivedIcmp(packet);
}

bool LowpanIpv6::isNativeNdControl(const Packet *packet) const
{
    try {
        auto header = packet->peekAtFront<Ipv6Header>();
        auto protocol = header->getProtocolId();
        b offset = header->getChunkLength();
        while (isIpv6ExtensionHeader(protocol)) {
            auto extension = peekIpv6ExtensionHeaderAt(packet, offset, protocol);
            protocol = extension->getNextHeaderProtocol();
            offset += extension->getChunkLength();
        }
        if (protocol != IP_PROT_IPv6_ICMP)
            return false;
        int type = packet->peekDataAt<Icmpv6Header>(offset)->getType();
        return (type >= ICMPv6_ROUTER_SOL && type <= ICMPv6_REDIRECT) ||
            type == ICMPv6_DUPLICATE_ADDRESS_REQUEST || type == ICMPv6_DUPLICATE_ADDRESS_CONFIRMATION;
    }
    catch (const cRuntimeError&) {
        return false;
    }
}

void LowpanIpv6::resolveMACAddressAndSendPacket(Packet *packet, int interfaceId, Ipv6Address nextHop, bool fromHL)
{
    auto interface = ift->getInterfaceById(interfaceId);
    if (interface->getProtocol() != &lowpanProtocol) {
        Ipv6::resolveMACAddressAndSendPacket(packet, interfaceId, nextHop, fromHL);
        return;
    }
    packet->addTagIfAbsent<NextHopAddressReq>()->setNextHopAddress(nextHop);
    numForwarded++;
    fragmentPostRouting(packet, interface, MacAddress::UNSPECIFIED_ADDRESS, fromHL);
}

LowpanIpv6::~LowpanIpv6()
{
    clearAssemblies();
}

void LowpanIpv6::clearAssemblies()
{
    cancelAndDelete(expiry);
    expiry = nullptr;
    assemblies.clear();
}

void LowpanIpv6::flush()
{
    clearAssemblies();
    threadMplSeen.clear();
    rplMplSeen.clear();
    Ipv6::flush();
}

void LowpanIpv6::handleMessageWhenUp(cMessage *msg)
{
    if (msg != expiry) {
        Ipv6::handleMessageWhenUp(msg);
        return;
    }
    auto next = SIMTIME_MAX;
    for (auto it = assemblies.begin(); it != assemblies.end(); ) {
        auto& assembly = it->second;
        if (assembly.deadline <= simTime()) {
            if (assembly.first)
                sendIcmpError(assembly.first.release(), ICMPv6_TIME_EXCEEDED, ND_FRAGMENT_REASSEMBLY_TIME);
            it = assemblies.erase(it);
        }
        else {
            next = std::min(next, assembly.deadline);
            ++it;
        }
    }
    if (next != SIMTIME_MAX)
        scheduleAt(next, expiry);
}

// RFC 8200 §4.5 counts everything after the Fragment header, including
// Destination Options. INET 4.8 instead excludes every extension header
// from the range and replaces overlapping bytes in its fragment buffer.
Packet *LowpanIpv6::reassemble(Packet *packet, b offset, const Ipv6FragmentHeader& fragment)
{
    auto ip = packet->peekAtFront<Ipv6Header>();
    auto start = B(fragment.getFragmentOffset());
    auto payload = offset + fragment.getChunkLength();
    auto length = B(packet->getDataLength() - payload);
    auto end = start + length;
    bool more = fragment.getMoreFragments();
    if ((more && length.get() % 8) || offset - ip->getChunkLength() + end > B(65535)) {
        sendIcmpError(packet, ICMPv6_PARAMETER_PROBLEM, ERROREOUS_HDR_FIELD);
        return nullptr;
    }
    if (start == B(0)) {
        auto next = fragment.getNextHeaderProtocol();
        b cursor = payload;
        while (isIpv6ExtensionHeader(next) && next != IP_PROT_IPv6EXT_FRAGMENT && cursor + B(8) <= packet->getDataLength()) {
            auto extension = peekIpv6ExtensionHeaderAt(packet, cursor, next);
            cursor += extension->getChunkLength();
            next = extension->getNextHeaderProtocol();
        }
        const int minimum = next == IP_PROT_UDP ? 8 : next == IP_PROT_TCP ? 20 : next == IP_PROT_IPv6_ICMP ? 4 : 0;
        if (isIpv6ExtensionHeader(next) || cursor + B(minimum) > packet->getDataLength()) {
            // Code 3 (incomplete first fragment) is absent from INET's enum.
            sendIcmpError(packet, ICMPv6_PARAMETER_PROBLEM, 3);
            return nullptr;
        }
    }
    if (length == B(0)) {
        delete packet;
        return nullptr;
    }

    // Atomic fragments never consult or disturb an in-progress assembly.
    auto data = packet->peekDataAt(payload, length);
    if (more || start != B(0)) {
        FragmentKey key{ip->getSrcAddress(), ip->getDestAddress(), fragment.getIdentification()};
        auto [it, inserted] = assemblies.try_emplace(key);
        auto& assembly = it->second;
        if (inserted) {
            assembly.deadline = simTime() + SimTime(60);
            if (!expiry)
                expiry = new cMessage("IPv6 fragment expiry");
            if (!expiry->isScheduled())
                scheduleAt(assembly.deadline, expiry);
        }
        auto& buffer = assembly.data;
        for (int i = 0; i < buffer.getNumRegions(); i++) {
            if (start < buffer.getRegionEndOffset(i) && end > buffer.getRegionStartOffset(i)) {
                assemblies.erase(it);
                if (assemblies.empty())
                    cancelEvent(expiry);
                delete packet;
                return nullptr;
            }
        }
        buffer.replace(start, data);
        if (!more)
            buffer.setExpectedLength(end);
        if (start == B(0))
            assembly.first.reset(packet);
        else
            delete packet;
        if (!buffer.isComplete())
            return nullptr;
        packet = assembly.first.release();
        data = buffer.getReassembledData();
        assemblies.erase(it);
        if (assemblies.empty())
            cancelEvent(expiry);
    }

    // The offset-zero fragment supplies the headers, even if it arrived last.
    auto header = Ptr<Ipv6Header>(packet->peekAtFront<Ipv6Header>()->dup());
    b cursor = header->getChunkLength();
    auto next = header->getProtocolId();
    std::vector<Ptr<Ipv6ExtensionHeader>> prefix;
    while (next != IP_PROT_IPv6EXT_FRAGMENT) {
        auto extension = peekIpv6ExtensionHeaderAt(packet, cursor, next);
        prefix.emplace_back(extension->dup());
        cursor += extension->getChunkLength();
        next = extension->getNextHeaderProtocol();
    }
    auto upper = packet->peekDataAt<Ipv6FragmentHeader>(cursor)->getNextHeaderProtocol();
    if (prefix.empty())
        header->setProtocolId(upper);
    else
        prefix.back()->setNextHeaderProtocol(upper);
    auto original = packet;
    packet = new Packet(original->getName());
    packet->copyTags(*original);
    delete original;
    for (auto& extension : prefix)
        packet->insertAtBack(extension);
    packet->insertAtBack(data);
    header->setPayloadLength(B(packet->getDataLength()));
    packet->insertAtFront(header);
    return packet;
}

void LowpanIpv6::localDeliver(Packet *packet)
{
    auto header = packet->peekAtFront<Ipv6Header>();
    auto next = header->getProtocolId();
    b offset = header->getChunkLength();
    while (isIpv6ExtensionHeader(next)) {
        auto extension = peekIpv6ExtensionHeaderAt(packet, offset, next);
        if (next == IP_PROT_IPv6EXT_FRAGMENT) {
            packet = reassemble(packet, offset, *staticPtrCast<const Ipv6FragmentHeader>(extension));
            if (!packet)
                return;
            break;
        }
        next = extension->getNextHeaderProtocol();
        offset += extension->getChunkLength();
    }
    Ipv6::localDeliver(packet);
}

void LowpanIpv6::localDeliverFinish(Packet *packet)
{
    auto nativeNd = dynamic_cast<LowpanIpv6NeighbourDiscovery *>(nd.get());
    auto destination = packet->peekAtFront<Ipv6Header>()->getDestAddress();
    if (nativeNd && nativeNd->usesNativeHostRegistration() && !destination.isMulticast() && !isNativeNdControl(packet)) {
        bool nativeInterface = false;
        bool usable = false;
        for (int i = 0; i < ift->getNumInterfaces(); i++) {
            auto interface = ift->getInterface(i);
            auto data = interface->findProtocolData<Ipv6InterfaceData>();
            if (!data)
                continue;
            if (dynamic_cast<LowpanNativeBoundary *>(interface->getSubmodule("boundary"))) {
                nativeInterface = true;
                usable |= nativeNd->isNativeSourceUsable(interface, destination);
            }
            else
                usable |= hasValidAddress(data, destination, simTime()) && !data->isTentativeAddress(destination);
        }
        if (nativeInterface && !usable) {
            PacketDropDetails details;
            details.setReason(ADDRESS_RESOLUTION_FAILED);
            emit(packetDroppedSignal, packet, &details);
            numDropped++;
            delete packet;
            return;
        }
    }
    // RFC 8200 §8.1. No zero-checksum UDP tunnel is configured on this
    // binding. Keep synthetic declared-correct chunks distinct from wire zero.
    auto header = packet->peekAtFront<Ipv6Header>();
    auto next = header->getProtocolId();
    b offset = header->getChunkLength();
    while (isIpv6ExtensionHeader(next)) {
        auto extension = peekIpv6ExtensionHeaderAt(packet, offset, next);
        next = extension->getNextHeaderProtocol();
        offset += extension->getChunkLength();
    }
    if (next == IP_PROT_UDP && offset + B(8) <= packet->getDataLength()) {
        auto udp = packet->peekDataAt<UdpHeader>(offset, B(8));
        if (udp->getChecksumMode() == CHECKSUM_DISABLED ||
                (udp->getChecksumMode() == CHECKSUM_COMPUTED && udp->getChecksum() == 0)) {
            PacketDropDetails details;
            details.setReason(INCORRECTLY_RECEIVED);
            emit(packetDroppedSignal, packet, &details);
            numDropped++;
            delete packet;
            return;
        }
    }
    Ipv6::localDeliverFinish(packet);
}

bool LowpanIpv6::isNativeSourceUsable(NetworkInterface *interface, const Ipv6Address& source) const
{
    auto nativeNd = dynamic_cast<const LowpanIpv6NeighbourDiscovery *>(nd.get());
    return !nativeNd || nativeNd->isNativeSourceUsable(interface, source);
}

void LowpanIpv6::routePacket(Packet *packet, const NetworkInterface *destIE, const NetworkInterface *fromIE,
        Ipv6Address nextHop, bool fromHL)
{
    std::vector<rpl::Rpl *> instances;
    if (auto routing = dynamic_cast<rpl::Rpl *>(getParentModule()->getSubmodule("rpl")))
        instances.push_back(routing);
    int extra = getParentModule()->hasPar("numExtraRpl") ? getParentModule()->par("numExtraRpl").intValue() : 0;
    for (int i = 0; i < extra; ++i)
        instances.push_back(check_and_cast<rpl::Rpl *>(getParentModule()->getSubmodule("rplExtra", i)));
    int incomingInstance = -1;
    auto header = packet->peekAtFront<Ipv6Header>();
    if (extra && !fromHL && header->getProtocolId() == IP_PROT_IPv6EXT_HOP &&
            header->getPayloadLength() >= B(8) && packet->getDataLength() >= B(48)) {
        auto option = packet->peekDataAt<BytesChunk>(B(40), B(8))->getBytes();
        if (option[2] == 0x63 || option[2] == 0x23)
            incomingInstance = option[5];
    }
    bool matched = incomingInstance < 0 || instances.empty();
    for (auto routing : instances) {
        if (incomingInstance >= 0 && incomingInstance != routing->getInstanceId())
            continue;
        matched = true;
        if (!routing->receiveData(packet, destIE, nextHop, fromHL)) {
            PacketDropDetails details;
            details.setReason(OTHER_PACKET_DROP);
            emit(packetDroppedSignal, packet, &details);
            numDropped++;
            delete packet;
            return;
        }
    }
    if (!matched) {
        PacketDropDetails details;
        details.setReason(OTHER_PACKET_DROP);
        emit(packetDroppedSignal, packet, &details);
        numDropped++;
        delete packet;
        return;
    }
    Ipv6::routePacket(packet, destIE, fromIE, nextHop, fromHL);
}

void LowpanIpv6::fragmentAndSend(Packet *packet)
{
    auto interface = ift->getInterfaceById(packet->getTag<InterfaceReq>()->getInterfaceId());
    if (interface->getProtocol() == &lowpanProtocol) {
        auto ipv6 = packet->peekAtFront<Ipv6Header>();
        if (!isNativeSourceUsable(interface, ipv6->getSrcAddress()) && !isNativeNdControl(packet)) {
            PacketDropDetails details;
            details.setReason(ADDRESS_RESOLUTION_FAILED);
            emit(packetDroppedSignal, packet, &details);
            numDropped++;
            delete packet;
            return;
        }
    }
    // Pinned local multicast bypasses routeMulticastPacket. Hand it to the
    // RPL tree once; replicated copies carry a unicast next-hop request.
    if (!packet->findTag<InterfaceInd>()) {
        auto routing = dynamic_cast<rpl::Rpl *>(getParentModule()->getSubmodule("rpl"));
        auto request = packet->findTag<NextHopAddressReq>();
        auto destination = packet->peekAtFront<Ipv6Header>()->getDestAddress();
        bool unicastNext = request && request->getNextHopAddress().getType() == L3Address::IPv6 &&
                !request->getNextHopAddress().toIpv6().isMulticast() &&
                !request->getNextHopAddress().toIpv6().isUnspecified();
        if (routing && routing->getInterface() == interface && routing->handlesMulticast(destination) && !unicastNext) {
            routeMulticastPacket(packet, interface, nullptr, true);
            return;
        }
    }
    // Pinned local output bypasses routeMulticastPacket in INET. Add the MPL
    // option here, after the outgoing interface and source are established.
    if (isThreadMplInterface(interface) && !packet->findTag<InterfaceInd>()) {
        auto ip = packet->peekAtFront<Ipv6Header>();
        if (ip->getDestAddress() == threadAllRouters && isThreadRloc(ip->getSrcAddress()) &&
                ip->getProtocolId() == IP_PROT_UDP && packet->getDataLength() >= B(48) &&
                packet->peekDataAt<UdpHeader>(B(40), B(8))->getDestinationPort() == 61631) {
            auto source = ip->getSrcAddress();
            auto sequence = threadMplSequence++;
            if (!rememberThreadMpl(source, sequence)) {
                EV_INFO << "Thread MPL source cache full or sequence still active source=" << source << " sequence=" << int(sequence) << "\n";
                delete packet;
                return;
            }
            ip = nullptr;
            packet->trim();
            auto header = removeNetworkProtocolHeader<Ipv6Header>(packet);
            // RFC 7731 section 6.1: S=0 uses the IPv6 source as seed.
            packet->insertAtFront(makeShared<BytesChunk>(std::vector<uint8_t>{IP_PROT_UDP, 0, 0x6d, 2, 0, sequence, 1, 0}));
            header->setProtocolId(IP_PROT_IPv6EXT_HOP);
            header->setPayloadLength(header->getPayloadLength() + B(8));
            insertNetworkProtocolHeader(packet, Protocol::ipv6, header);
            EV_INFO << "Thread MPL source=" << source << " sequence=" << int(sequence)
                    << " hopLimit=" << int(header->getHopLimit()) << "\n";
        }
    }
    const char *groupText = par("rplMplGroup");
    if (*groupText && interface->getProtocol() == &lowpanProtocol && !packet->findTag<InterfaceInd>()) {
        Ipv6Address group(groupText);
        if ((group.words()[0] >> 16) != 0xff03)
            throw cRuntimeError("rplMplGroup must be an IPv6 realm-local multicast address (ff03::/16)");
        auto ip = packet->peekAtFront<Ipv6Header>();
        if (ip->getDestAddress() == group && ip->getProtocolId() == IP_PROT_UDP) {
            if (!ip->getSrcAddress().isGlobal())
                throw cRuntimeError("RPL MPL requires a global unicast source address");
            auto source = ip->getSrcAddress();
            auto sequence = rplMplSequence++;
            if (!rememberRplMpl(source, sequence)) {
                delete packet;
                return;
            }
            ip = nullptr;
            packet->trim();
            auto header = removeNetworkProtocolHeader<Ipv6Header>(packet);
            packet->insertAtFront(makeShared<BytesChunk>(std::vector<uint8_t>{IP_PROT_UDP, 0, 0x6d, 2, 0, sequence, 1, 0}));
            header->setProtocolId(IP_PROT_IPv6EXT_HOP);
            header->setPayloadLength(header->getPayloadLength() + B(8));
            insertNetworkProtocolHeader(packet, Protocol::ipv6, header);
            EV_INFO << "RPL MPL source=" << source << " sequence=" << int(sequence) << "\n";
        }
    }
    if (auto request = packet->findTag<NextHopAddressReq>()) {
        if (auto routing = dynamic_cast<rpl::Rpl *>(getParentModule()->getSubmodule("rpl")))
            routing->prepareData(packet, request->getNextHopAddress().toIpv6());
        int extra = getParentModule()->hasPar("numExtraRpl") ? getParentModule()->par("numExtraRpl").intValue() : 0;
        for (int i = 0; i < extra; ++i)
            check_and_cast<rpl::Rpl *>(getParentModule()->getSubmodule("rplExtra", i))->prepareData(packet, request->getNextHopAddress().toIpv6());
    }
    // A DTLS path probe must measure unfragmented delivery. Apply this
    // after routing, including reinjection, with the same MTU as INET 4.8.
    auto fragmentation = packet->findTag<FragmentationReq>();
    if (fragmentation && fragmentation->getDontFragment() && !packet->findTag<InterfaceInd>() &&
            packet->peekAtFront<Ipv6Header>()->getHopLimit() > 0) {
        int mtu = interface->getMtu();
        auto data = interface->findProtocolData<Ipv6InterfaceData>();
        if (data && data->getLinkMtu() != 0)
            mtu = std::min(mtu, int(data->getLinkMtu()));
        if (packet->getDataLength() > B(mtu)) {
            PacketDropDetails details;
            details.setReason(PACKET_TOO_BIG);
            emit(packetDroppedSignal, packet, &details);
            numDropped++;
            delete packet;
            return;
        }
    }
    // Source fragmentation creates new packets without copying request tags.
    // Save context here, including reinjection after a queued POST_ROUTING hook.
    auto previousNextHop = fragmentNextHop;
    auto request = packet->findTag<NextHopAddressReq>();
    fragmentNextHop = request != nullptr ? request->getNextHopAddress().toIpv6() : Ipv6Address::UNSPECIFIED_ADDRESS;
    try {
        Ipv6::fragmentAndSend(packet);
    }
    catch (...) {
        fragmentNextHop = previousNextHop;
        throw;
    }
    fragmentNextHop = previousNextHop;
}

void LowpanIpv6::sendDatagramToOutput(Packet *packet, const NetworkInterface *destIE, const MacAddress& macAddr)
{
    if (destIE->getProtocol() != &lowpanProtocol) {
        Ipv6::sendDatagramToOutput(packet, destIE, macAddr);
        return;
    }
    packet->removeTagIfPresent<MacAddressReq>();
    if (!fragmentNextHop.isUnspecified())
        packet->addTagIfAbsent<NextHopAddressReq>()->setNextHopAddress(fragmentNextHop);
    // A next-hop hint alone does not turn IPv6 multicast into link unicast.
    // Request an explicit link destination only for a replicated RPL branch,
    // after fragmentation so each fragment carries the same address request.
    auto destination = packet->peekAtFront<Ipv6Header>()->getDestAddress();
    if (destination.isMulticast() && !fragmentNextHop.isUnspecified() && !fragmentNextHop.isMulticast()) {
        auto routing = dynamic_cast<rpl::Rpl *>(getParentModule()->getSubmodule("rpl"));
        if (routing && routing->getInterface() == destIE && routing->handlesMulticast(destination)) {
            auto boundary = check_and_cast<LowpanNativeBoundary *>(destIE->getSubmodule("boundary"));
            auto next = boundary->resolveNeighbor(fragmentNextHop);
            if (!next) {
                ++numDropped;
                delete packet;
                return;
            }
            auto request = packet->addTagIfAbsent<LowpanAddressReq>();
            request->setSrcAddress(boundary->getLinkAddress());
            request->setDestAddress(*next);
            request->setSrcPanId(boundary->getPanId());
            request->setDestPanId(boundary->getPanId());
        }
    }
    packet->addTagIfAbsent<InterfaceReq>()->setInterfaceId(destIE->getInterfaceId());
    packet->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::ipv6);
    packet->addTagIfAbsent<DispatchProtocolInd>()->setProtocol(&Protocol::ipv6);
    // Each NIC is selected by InterfaceReq; a shared service registration would
    // collide when a router has more than one LoWPAN interface.
    packet->removeTagIfPresent<DispatchProtocolReq>();
    send(packet, "queueOut");
}

} } // namespace inet::lowpan
