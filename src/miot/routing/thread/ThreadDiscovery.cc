// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/routing/thread/ParentDiscovery.h"

#include <memory>

#include "inet/applications/base/ApplicationBase.h"
#include "inet/common/ModuleAccess.h"
#include "inet/common/packet/chunk/BytesChunk.h"
#include "inet/linklayer/common/InterfaceTag_m.h"
#include "inet/networklayer/common/HopLimitTag_m.h"
#include "inet/networklayer/common/L3AddressTag_m.h"
#include "inet/networklayer/common/NextHopAddressTag_m.h"
#include "inet/networklayer/ipv6/Ipv6InterfaceData.h"
#include "inet/transportlayer/common/L4PortTag_m.h"
#include "inet/transportlayer/contract/udp/UdpSocket.h"
#include "miot/linklayer/lowpan/LowpanNativeLinkDomain.h"

namespace inet::thread {

class ThreadDiscovery : public ApplicationBase, public UdpSocket::ICallback
{
    static constexpr int MLE_PORT = 19788;
    UdpSocket socket;
    NetworkInterface *radioInterface = nullptr;
    lowpan::LowpanNativeLinkDomain *domain = nullptr;
    cMessage *timer = nullptr;
    bool leader = false;
    uint32_t context = 0;
    uint64_t nextCounter = 0;
    std::optional<uint32_t> lastCounter;
    Ipv6Address peer;
    std::optional<uint64_t> challenge;
    std::optional<DiscoveryMessage> candidate;
    simtime_t deadline;
    int attempts = 0;
    int requestsSent = 0, responsesSent = 0, rejected = 0, stale = 0, expired = 0;

    uint64_t newChallenge();
    void transmit(const Ipv6Address& destination, DiscoveryMessage message);
    void onTimer();
    void handleDiscovery(const Ipv6Address& source, const DiscoveryMessage& message);

  protected:
    void initialize(int stage) override;
    void finish() override;
    void handleStartOperation(LifecycleOperation *) override;
    void handleStopOperation(LifecycleOperation *) override;
    void handleCrashOperation(LifecycleOperation *operation) override { handleStopOperation(operation); }
    void handleMessageWhenUp(cMessage *msg) override;
    void socketDataArrived(UdpSocket *, Packet *packet) override;
    void socketErrorArrived(UdpSocket *, Indication *error) override { delete error; }
    void socketClosed(UdpSocket *) override {}

