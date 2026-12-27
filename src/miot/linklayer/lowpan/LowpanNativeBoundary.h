// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __INET_LOWPANNATIVEBOUNDARY_H
#define __INET_LOWPANNATIVEBOUNDARY_H
#include "miot/linklayer/lowpan/LowpanBoundaryBase.h"
#include "miot/linklayer/lowpan/LowpanNativeLinkDomain.h"
namespace inet { namespace lowpan {
class INET_API LowpanNativeBoundary : public LowpanBoundaryBase
{
  protected:
    LowpanNativeLinkDomain *domain = nullptr;
    virtual void initialize(int stage) override;
    virtual void handleMessage(cMessage *message) override;
    virtual bool isMacDomainValid(cModule *module) const override;
    virtual void dropRefusedPacket(Packet *packet) override;
  public:
    LowpanNativeLinkDomain *getLinkDomain() const { return domain; }
    bool isTransmissionOperational() const;
    virtual bool canPushSomePacket(const cGate *gate) const override;
    virtual bool canPushPacket(Packet *packet, const cGate *gate) const override;
    virtual LowpanAddress getLinkAddress() const override;
    virtual bool acceptsDestination(const LowpanAddress& address) const override;
    virtual uint16_t getPanId() const override;
    virtual const LowpanAddress *resolveNeighbor(const Ipv6Address& nextHop) const override;
};
} }
#endif
