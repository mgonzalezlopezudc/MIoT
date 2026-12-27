// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/linklayer/lowpan/LowpanNativeMacBase.h"
#include "miot/linklayer/ieee802154/Ieee802154FrameLayout.h"
#include "miot/linklayer/ieee802154/Ieee802154InterfaceData.h"
#include "miot/linklayer/lowpan/LowpanNativeBoundary.h"
#include "miot/linklayer/lowpan/LowpanProtocol.h"
#include "miot/linklayer/lowpan/LowpanPacketDropDetails_m.h"
#include "miot/linklayer/lowpan/wire/Ieee802154FrameHeader_m.h"
#include "miot/linklayer/lowpan/wire/Ieee802154FrameFormat.h"
#include "inet/common/ModuleAccess.h"
#include "inet/common/ProtocolTag_m.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/SignalTag_m.h"

namespace inet { namespace lowpan {

void LowpanNativeMacBase::initialize(int stage)
{
    MacProtocolBase::initialize(stage);
    if (stage == INITSTAGE_LOCAL) {
        domain = getModuleFromPar<LowpanNativeLinkDomain>(par("linkDomainModule"), this);
        txQueue = getQueue(gate(upperLayerInGateId));
        maxLifetime = par("maxLowerDeliveryLifetime");
        threadMode = hasPar("threadMode") && par("threadMode").boolValue();
    }
    else if (stage == INITSTAGE_QUEUEING) {
        auto queue = check_and_cast<cModule *>(txQueue.get());
        auto boundary = dynamic_cast<LowpanNativeBoundary *>(queue->gate("in")->getPathStartGate()->getOwnerModule());
        if (boundary) {
            if (boundary->getParentModule() != networkInterface || boundary->getLinkDomain() != domain)
                throw cRuntimeError("Native completion requires the same-interface native boundary and bounded queue");
            completionProducer.reference(queue->gate("in"), true, -1);
        }
    }
}

void LowpanNativeMacBase::configureNetworkInterface()
{
    auto address = domain->getPeer(networkInterface).address;
    uint64_t iid = address.getInt() ^ UINT64_C(0x0200000000000000);
    networkInterface->setInterfaceToken(InterfaceToken(uint32_t(iid), uint32_t(iid >> 32), 64));
    networkInterface->setMtu(1280);
    networkInterface->setDatarate(250000);
    networkInterface->setBroadcast(true);
    networkInterface->setMulticast(true);
    networkInterface->setProtocol(&lowpanProtocol);
}

bool LowpanNativeMacBase::isRequestValid(const LowpanAddressReq& request) const
{
    auto local = domain->getPeer(networkInterface).address;
    if (threadMode) {
        auto identity = networkInterface->getProtocolData<Ieee802154InterfaceData>();
        if (identity && identity->getShortAddress().getShort() < 0xfffe)
            local = LowpanAddress(LowpanAddress::SHORT, identity->getShortAddress().getShort());
    }
    return request.getSrcAddress() == local && request.getSrcPanId() == domain->getPanId() &&
        request.getDestPanId() == domain->getPanId() && (request.getDestAddress().isBroadcast() || domain->contains(request.getDestAddress()));
}

int LowpanNativeMacBase::payloadLimit(const LowpanAddress& source, const LowpanAddress& destination) const
{
    bool broadcast = destination.isBroadcast();
    if (threadMode) {
        auto layout = Ieee802154FrameLayout::fromControl(1, destination.getMode(), source.getMode(), true, false);
        return Ieee802154FrameFormat::MAX_FRAME_BYTES - Ieee802154FrameFormat::FCS_BYTES - layout->headerLength() - 10;
    }
    if (!tsch)
        return Ieee802154FrameFormat::getPayloadLimit(broadcast);
    // The 10 ms template accommodates a 127-octet PSDU. Version 2 uses
    // both PAN fields for an uncompressed short broadcast with extended source.
    auto layout = Ieee802154FrameLayout::fromControl(2,broadcast ? 2 : 3,3,false,false);
    return Ieee802154FrameFormat::MAX_FRAME_BYTES - Ieee802154FrameFormat::FCS_BYTES - layout->headerLength() - (tschKey ? 6 : 0);
}

Ptr<const LowpanTransmissionReq> LowpanNativeMacBase::prepareTransmission(const LowpanAddressReq& request) const
{
    if (!isRequestValid(request)) throw cRuntimeError("Invalid native LoWPAN request tuple");
    auto prepared = makeShared<LowpanTransmissionReq>();
    prepared->setSrcAddress(request.getSrcAddress());
    prepared->setDestAddress(request.getDestAddress());
    prepared->setSrcPanId(request.getSrcPanId());
    prepared->setDestPanId(request.getDestPanId());
    prepared->setProfile(2);
    prepared->setPayloadLimit(payloadLimit(request.getSrcAddress(), request.getDestAddress()));
    prepared->setDeliveryDeadline(simTime() + maxLifetime);
    return prepared;
}

bool LowpanNativeMacBase::isPreparedValid(const Packet *packet, bool encapsulated) const
{
    auto request = packet->findTag<LowpanTransmissionReq>();
    auto protocol = packet->findTag<PacketProtocolTag>();
    if (!request || !isRequestValid(*request) || request->getProfile() != 2 ||
        request->getPayloadLimit() != payloadLimit(request->getSrcAddress(), request->getDestAddress()) ||
        request->getDeliveryDeadline() < SIMTIME_ZERO || packet->findTag<SignalBitrateReq>() ||
        !protocol || protocol->getProtocol() != &lowpanProtocol || packet->getDataLength().get() % 8 != 0)
        return false;
    if (!encapsulated) return packet->getDataLength() <= B(request->getPayloadLimit());
    auto header = packet->peekAtFront<Ieee802154FrameHeader>();
    return header->getSourceAddress() == request->getSrcAddress() && header->getDestinationAddress() == request->getDestAddress() &&
        header->getPanId() == request->getDestPanId() && packet->getDataLength() <= B(Ieee802154FrameFormat::MAX_FRAME_BYTES);
}

void LowpanNativeMacBase::dropEnvelope(bool expired)
{
    LowpanPacketDropDetails details;
    details.setReason(OTHER_PACKET_DROP);
    details.setLowpanReason(expired ? LOWPAN_LOWER_LIFETIME_EXPIRED : LOWPAN_ENVELOPE_INVALIDATED);
    completeCurrentFrame(false, &details);
}

void LowpanNativeMacBase::completeCurrentFrame(bool successful, PacketDropDetails *details)
{
    auto packet = currentTxFrame;
    currentTxFrame = nullptr;
    bool previousCompleting = completing;
    completing = true;
    resetAfterTransmission();
    if (details) emit(packetDroppedSignal, packet, details);
    if (completionProducer) completionProducer.handlePushPacketProcessed(packet, successful);
    delete packet;
    completing = previousCompleting;
    startNextFrame();
}

void LowpanNativeMacBase::failPendingFrames()
{
    draining = true;
    bool previousCompleting = completing;
    completing = true;
    std::vector<Packet *> frames;
    if (currentTxFrame) { frames.push_back(currentTxFrame); currentTxFrame = nullptr; }
    // Take every original before callbacks; native readiness rejects reentrant admission.
    while (canDequeuePacket()) frames.push_back(dequeuePacket());
    PacketDropDetails details;
    details.setReason(INTERFACE_DOWN);
    for (auto packet : frames) {
        emit(packetDroppedSignal, packet, &details);
        if (completionProducer) completionProducer.handlePushPacketProcessed(packet, false);
        delete packet;
    }
    completing = previousCompleting;
}

void LowpanNativeMacBase::dropReceived(Packet *packet, PacketDropReason reason)
{
    PacketDropDetails details;
    details.setReason(reason);
    emit(packetDroppedSignal, packet, &details);
    delete packet;
}

void LowpanNativeMacBase::handleUpperPacket(Packet *) { throw cRuntimeError("Native LoWPAN MAC requires its bounded pull queue"); }
queueing::IPassivePacketSource *LowpanNativeMacBase::getProvider(const cGate *gate) { return gate->getId() == upperLayerInGateId ? txQueue.get() : nullptr; }
void LowpanNativeMacBase::handleCanPullPacketChanged(const cGate *) { Enter_Method("handleCanPullPacketChanged"); startNextFrame(); }
void LowpanNativeMacBase::handlePullPacketProcessed(Packet *, const cGate *, bool) { throw cRuntimeError("Native MAC does not support asynchronous pulls"); }
} }
