// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/linklayer/lowpan/LowpanNativeMacBase.h"

#include "inet/common/ProtocolTag_m.h"
#include "inet/queueing/contract/IPacketFilterFunction.h"
#include "miot/linklayer/ieee802154/Ieee802154Tsch.h"
#include "miot/linklayer/ieee802154/TschJoinTag_m.h"
#include "miot/linklayer/lowpan/LowpanPacketDropDetails_m.h"
#include "inet/linklayer/common/InterfaceTag_m.h"
#include "miot/linklayer/ieee802154/Ieee802154InterfaceData.h"
#include "miot/linklayer/ieee802154/Ieee802154MacServiceTag.h"
#include "miot/linklayer/lowpan/LowpanProtocol.h"

namespace inet::lowpan {

namespace {

Ieee802154Address destinationOf(const Packet *packet)
{
    auto dest = packet->getTag<LowpanTransmissionReq>()->getDestAddress();
    return dest.getMode() == LowpanAddress::SHORT ? Ieee802154Address::fromShort(dest.getInt()) : Ieee802154Address::fromExtended(dest.getInt());
}

struct CellFilter : queueing::IPacketFilterFunction
{
    Ieee802154Address peer;
    explicit CellFilter(const Ieee802154Address& peer) : peer(peer) {}
    bool matchesPacket(const Packet *packet) const override {
        bool expired = packet->getTag<LowpanTransmissionReq>()->getDeliveryDeadline() <= simTime();
        return peer.isNone() ? expired : !expired && destinationOf(packet) == peer;
    }
};

} // namespace

class LowpanManagedMac : public LowpanNativeMacBase, public ITschQueue
{
  protected:
    cMessage *submit = nullptr;
    cMessage *expiry = nullptr;
    uint8_t handle = 0;
    Packet *pullMatching(const Ieee802154Address& peer);
    virtual std::vector<Ieee802154Address> pendingDestinations() const override;
    virtual void reportAttempt(bool success) override;
    virtual void requestFrame(const Ieee802154Address& peer) override;

    bool identityMatches(bool joining = false) const;
    virtual void initialize(int stage) override;
    virtual void startNextFrame() override;
    virtual void handleSelfMessage(cMessage *message) override;
    virtual void handleLowerPacket(Packet *packet) override;
    virtual void handleStartOperation(LifecycleOperation *operation) override;
    virtual void handleStopOperation(LifecycleOperation *operation) override;
    virtual void handleCrashOperation(LifecycleOperation *operation) override;

