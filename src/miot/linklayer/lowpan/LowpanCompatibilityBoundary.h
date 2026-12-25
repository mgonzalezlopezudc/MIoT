// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __INET_LOWPANCOMPATIBILITYBOUNDARY_H
#define __INET_LOWPANCOMPATIBILITYBOUNDARY_H

#include "miot/linklayer/lowpan/LowpanLinkDomain.h"
#include "miot/linklayer/lowpan/contract/ILowpanLink.h"
#include "miot/linklayer/lowpan/LowpanBoundaryBase.h"

namespace inet { namespace lowpan {

class INET_API LowpanCompatibilityBoundary : public LowpanBoundaryBase
{
  protected:
    LowpanLinkDomain *domain = nullptr;
    virtual void initialize(int stage) override;
    virtual void handleMessage(cMessage *message) override;
    virtual bool isMacDomainValid(cModule *module) const override;

  public:
    virtual LowpanAddress getLinkAddress() const override;
    virtual uint16_t getPanId() const override;
    virtual const LowpanAddress *resolveNeighbor(const Ipv6Address& nextHop) const override;
};

} } // namespace inet::lowpan
#endif
