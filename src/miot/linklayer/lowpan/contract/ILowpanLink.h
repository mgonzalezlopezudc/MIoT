// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __INET_ILOWPANLINK_H
#define __INET_ILOWPANLINK_H

#include "miot/linklayer/lowpan/contract/ILowpanMac.h"
#include "inet/networklayer/contract/ipv6/Ipv6Address.h"
#include "inet/queueing/contract/IPassivePacketSink.h"

namespace inet { namespace lowpan {

class INET_API ILowpanLink : public virtual queueing::IPassivePacketSink
{
  public:
    virtual LowpanAddress getLinkAddress() const = 0;
    virtual bool acceptsDestination(const LowpanAddress& address) const { return address.isBroadcast() || address == getLinkAddress(); }
    virtual uint16_t getPanId() const = 0;
    virtual const LowpanAddress *resolveNeighbor(const Ipv6Address& nextHop) const = 0;
    virtual Ptr<const LowpanTransmissionReq> prepareTransmission(const LowpanAddressReq& request) const = 0;
};

} } // namespace inet::lowpan
#endif