  public:
    ~ThreadDiscovery() override { cancelAndDelete(timer); }
};

Define_Module(ThreadDiscovery);

void ThreadDiscovery::initialize(int stage)
{
    ApplicationBase::initialize(stage);
    if (stage != INITSTAGE_LOCAL)
        return;
    radioInterface = getModuleFromPar<NetworkInterface>(par("interfaceModule"), this);
    domain = getModuleFromPar<lowpan::LowpanNativeLinkDomain>(par("linkDomainModule"), this);
    leader = par("role").stdstringValue() == "leader";
    context = checked_int_cast<uint32_t>(par("context").intValue());
    if ((!leader && par("role").stdstringValue() != "child") || !context ||
        par("maxRequests").intValue() < 1 || par("maxRequests").intValue() > INT_MAX ||
        par("startDelay").doubleValue() < 0 || par("responseDelay").doubleValue() < 0 ||
        par("responseWindow").doubleValue() <= 0)
        throw cRuntimeError("Invalid MLE discovery parameters");
    timer = new cMessage(leader ? "sendParentResponse" : "parentSearch");
}

void ThreadDiscovery::handleStartOperation(LifecycleOperation *)
{
    socket.setOutputGate(gate("socketOut"));
    socket.setCallback(this);
    socket.bind(MLE_PORT);
    socket.setTimeToLive(255);
    socket.setMulticastLoop(false);
    if (leader)
        socket.joinMulticastGroup(Ipv6Address::ALL_ROUTERS_2, radioInterface->getInterfaceId());
    else {
        socket.setMulticastOutputInterface(radioInterface->getInterfaceId());
        attempts = 0;
        scheduleAfter(par("startDelay"), timer);
    }
}

void ThreadDiscovery::handleStopOperation(LifecycleOperation *)
{
    cancelEvent(timer);
    socket.destroy();
    if (leader && !peer.isUnspecified())
        domain->removeDynamicNeighbor(radioInterface->getId(), peer, this);
    challenge.reset();
    candidate.reset();
    // Preserve the peer's replay watermark and our counter across a warm restart.
}

uint64_t ThreadDiscovery::newChallenge()
{
    uint64_t result = 0;
    for (int i = 0; i < 4; ++i)
        result = (result << 16) | intuniform(0, 65535);
    return result;
}

void ThreadDiscovery::transmit(const Ipv6Address& destination, DiscoveryMessage message)
{
    if (nextCounter > UINT32_MAX)
        throw cRuntimeError("MLE frame counter exhausted");
    message.counter = nextCounter++;
    const auto& local = radioInterface->getProtocolData<Ipv6InterfaceData>()->getLinkLocalAddress();
    if (local.isUnspecified())
        throw cRuntimeError("MLE discovery requires a link-local address");
    auto packet = new Packet(leader ? "ParentResponse" : "ParentRequest");
    packet->insertAtBack(makeShared<BytesChunk>(message.encode(context)));
    packet->addTag<L3AddressReq>()->setSrcAddress(local);
    packet->addTag<InterfaceReq>()->setInterfaceId(radioInterface->getInterfaceId());
    // With a pinned interface, IPv6 needs an explicit unicast next hop
    // for the native 6LoWPAN resolver to find the temporary binding.
    if (!destination.isMulticast())
        packet->addTag<NextHopAddressReq>()->setNextHopAddress(destination);
    EV_INFO << packet->getName() << " from " << local << " to " << destination
            << " counter=" << message.counter << " bytes=" << packet->getByteLength() << endl;
    emit(packetSentSignal, packet);
    socket.sendTo(packet, destination, MLE_PORT);
}

void ThreadDiscovery::onTimer()
{
    if (leader) {
        transmit(peer, {DiscoveryMessage::PARENT_RESPONSE, 0, newChallenge(), *challenge, 0x0400});
        ++responsesSent;
        challenge.reset();
        return;
    }
    if (challenge) {
        ++expired;
        challenge.reset();
        EV_INFO << "Parent search window expired for attempt " << attempts << endl;
    }
    if (attempts < par("maxRequests").intValue()) {
        ++attempts;
        ++requestsSent;
        challenge = newChallenge();
        transmit(Ipv6Address::ALL_ROUTERS_2, {DiscoveryMessage::PARENT_REQUEST, 0, *challenge});
        deadline = simTime() + par("responseWindow");
        scheduleAt(deadline, timer);
    }
}

void ThreadDiscovery::handleMessageWhenUp(cMessage *msg)
{
    if (msg == timer)
        onTimer();
    else
        socket.processMessage(msg);
}

void ThreadDiscovery::socketDataArrived(UdpSocket *, Packet *packet)
{
    std::unique_ptr<Packet> owner(packet);
    emit(packetReceivedSignal, packet);
    const auto& addresses = packet->getTag<L3AddressInd>();
    const auto& source = addresses->getSrcAddress();
    const auto& target = addresses->getDestAddress();
    auto local = radioInterface->getProtocolData<Ipv6InterfaceData>()->getLinkLocalAddress();
    if (packet->getTag<InterfaceInd>()->getInterfaceId() != radioInterface->getInterfaceId() ||
        packet->getTag<L4PortInd>()->getSrcPort() != MLE_PORT || packet->getTag<HopLimitInd>()->getHopLimit() != 255 ||
        source.getType() != L3Address::IPv6 || !source.toIpv6().isLinkLocal() || source == local ||
        target != (leader ? Ipv6Address::ALL_ROUTERS_2 : local)) {
        ++rejected;
        EV_WARN << "Rejected MLE transport envelope from " << source << " to " << target << endl;
        return;
    }
    if (packet->getDataLength() < B(16)) {
        ++rejected;
        return;
    }
    auto message = DiscoveryMessage::decode(packet->peekDataAsBytes()->getBytes(), context);
    if (!message || message->command != (leader ? DiscoveryMessage::PARENT_REQUEST : DiscoveryMessage::PARENT_RESPONSE)) {
        ++rejected;
        EV_WARN << "Rejected MLE message or context from " << source << endl;
        return;
    }
    handleDiscovery(source.toIpv6(), *message);
}

void ThreadDiscovery::handleDiscovery(const Ipv6Address& source, const DiscoveryMessage& message)
{
    // One peer per endpoint in this profile. A second peer must never inherit
    // the first one's pending response or counter state.
    if ((!peer.isUnspecified() && peer != source) || (lastCounter && message.counter <= *lastCounter)) {
        ++rejected;
        return;
    }
    if (leader) {
        if (challenge) {
            ++rejected;
            EV_INFO << "Parent Response already pending for " << peer << endl;
            return;
        }
        // This profile uses a modified EUI-64 interface identifier. Bind only
        // the return link of a validated request, without a static neighbor.
        uint64_t iid = (uint64_t(source.words()[2]) << 32) | source.words()[3];
        LowpanAddress address(LowpanAddress::EXTENDED, iid ^ UINT64_C(0x0200000000000000));
        auto replyAt = simTime() + par("responseDelay");
        if (!domain->contains(address) || !domain->installDynamicNeighbor(radioInterface->getId(),
                source, address, replyAt + par("responseWindow"), this)) {
            ++rejected;
            return;
        }
        challenge = message.challenge;
        scheduleAt(replyAt, timer);
    }
    else {
        if (!challenge || simTime() >= deadline) {
            ++stale;
            EV_WARN << "Ignored Parent Response outside the search window from " << source << endl;
            return;
        }
        if (message.response != *challenge) {
            ++stale;
            EV_WARN << "Parent Response challenge mismatch on attempt " << attempts << endl;
            return;
        }
        cancelEvent(timer);
        challenge.reset();
        candidate = message;
        EV_INFO << "Parent candidate " << source << " locator=" << message.locator << " attempt=" << attempts << endl;
    }
    peer = source;
    lastCounter = message.counter;
}

void ThreadDiscovery::finish()
{
    recordScalar("parentRequestsSent", requestsSent);
    recordScalar("parentResponsesSent", responsesSent);
    recordScalar("discoveryRejected", rejected);
    recordScalar("staleResponses", stale);
    recordScalar("expiredWindows", expired);
    recordScalar("parentCandidates", candidate.has_value());
    if (candidate)
        recordScalar("candidateRloc16", candidate->locator);
    ApplicationBase::finish();
}

} // namespace inet::thread
