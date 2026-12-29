// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/routing/rpl/RplMessage.h"
#include "miot/routing/thread/ThreadDiscovery.h"
#include "inet/networklayer/common/L3AddressTag_m.h"
#include "inet/common/packet/Message.h"
#include "inet/networklayer/contract/ipv6/Ipv6Consts.h"
#include "inet/networklayer/icmpv6/Icmpv6.h"
#include "inet/networklayer/ipv6/Ipv6InterfaceData.h"
#include "inet/networklayer/ipv6/Ipv6ExtensionHeaders.h"
#include "inet/networklayer/ipv6/Ipv6Header.h"

namespace inet { namespace lowpan {

class LowpanIcmpv6 : public Icmpv6
{
  protected:
    virtual void handleMessageWhenUp(cMessage *msg) override {
        bool fromRpl = msg->getArrivalGate() &&
                (!strcmp(msg->getArrivalGate()->getBaseName(), "rplIn") ||
                 !strcmp(msg->getArrivalGate()->getBaseName(), "rplExtraIn"));
        if (fromRpl && dynamic_cast<Indication *>(msg))
            send(msg, "ipv6Out"); // UDP error with the quoted RH3 already processed.
        else if (fromRpl)
            sendToIP(check_and_cast<Packet *>(msg));
        else
            Icmpv6::handleMessageWhenUp(msg);
    }

    virtual void processICMPv6Message(Packet *packet) override {
        const auto& header = packet->peekAtFront<Icmpv6Header>();
        auto unreachable = dynamicPtrCast<const Icmpv6DestUnreachableMsg>(header);
        bool hasRpl = gate("rplOut")->isConnected() || gateSize("rplExtraOut") != 0;
        bool sourceRouteError = hasRpl && unreachable &&
                unreachable->getCode() == rpl::SOURCE_ROUTE_ERROR;
        auto mle = dynamic_cast<thread::ThreadDiscovery *>(getParentModule()->getParentModule()->getSubmodule("app", 0));
        if (mle && mle->isThreadRouter() && unreachable && unreachable->getCode() == 0 && verifyChecksum(packet)) {
            // Observers inspect the intact, checksum-verified error and its quote.
            // Ordinary ICMP dispatch still delivers it to the transport layer.
            static simsignal_t threadNoRoute = registerSignal("threadNoRoute");
            emit(threadNoRoute, packet);
        }
        if (header->getType() != ICMPv6_RPL && !sourceRouteError)
            Icmpv6::processICMPv6Message(packet);
        else if (hasRpl && verifyChecksum(packet)) {
            if (sourceRouteError)
                ++numErrorsReceived;
            // Each instance checks its own identifier and DODAG. DIS has no
            // mandatory instance, so it must also reach every instance.
            for (int i = 0; i < gateSize("rplExtraOut"); ++i)
                send(packet->dup(), "rplExtraOut", i);
            if (gate("rplOut")->isConnected())
                send(packet, "rplOut");
            else
                delete packet;
        }
        else
            delete packet;
    }

    // INET 4.8 constructs Parameter Problem messages with Pointer zero.
    // Recover the offending field from the quote before checksum completion.
    void setProblemPointer(Packet *packet) {
        auto error = packet->removeAtFront<Icmpv6ParamProblemMsg>();
        auto ip = packet->peekAtFront<Ipv6Header>();
        auto next = ip->getProtocolId();
        b offset = ip->getChunkLength();
        uint32_t selector = 6;
        while (isIpv6ExtensionHeader(next) && offset + B(8) <= packet->getDataLength()) {
            auto extension = peekIpv6ExtensionHeaderAt(packet, offset, next);
            if (next == IP_PROT_IPv6EXT_FRAGMENT && error->getCode() == ERROREOUS_HDR_FIELD) {
                auto fragment = staticPtrCast<const Ipv6FragmentHeader>(extension);
                auto size = ip->getPayloadLength() - B(offset + extension->getChunkLength() - ip->getChunkLength());
                // RFC 8200 §4.5 points to Payload Length for bad alignment
                // and to Fragment Offset for a reassembly exceeding 65535.
                error->setPointer(fragment->getMoreFragments() && size.get() % 8 ? 4 : B(offset).get() + 2);
                break;
            }
            selector = B(offset).get();
            next = extension->getNextHeaderProtocol();
            offset += extension->getChunkLength();
        }
        if (error->getCode() == UNRECOGNIZED_NEXT_HDR_TYPE)
            error->setPointer(selector);
        packet->insertAtFront(error);
    }

    using Icmpv6::sendToIP;
    virtual void sendToIP(Packet *packet) override {
        auto header = packet->peekAtFront<Icmpv6Header>();
        if (header->getType() == ICMPv6_PARAMETER_PROBLEM)
            setProblemPointer(packet);
        auto mle = dynamic_cast<thread::ThreadDiscovery *>(getParentModule()->getParentModule()->getSubmodule("app", 0));
        if (mle && mle->isThreadRouter() && header->getType() == ICMPv6_DESTINATION_UNREACHABLE &&
                packet->getDataLength() >= header->getChunkLength() + B(40)) {
            try {
                auto request = packet->findTag<L3AddressReq>();
                auto quoted = packet->peekDataAt<Ipv6Header>(header->getChunkLength(), B(40));
                if (quoted->getVersion() == 6 && mle->routerLocator() && !(mle->routerLocator() & 0x3ff) && request &&
                        quoted->getSrcAddress().getPrefix(112) == Ipv6Address("fd12:3456:789a:1:0:ff:fe00:0") &&
                        request->getDestAddress() == quoted->getSrcAddress()) {
                    auto source = Ipv6Address(UINT64_C(0xfd123456789a0001),
                            UINT64_C(0x000000fffe000000) | mle->routerLocator());
                    packet->addTagIfAbsent<L3AddressReq>()->setSrcAddress(source);
                }
            }
            catch (const cRuntimeError&) {
                // Leave an unparseable quote to ordinary ICMP handling.
            }
        }
        // INET 4.8 budgets the whole minimum MTU for an ICMPv6 error.
        // Leave space for IPv6 before it computes the final checksum.
        const auto limit = B(IPv6_MIN_MTU) - IPv6_HEADER_BYTES;
        if (packet->getDataLength() > limit && packet->peekAtFront<Icmpv6Header>()->getType() < 128)
            packet->setBackOffset(packet->getFrontOffset() + limit);
        Icmpv6::sendToIP(packet);
    }
};

Define_Module(LowpanIcmpv6);

} } // namespace inet::lowpan