  public:
    virtual ~LowpanManagedMac() { cancelAndDelete(submit); cancelAndDelete(expiry); }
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
    if (stage == INITSTAGE_LOCAL) {
        submit = new cMessage("submitLowpanData");
        tsch = getParentModule()->hasPar("enableTsch") && getParentModule()->par("enableTsch").boolValue();
        if (tsch) {
            expiry = new cMessage("tschQueueExpiry");
            auto mac = getParentModule()->getSubmodule("mac");
            if (mac->par("modelTschSecurity").boolValue())
                tschKey = checked_int_cast<uint8_t>(mac->par("tschDataKeyIndex").intValue());
        }
    }
    else if (stage == INITSTAGE_LAST) {
        auto mac = networkInterface->getSubmodule("mac");
        if (threadMode && (tsch || !mac->par("modelThreadSecurity").boolValue() ||
                mac->par("threadDataKeyIndex").intValue() < 1 || mac->par("threadDataKeyIndex").intValue() > 255))
            throw cRuntimeError("Thread managed mode requires the legacy simulated security profile and key index 1..255");
        // An unassociated station starts with the broadcast PAN. DATA still requires the actual PAN.
        bool joining = mac->par("enableManagement").boolValue() && *mac->par("managementClientModule").stringValue();
        if (!identityMatches(joining))
            throw cRuntimeError("Managed LoWPAN requires the domain PAN and individual extended address on the MAC");
        if (maxLifetime <= SIMTIME_ZERO || domain->getMaximumPropagationDelay(networkInterface) > SimTime(mac->par("maxPropagationDelay")))
            throw cRuntimeError("Invalid managed LoWPAN lifetime or insufficient MAC propagation bound");
    }
}

std::vector<Ieee802154Address> LowpanManagedMac::pendingDestinations() const
{
    Enter_Method_Silent();
    std::vector<Ieee802154Address> peers;
    if (isTransmissionOperational() && !currentTxFrame && !completing)
        for (int i = 0; i < txQueue->getNumPackets(); ++i) {
            auto packet = txQueue->getPacket(i);
            if (packet->getTag<LowpanTransmissionReq>()->getDeliveryDeadline() > simTime())
                peers.push_back(destinationOf(packet));
        }
    return peers;
}

Packet *LowpanManagedMac::pullMatching(const Ieee802154Address& peer)
{
    auto gate = this->gate(upperLayerInGateId)->getPathStartGate();
    CellFilter filter(peer);
    if (!txQueue->canPullPacket(gate,&filter))
        return nullptr;
    auto packet = txQueue->pullPacket(gate,&filter);
    take(packet);
    packet->setArrival(getId(),upperLayerInGateId,simTime());
    emit(packetReceivedFromUpperSignal,packet);
    return packet;
}

void LowpanManagedMac::reportAttempt(bool success)
{
    Enter_Method_Silent();
    if (currentTxFrame && !draining)
        emit(registerSignal("lowpanUnicastAttempt"),success,currentTxFrame);
}

void LowpanManagedMac::requestFrame(const Ieee802154Address& peer)
{
    Enter_Method_Silent();
    if (isTransmissionOperational() && !completing && !currentTxFrame) {
        completing = true;
        currentTxFrame = pullMatching(peer);
        completing = false;
        if (currentTxFrame)
            scheduleAt(simTime(),submit);
        startNextFrame();
    }
}

void LowpanManagedMac::startNextFrame()
{
    if (tsch) {
        if (!isTransmissionOperational() || completing)
            return;
        cancelEvent(expiry);
        std::optional<simtime_t> first;
        for (int i = 0; i < txQueue->getNumPackets(); ++i) {
            auto deadline = txQueue->getPacket(i)->getTag<LowpanTransmissionReq>()->getDeliveryDeadline();
            if (!first || deadline < *first)
                first = deadline;
        }
        if (first)
            scheduleAt(std::max(simTime(),*first),expiry);
        return;
    }
    if (isTransmissionOperational() && !completing && !currentTxFrame && !submit->isScheduled() && canDequeuePacket())
        scheduleAt(simTime(), submit);
}

void LowpanManagedMac::handleSelfMessage(cMessage *message)
{
    if (message == expiry) {
        completing = true;
        while (auto packet = pullMatching({})) {
            LowpanPacketDropDetails details;
            details.setReason(OTHER_PACKET_DROP);
            details.setLowpanReason(LOWPAN_LOWER_LIFETIME_EXPIRED);
            emit(packetDroppedSignal,packet,&details);
            if (completionProducer) completionProducer.handlePushPacketProcessed(packet,false);
            delete packet;
        }
        completing = false;
        startNextFrame();
        return;
    }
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
    if (currentTxFrame->findTag<TschJoinTag>()) msdu->addTag<TschJoinTag>();
    msdu->addTag<Ieee802154DeliveryDeadlineReq>()->deadline = envelope->getDeliveryDeadline();
    auto& request = msdu->addTag<Ieee802154MacDataReq>()->request;
    request.legacyTx = !tsch;
    if (tschKey) request.security = {5,1,{},tschKey};
    if (threadMode) request.security = {5,1,{},checked_int_cast<uint8_t>(networkInterface->getSubmodule("mac")->par("threadDataKeyIndex").intValue())};
    request.msduHandle = ++handle;
    request.sourceAddressMode = envelope->getSrcAddress().getMode() == LowpanAddress::SHORT ? Ieee802154Address::AddressType::SHORT : Ieee802154Address::AddressType::EXTENDED;
    request.destinationPanId = envelope->getDestPanId();
    auto destination = envelope->getDestAddress();
    request.destinationAddress = destination.getMode() == LowpanAddress::SHORT ? Ieee802154Address::fromShort(destination.getInt()) :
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
    auto expectedKey = threadMode ? checked_int_cast<uint8_t>(networkInterface->getSubmodule("mac")->par("threadDataKeyIndex").intValue()) : tschKey;
    auto identity = networkInterface->getProtocolData<Ieee802154InterfaceData>();
    if ((tsch ? indication.frameVersion != 2 : indication.frameVersion > 1) || indication.security.securityLevel != (expectedKey ? 5 : 0) ||
            (expectedKey && (indication.security.keyIdMode != 1 || indication.security.keyIndex != expectedKey)) ||
            indication.destinationPanId != pan || indication.effectiveSourcePanId.value_or(indication.sourcePanId.value_or(0xffff)) != pan ||
            (indication.sourceAddress.isExtended() ? indication.sourceAddress.isExtendedGroup() :
                !threadMode || !indication.sourceAddress.isShort() || indication.sourceAddress.getShort() >= 0xfffe) ||
            (!indication.destinationAddress.isShortBroadcast() && indication.destinationAddress != Ieee802154Address::fromExtended(local.getInt()) &&
                (!threadMode || indication.destinationAddress != identity->getShortAddress()))) {
        dropReceived(packet, NOT_ADDRESSED_TO_US);
        return;
    }
    LowpanAddress source = indication.sourceAddress.isShort() ? LowpanAddress(LowpanAddress::SHORT, indication.sourceAddress.getShort()) : LowpanAddress(LowpanAddress::EXTENDED, indication.sourceAddress.getExtended());
    if (!domain->contains(source)) {
        dropReceived(packet, NOT_ADDRESSED_TO_US);
        return;
    }
    packet->clearTags();
    auto address = packet->addTag<LowpanAddressInd>();
    address->setSrcAddress(source);
    address->setDestAddress(indication.destinationAddress.isShort() ? LowpanAddress(LowpanAddress::SHORT, indication.destinationAddress.getShort()) : local);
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
    if (expiry) cancelEvent(expiry);
    cancelEvent(submit);
    failPendingFrames();
    MacProtocolBase::handleStopOperation(operation);
}

void LowpanManagedMac::handleCrashOperation(LifecycleOperation *operation)
{
    if (expiry) cancelEvent(expiry);
    cancelEvent(submit);
    failPendingFrames();
    MacProtocolBase::handleCrashOperation(operation);
}

} // namespace inet::lowpan
