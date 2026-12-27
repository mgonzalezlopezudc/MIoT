// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __INET_LOWPANNATIVEMACBASE_H
#define __INET_LOWPANNATIVEMACBASE_H
#include "inet/linklayer/base/MacProtocolBase.h"
#include "inet/linklayer/contract/IMacProtocol.h"
#include "miot/linklayer/lowpan/LowpanNativeLinkDomain.h"
#include "miot/linklayer/lowpan/contract/ILowpanMac.h"
#include "inet/queueing/contract/IActivePacketSink.h"
#include "inet/queueing/common/ActivePacketSourceRef.h"
namespace inet { namespace lowpan {
class INET_API LowpanNativeMacBase : public MacProtocolBase, public IMacProtocol, public queueing::IActivePacketSink, public ILowpanMac
{
  protected:
    LowpanNativeLinkDomain *domain = nullptr;
    simtime_t maxLifetime;
    bool tsch = false;
    bool threadMode = false;
    uint8_t tschKey = 0;
    int payloadLimit(const LowpanAddress& source, const LowpanAddress& destination) const;
    bool completing = false;
    bool draining = false;
    queueing::ActivePacketSourceRef completionProducer;
    virtual void initialize(int stage) override;
    virtual void configureNetworkInterface() override;
    virtual void handleUpperPacket(Packet *packet) override;
    virtual void startNextFrame() = 0;
    virtual void resetAfterTransmission() {}
    void completeCurrentFrame(bool successful, PacketDropDetails *details = nullptr);
    void failPendingFrames();
    bool isRequestValid(const LowpanAddressReq& request) const;
    bool isPreparedValid(const Packet *packet, bool encapsulated) const;
    void dropEnvelope(bool expired);
    void dropReceived(Packet *packet, PacketDropReason reason);
  public:
    const LowpanNativeLinkDomain *getLinkDomain() const { return domain; }
    bool isTransmissionOperational() const { return operationalState == OPERATING && !draining; }
    virtual Ptr<const LowpanTransmissionReq> prepareTransmission(const LowpanAddressReq& request) const override;
    virtual queueing::IPassivePacketSource *getProvider(const cGate *gate) override;
    virtual void handleCanPullPacketChanged(const cGate *gate) override;
    virtual void handlePullPacketProcessed(Packet *packet, const cGate *gate, bool successful) override;
};
} }
#endif
