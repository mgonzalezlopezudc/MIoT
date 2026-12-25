// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __INET_LOWPANCOMPATIBILITYMAC_H
#define __INET_LOWPANCOMPATIBILITYMAC_H

#include "miot/linklayer/lowpan/LowpanPayloadMac.h"
#include "miot/linklayer/lowpan/LowpanLinkDomain.h"
#include "miot/linklayer/lowpan/contract/ILowpanMac.h"

namespace inet { namespace lowpan {

class INET_API LowpanCompatibilityMac : public LowpanPayloadMac, public ILowpanMac
{
  protected:
    static constexpr int HEADER_BYTES = 23;
    static constexpr int FRAME_BYTES = 127;
    static constexpr int PAYLOAD_BYTES = FRAME_BYTES - HEADER_BYTES;
    static constexpr int PROFILE_ID = 1;
    LowpanLinkDomain *domain = nullptr;
    simtime_t maxLowerDeliveryLifetime;
    virtual void initialize(int stage) override;
    virtual void handleStartOperation(LifecycleOperation *operation) override;
    virtual void configureNetworkInterface() override;
    virtual void encapsulate(Packet *packet) override;
    virtual void handleSelfMessage(cMessage *message) override;
    bool isPreparedFrameValid(const Packet *packet, bool encapsulated) const;
    bool isNativeRequestValid(const LowpanAddressReq& request) const;
    simtime_t getTransmissionTail() const;
    bool canMeetDeliveryDeadline(const Packet *packet) const;
    MacAddress resolveAlias(const LowpanAddress& address) const;

  public:
    const LowpanLinkDomain *getLinkDomain() const { return domain; }
    virtual Ptr<const LowpanTransmissionReq> prepareTransmission(const LowpanAddressReq& request) const override;
};

} } // namespace inet::lowpan
#endif
