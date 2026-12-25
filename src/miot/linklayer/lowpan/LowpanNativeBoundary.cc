// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/linklayer/lowpan/LowpanNativeBoundary.h"
#include "miot/linklayer/lowpan/LowpanNativeMacBase.h"
#include "inet/common/ModuleAccess.h"
namespace inet { namespace lowpan {
Define_Module(LowpanNativeBoundary);
void LowpanNativeBoundary::initialize(int stage)
{
    LowpanBoundaryBase::initialize(stage);
    if (stage == INITSTAGE_LOCAL)
        domain = getModuleFromPar<LowpanNativeLinkDomain>(par("linkDomainModule"), this);
}
bool LowpanNativeBoundary::isMacDomainValid(cModule *module) const
{
    domain->getPeer(networkInterface);
    auto native = dynamic_cast<LowpanNativeMacBase *>(module);
    return native != nullptr && native->getLinkDomain() == domain;
}
bool LowpanNativeBoundary::isTransmissionOperational() const
{
    auto native = dynamic_cast<const LowpanNativeMacBase *>(mac);
    return native && native->isTransmissionOperational();
}
bool LowpanNativeBoundary::canPushSomePacket(const cGate *gate) const
{
    return isTransmissionOperational() && LowpanBoundaryBase::canPushSomePacket(gate);
}
bool LowpanNativeBoundary::canPushPacket(Packet *packet, const cGate *gate) const
{
    return isTransmissionOperational() && LowpanBoundaryBase::canPushPacket(packet, gate);
}
void LowpanNativeBoundary::dropRefusedPacket(Packet *packet)
{
    auto reason = isTransmissionOperational() ? QUEUE_OVERFLOW : INTERFACE_DOWN;
    // Borrow the boundary-owned original only for the synchronous result call.
    handlePushPacketProcessed(packet, inputGate, false);
    dropPacket(packet, reason);
}
LowpanAddress LowpanNativeBoundary::getLinkAddress() const { return domain->getPeer(networkInterface).address; }
uint16_t LowpanNativeBoundary::getPanId() const { return domain->getPanId(); }
const LowpanAddress *LowpanNativeBoundary::resolveNeighbor(const Ipv6Address& nextHop) const
{
    return domain->resolveNeighbor(networkInterface->getId(), nextHop);
}
void LowpanNativeBoundary::handleMessage(cMessage *message)
{
    if (message->getArrivalGate() != gate("lowerLayerIn")) {
        PacketPusherBase::handleMessage(message);
        return;
    }
    auto packet = check_and_cast<Packet *>(message);
    packet->getTag<LowpanAddressInd>(); // Native MAC owns decoded receive metadata.
    send(packet, "upperLayerOut");
}
} }
