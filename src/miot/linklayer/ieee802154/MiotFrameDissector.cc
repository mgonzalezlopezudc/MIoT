//
// Copyright (C) 2018 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//


#include "inet/linklayer/ieee802154/Ieee802154ProtocolDissector.h"

#include "inet/common/FcsInd_m.h"
#include "inet/common/packet/dissector/ProtocolDissectorRegistry.h"
#include "miot/linklayer/ieee802154/Ieee802154FrameCodec.h"
#include "miot/linklayer/ieee802154/Ieee802154InformationElements.h"
#include "inet/linklayer/ieee802154/Ieee802154MacHeader_m.h"

namespace inet {

class MiotFrameDissector : public Ieee802154ProtocolDissector
{
  public:
    virtual void dissect(Packet *packet, const Protocol *protocol, ICallback& callback) const override;
};

void MiotFrameDissector::dissect(Packet *packet, const Protocol *protocol, ICallback& callback) const
{
    if (dynamicPtrCast<const Ieee802154MacHeader>(packet->peekAtFront()))
        return Ieee802154ProtocolDissector::dissect(packet, protocol, callback);

    callback.startProtocolDataUnit(&Protocol::ieee802154);
    auto typed = dynamicPtrCast<const Ieee802154Frame>(packet->peekAtFront());
    Ptr<const Ieee802154Frame> frame;
    if (typed)
        frame = typed;
    else {
        auto bytes = packet->peekDataAsBytes(Chunk::PF_ALLOW_INCOMPLETE | Chunk::PF_ALLOW_INCORRECT | Chunk::PF_ALLOW_IMPROPERLY_REPRESENTED);
        auto fcs = packet->findTag<FcsInd>();
        frame = Ieee802154FrameCodec::decode(bytes->getBytes(), !fcs || fcs->getHasFcs());
    }
    packet->popAtFront(packet->getDataLength(), Chunk::PF_ALLOW_ALL);
    bool invalidEnhanced = frame->getFrameVersion() == 2 &&
            std::holds_alternative<Ieee802154InformationElements::Error>(Ieee802154InformationElements::inspect(*frame));
    if (frame->getDecodeStatus() != Ieee802154FrameCodec::OK || invalidEnhanced || (frame->getFcsPresent() && !frame->getComputeFcs() && !frame->getFcsValid()))
        callback.markIncorrect();
    callback.visitChunk(frame, &Protocol::ieee802154);
    callback.endProtocolDataUnit(&Protocol::ieee802154);
}

// The stock dissector assumes that every PSDU starts with the legacy header.
// Keep its behavior for typed legacy frames and use the native codec for bytes.
static void registerFrameDissector()
{
    auto& registry = ProtocolDissectorRegistry::getInstance();
    auto previous = registry.getProtocolDissector(&Protocol::ieee802154);
    if (typeid(*previous) != typeid(Ieee802154ProtocolDissector))
        throw cRuntimeError("MIoT requires the INET 4.8 IEEE 802.15.4 dissector");
    registry.registerProtocolDissector(&Protocol::ieee802154, new MiotFrameDissector());
    delete previous;
}

EXECUTE_ON_SIMULATION_LIFECYCLE_EVENT(LF_POST_NETWORK_SETUP, registerFrameDissector());

} // namespace inet
