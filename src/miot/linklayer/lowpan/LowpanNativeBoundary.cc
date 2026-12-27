// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/linklayer/lowpan/LowpanNativeBoundary.h"
#include "miot/linklayer/lowpan/LowpanNativeMacBase.h"
#include "miot/linklayer/ieee802154/Ieee802154InterfaceData.h"
#include "inet/common/ModuleAccess.h"
namespace inet { namespace lowpan {
Define_Module(LowpanNativeBoundary);
void LowpanNativeBoundary::initialize(int stage)
{
    LowpanBoundaryBase::initialize(stage);
    if (stage == INITSTAGE_LOCAL)
        domain = getModuleFromPar<LowpanNativeLinkDomain>(par("linkDomainModule"), this);
    else if (stage == INITSTAGE_LAST) {
        auto bridge = networkInterface->getSubmodule("bridge");
        if (par("threadMode").boolValue() && (!bridge || !bridge->hasPar("threadMode") || !bridge->par("threadMode").boolValue()))
            throw cRuntimeError("Thread boundary requires Thread managed bridge mode");
        if (bridge && bridge->hasPar("threadMode") && bridge->par("threadMode").boolValue() && !par("threadMode").boolValue())
            throw cRuntimeError("Thread managed bridge requires Thread boundary mode");
    }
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
LowpanAddress LowpanNativeBoundary::getLinkAddress() const {
    if (par("threadMode").boolValue()) {
        auto identity = networkInterface->getProtocolData<Ieee802154InterfaceData>();
        if (identity && identity->getShortAddress().isShort() && identity->getShortAddress().getShort() < 0xfffe)
            return LowpanAddress(LowpanAddress::SHORT, identity->getShortAddress().getShort());
    }
    return domain->getPeer(networkInterface).address;
}
bool LowpanNativeBoundary::acceptsDestination(const LowpanAddress& address) const {
    return ILowpanLink::acceptsDestination(address) ||
            (par("threadMode").boolValue() && address == domain->getPeer(networkInterface).address);
}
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
