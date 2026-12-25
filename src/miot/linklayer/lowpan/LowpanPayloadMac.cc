// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/linklayer/lowpan/LowpanPayloadMac.h"

#include "inet/common/ProtocolTag_m.h"
#include "inet/linklayer/common/InterfaceTag_m.h"
#include "inet/linklayer/common/MacAddressTag_m.h"
#include "inet/linklayer/ieee802154/Ieee802154MacHeader_m.h"

namespace inet { namespace lowpan {

Define_Module(LowpanPayloadMac);

void LowpanPayloadMac::initialize(int stage)
{
    Ieee802154Mac::initialize(stage);
    if (stage == INITSTAGE_LOCAL) {
        const char *name = par("upperLayerProtocol");
        upperLayerProtocol = *name ? Protocol::getProtocol(name) : nullptr;
    }
}

void LowpanPayloadMac::encapsulate(Packet *packet)
{
    if (!upperLayerProtocol)
        return Ieee802154Mac::encapsulate(packet);
    if (packet->getTag<PacketProtocolTag>()->getProtocol() != upperLayerProtocol)
        throw cRuntimeError("Payload protocol does not match configured upperLayerProtocol");

    // The legacy serializer puts this field in the source PAN ID.
    auto header = makeShared<Ieee802154MacHeader>();
    header->setChunkLength(b(headerLength));
    header->setNetworkProtocol(0xffff);
    header->setDestAddr(packet->getTag<MacAddressReq>()->getDestAddress());
    header->setSrcAddr(networkInterface->getMacAddress());
    if (useMACAcks)
        header->setSequenceId(SeqNrParent[header->getDestAddr()]++);
    delete packet->removeControlInfo();
    packet->insertAtFront(header);
    packet->addTagIfAbsent<PacketProtocolTag>()->setProtocol(&Protocol::ieee802154);
}

void LowpanPayloadMac::decapsulate(Packet *packet)
{
    auto header = packet->peekAtFront<Ieee802154MacHeader>();
    auto addresses = packet->addTagIfAbsent<MacAddressInd>();
    addresses->setDestAddress(header->getDestAddr());
    if (!upperLayerProtocol)
        return Ieee802154Mac::decapsulate(packet);
    packet->popAtFront<Ieee802154MacHeader>();
    addresses->setSrcAddress(header->getSrcAddr());
    packet->addTagIfAbsent<InterfaceInd>()->setInterfaceId(networkInterface->getInterfaceId());
    packet->addTagIfAbsent<DispatchProtocolReq>()->setProtocol(upperLayerProtocol);
    packet->addTagIfAbsent<PacketProtocolTag>()->setProtocol(upperLayerProtocol);
}

} } // namespace inet::lowpan
