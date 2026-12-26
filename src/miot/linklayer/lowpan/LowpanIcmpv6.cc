// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/routing/rpl/RplMessage.h"
#include "inet/common/packet/Message.h"
#include "inet/networklayer/contract/ipv6/Ipv6Consts.h"
#include "inet/networklayer/icmpv6/Icmpv6.h"
#include "inet/networklayer/ipv6/Ipv6InterfaceData.h"

namespace inet { namespace lowpan {

class LowpanIcmpv6 : public Icmpv6
{
  protected:
    virtual void handleMessageWhenUp(cMessage *msg) override {
        if (msg->arrivedOn("rplIn") && dynamic_cast<Indication *>(msg))
            send(msg, "ipv6Out"); // UDP error with the quoted RH3 already processed.
        else if (msg->arrivedOn("rplIn"))
            sendToIP(check_and_cast<Packet *>(msg));
        else
            Icmpv6::handleMessageWhenUp(msg);
    }

    virtual void processICMPv6Message(Packet *packet) override {
        const auto& header = packet->peekAtFront<Icmpv6Header>();
        auto unreachable = dynamicPtrCast<const Icmpv6DestUnreachableMsg>(header);
        bool sourceRouteError = gate("rplOut")->isConnected() && unreachable &&
                unreachable->getCode() == rpl::SOURCE_ROUTE_ERROR;
        if (header->getType() != ICMPv6_RPL && !sourceRouteError)
            Icmpv6::processICMPv6Message(packet);
        else if (gate("rplOut")->isConnected() && verifyChecksum(packet)) {
            if (sourceRouteError)
                ++numErrorsReceived;
            send(packet, "rplOut");
        }
        else
            delete packet;
    }

    using Icmpv6::sendToIP;
    virtual void sendToIP(Packet *packet) override {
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
