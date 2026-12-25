// SPDX-License-Identifier: LGPL-3.0-or-later
#include "inet/networklayer/contract/ipv6/Ipv6Consts.h"
#include "inet/networklayer/icmpv6/Icmpv6.h"
#include "inet/networklayer/ipv6/Ipv6InterfaceData.h"

namespace inet { namespace lowpan {

class LowpanIcmpv6 : public Icmpv6
{
  protected:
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
