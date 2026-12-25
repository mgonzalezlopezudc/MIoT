// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/linklayer/lowpan/LowpanNativeMacBase.h"

#include "inet/common/ProtocolTag_m.h"
#include "inet/linklayer/common/InterfaceTag_m.h"
#include "miot/linklayer/ieee802154/Ieee802154InterfaceData.h"
#include "miot/linklayer/ieee802154/Ieee802154MacServiceTag.h"
#include "miot/linklayer/lowpan/LowpanProtocol.h"

namespace inet::lowpan {

class LowpanManagedMac : public LowpanNativeMacBase
{
  protected:
    cMessage *submit = nullptr;
    uint8_t handle = 0;

    bool identityMatches(bool joining = false) const;
    virtual void initialize(int stage) override;
    virtual void startNextFrame() override;
    virtual void handleSelfMessage(cMessage *message) override;
    virtual void handleLowerPacket(Packet *packet) override;
    virtual void handleStartOperation(LifecycleOperation *operation) override;
    virtual void handleStopOperation(LifecycleOperation *operation) override;
    virtual void handleCrashOperation(LifecycleOperation *operation) override;

  public:
    virtual ~LowpanManagedMac() { cancelAndDelete(submit); }
};

Define_Module(LowpanManagedMac);

bool LowpanManagedMac::identityMatches(bool joining) const
{
    auto identity = networkInterface->getProtocolData<Ieee802154InterfaceData>();
    auto address = Ieee802154Address::fromExtended(domain->getPeer(networkInterface).address.getInt());
    return !address.isExtendedGroup() && identity->getExtendedAddress() == address &&
            (identity->getPanId() == domain->getPanId() || (joining && identity->getPanId() == 0xffff));
}

void LowpanManagedMac::initialize(int stage)
{
    LowpanNativeMacBase::initialize(stage);
    if (stage == INITSTAGE_LOCAL)
        submit = new cMessage("submitLowpanData");
    else if (stage == INITSTAGE_LAST) {
        auto mac = networkInterface->getSubmodule("mac");
        // An unassociated station starts with the broadcast PAN. DATA still requires the actual PAN.
        bool joining = mac->par("enableManagement").boolValue() && *mac->par("managementClientModule").stringValue();
        if (!identityMatches(joining))
            throw cRuntimeError("Managed LoWPAN requires the domain PAN and individual extended address on the MAC");
        if (maxLifetime <= SIMTIME_ZERO || domain->getMaximumPropagationDelay(networkInterface) > SimTime(mac->par("maxPropagationDelay")))
            throw cRuntimeError("Invalid managed LoWPAN lifetime or insufficient MAC propagation bound");
    }
}

void LowpanManagedMac::startNextFrame()
{
    if (isTransmissionOperational() && !completing && !currentTxFrame && !submit->isScheduled() && canDequeuePacket())
        scheduleAt(simTime(), submit);
}

void LowpanManagedMac::handleSelfMessage(cMessage *message)
{
    ASSERT(message == submit);
    if (!currentTxFrame) {
        completing = true; // Pulling may synchronously announce another packet.
        currentTxFrame = dequeuePacket();
        completing = false;
    }
    if (!identityMatches() || !isPreparedValid(currentTxFrame, false)) {
        dropEnvelope(false);
        return;
    }
    auto envelope = currentTxFrame->getTag<LowpanTransmissionReq>();
    if (simTime() >= envelope->getDeliveryDeadline()) {
        dropEnvelope(true);
        return;
    }
    // The boundary correlates completion by the original packet. The service owns the copy.
    auto msdu = currentTxFrame->dup();
    msdu->clearTags();
    msdu->addTag<Ieee802154DeliveryDeadlineReq>()->deadline = envelope->getDeliveryDeadline();
    auto& request = msdu->addTag<Ieee802154MacDataReq>()->request;
    request.msduHandle = ++handle;
    request.sourceAddressMode = Ieee802154Address::AddressType::EXTENDED;
    request.destinationPanId = envelope->getDestPanId();
    auto destination = envelope->getDestAddress();
    request.destinationAddress = destination.isBroadcast() ? Ieee802154Address::SHORT_BROADCAST_ADDRESS :
            Ieee802154Address::fromExtended(destination.getInt());
    request.ackTx = !destination.isBroadcast();
    sendDown(msdu);
}

void LowpanManagedMac::handleLowerPacket(Packet *packet)
{
    if (auto result = packet->findTag<Ieee802154MacDataResultInd>()) {
        delete packet;
        if (!currentTxFrame || result->msduHandle != handle)
            return; // A lifecycle stop may have already retired this request.
        if (result->admission == Ieee802154MacServiceAdmission::BUSY) {
            // The MAC may still be sending an ACK. Retry admission after one backoff period.
            auto deadline = currentTxFrame->getTag<LowpanTransmissionReq>()->getDeliveryDeadline();
            scheduleAt(std::min(deadline, simTime() + SimTime(320, SIMTIME_US)), submit);
        }
        else if (result->confirm && result->confirm->result == Ieee802154MacServiceResult(Ieee802154MacStatus::SUCCESS))
            completeCurrentFrame(true);
        else if (result->confirm && result->confirm->result == Ieee802154MacServiceResult(Ieee802154MacStatus::TRANSACTION_EXPIRED))
            dropEnvelope(true);
        else {
            PacketDropDetails details;
            details.setReason(OTHER_PACKET_DROP);
            completeCurrentFrame(false, &details);
        }
        return;
    }
    auto data = packet->findTag<Ieee802154MacDataInd>();
    if (!data || !identityMatches()) {
        dropReceived(packet, OTHER_PACKET_DROP);
        return;
    }
    const auto& indication = data->indication;
    auto pan = domain->getPanId();
    auto local = domain->getPeer(networkInterface).address;
    if (indication.frameVersion > 1 || indication.security.securityLevel != 0 ||
            indication.destinationPanId != pan || indication.effectiveSourcePanId.value_or(indication.sourcePanId.value_or(0xffff)) != pan ||
            !indication.sourceAddress.isExtended() || indication.sourceAddress.isExtendedGroup() ||
            (!indication.destinationAddress.isShortBroadcast() && indication.destinationAddress != Ieee802154Address::fromExtended(local.getInt()))) {
        dropReceived(packet, NOT_ADDRESSED_TO_US);
        return;
    }
    LowpanAddress source(LowpanAddress::EXTENDED, indication.sourceAddress.getExtended());
    if (!domain->contains(source)) {
        dropReceived(packet, NOT_ADDRESSED_TO_US);
        return;
    }
    packet->clearTags();
    auto address = packet->addTag<LowpanAddressInd>();
    address->setSrcAddress(source);
    address->setDestAddress(indication.destinationAddress.isShortBroadcast() ? LowpanAddress(LowpanAddress::SHORT, 0xffff) : local);
    address->setSrcPanId(pan);
    address->setDestPanId(pan);
    packet->addTag<InterfaceInd>()->setInterfaceId(networkInterface->getInterfaceId());
    packet->addTag<PacketProtocolTag>()->setProtocol(&lowpanProtocol);
    sendUp(packet);
}

void LowpanManagedMac::handleStartOperation(LifecycleOperation *operation)
{
    draining = false;
    MacProtocolBase::handleStartOperation(operation);
}

void LowpanManagedMac::handleStopOperation(LifecycleOperation *operation)
{
    cancelEvent(submit);
    failPendingFrames();
    MacProtocolBase::handleStopOperation(operation);
}

void LowpanManagedMac::handleCrashOperation(LifecycleOperation *operation)
{
    cancelEvent(submit);
    failPendingFrames();
    MacProtocolBase::handleCrashOperation(operation);
}

} // namespace inet::lowpan
