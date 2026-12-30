// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/routing/thread/ThreadDiscovery.h"

#include <algorithm>
#include <memory>

#include "inet/common/ModuleAccess.h"
#include "inet/common/packet/chunk/BytesChunk.h"
#include "inet/linklayer/common/InterfaceTag_m.h"
#include "inet/networklayer/common/HopLimitTag_m.h"
#include "inet/networklayer/common/L3AddressTag_m.h"
#include "inet/networklayer/common/NextHopAddressTag_m.h"
#include "inet/networklayer/ipv6/Ipv6InterfaceData.h"
#include "inet/transportlayer/common/L4PortTag_m.h"

namespace inet::thread {

Define_Module(ThreadDiscovery);

void ThreadDiscovery::initialize(int stage)
{
    ApplicationBase::initialize(stage);
    if (stage != INITSTAGE_LOCAL)
        return;
    radioInterface = getModuleFromPar<NetworkInterface>(par("interfaceModule"), this);
    domain = getModuleFromPar<lowpan::LowpanNativeLinkDomain>(par("linkDomainModule"), this);
    parentRole = par("role").stdstringValue() == "leader" || par("role").stdstringValue() == "router";
    context = checked_int_cast<uint32_t>(par("context").intValue());
    if ((!parentRole && par("role").stdstringValue() != "child") || !context ||
        par("maxRequests").intValue() < 1 || par("maxRequests").intValue() > INT_MAX ||
        par("startDelay").doubleValue() < 0 || par("responseDelay").doubleValue() < 0 ||
        par("responseWindow").doubleValue() <= 0)
        throw cRuntimeError("Invalid MLE discovery parameters");
    attach = par("attach");
    if (par("waitForProvisioning").boolValue() && (parentRole || !attach))
        throw cRuntimeError("Provisioning wait requires a child with attachment enabled");
    routing = par("routing");
    formPartitions = par("formPartitions");
    if (formPartitions && (!routing || par("leaderWeight").intValue() < 0 ||
            par("leaderWeight").intValue() > 255 || par("leaderTimeout").doubleValue() <= 2))
        throw cRuntimeError("Partition formation needs routing, an 8-bit weight and timeout above 2s");
    auto name = par("networkName").stdstringValue();
    auto seconds = par("activeSeconds").intValue();
    if (seconds < 1 || seconds >= (1LL << 48) || (!formPartitions && seconds != 1) ||
            name.empty() || name.size() > 16 || !std::all_of(name.begin(), name.end(),
                [](unsigned char c) { return c >= 32 && c <= 126; }))
        throw cRuntimeError("Invalid Thread active timestamp or network name");
    activeTimestamp = uint64_t(seconds) << 16;
    networkName.assign(name.begin(), name.end());
    auto pendingSeconds = par("pendingSeconds").intValue();
    auto pendingActiveSeconds = par("pendingActiveSeconds").intValue();
    auto pendingName = par("pendingNetworkName").stdstringValue();
    double pendingDelay = par("pendingDelay").doubleValue();
    if (pendingSeconds || pendingActiveSeconds || !pendingName.empty() || pendingDelay != 0) {
        if (!formPartitions || !parentRole || pendingSeconds < 1 || pendingSeconds >= (1LL << 48) ||
                pendingActiveSeconds <= seconds || pendingActiveSeconds >= (1LL << 48) ||
                pendingDelay < 0.001 || pendingDelay > 4294967 || pendingName.empty() || pendingName.size() > 16 ||
                !std::all_of(pendingName.begin(), pendingName.end(), [](unsigned char c) { return c >= 32 && c <= 126; }))
            throw cRuntimeError("Invalid staged Thread dataset");
        pendingTimestamp = uint64_t(pendingSeconds) << 16;
        pendingActiveTimestamp = uint64_t(pendingActiveSeconds) << 16;
        pendingNetworkName.assign(pendingName.begin(), pendingName.end());
    }
    pendingActivation = new cMessage("pendingDatasetActivation");
    if (routing && !attach)
        throw cRuntimeError("Thread routing requires attachment");
    auto promotion = par("promoteAt").doubleValue();
    auto demotion = par("demoteAt").doubleValue();
    bool automatic = par("autoRouterRoles").boolValue();
    if ((promotion >= 0 || automatic) && (parentRole || !routing || par("sleepy").boolValue() ||
            par("routerLocator").intValue() < 1024 || par("routerLocator").intValue() > 3072 ||
            par("routerLocator").intValue() % 1024 || (demotion >= 0 && demotion <= promotion)))
        throw cRuntimeError("Invalid bounded Thread role transition");
    if (automatic && (promotion >= 0 || demotion >= 0 || par("promoteBelowRouters").intValue() < 1 ||
            par("demoteAtRouters").intValue() < par("promoteBelowRouters").intValue() ||
            par("demoteAtRouters").intValue() > 2 || par("roleCheckInterval").doubleValue() <= 0 ||
            par("roleHoldTime").doubleValue() <= 0 ||
            par("routerObservationWindow").doubleValue() < par("roleCheckInterval").doubleValue()))
        throw cRuntimeError("Invalid autonomous Thread role thresholds");
    if (promotion < 0 && demotion >= 0)
        throw cRuntimeError("Thread demotion requires a scheduled promotion");
    if (promotion >= 0 || automatic) roleChange = new cMessage("threadRoleChange");
    if (routing && (parentRole || roleChange)) {
        requestLinks = new cMessage("linkRequest");
        acceptLink = new cMessage("linkAccept");
        advertise = new cMessage("advertise");
    }
    if (attach) {
        expiry = new cMessage("expireChild");
        update = new cMessage("childUpdate");
    }
    if (par("sleepy").boolValue()) {
        if (parentRole || !attach || par("pollPeriod").doubleValue() <= 0) throw cRuntimeError("Sleepy polling requires an attached child and positive period");
        poll = new cMessage("threadPoll");
    }
    timer = new cMessage(parentRole ? "sendParentResponse" : "parentSearch");
}

void ThreadDiscovery::handleStartOperation(LifecycleOperation *)
{
    if (pendingTimestamp) {
        if (pendingDeadline < SIMTIME_ZERO)
            pendingDeadline = simTime() + SimTime(par("pendingDelay").doubleValue());
        scheduleAt(std::max(simTime(), pendingDeadline), pendingActivation);
    }
    if (roleChange) {
        if (par("autoRouterRoles").boolValue()) scheduleAfter(par("roleCheckInterval"), roleChange);
        else scheduleAt(std::max(simTime(), SimTime(par("promoteAt").doubleValue())), roleChange);
    }
    if (attach)
        startAttachment();
    if (routing)
        startRouting();
    socket.setOutputGate(gate("socketOut"));
    socket.setCallback(this);
    socket.bind(MLE_PORT);
    socket.setTimeToLive(255);
    socket.setMulticastLoop(false);
    if (parentRole || par("autoRouterRoles").boolValue())
        socket.joinMulticastGroup(Ipv6Address::ALL_ROUTERS_2, radioInterface->getInterfaceId());
    if (!parentRole) {
        socket.setMulticastOutputInterface(radioInterface->getInterfaceId());
        attempts = 0;
        if (!par("waitForProvisioning").boolValue())
            scheduleAfter(par("startDelay"), timer);
    }
}

bool ThreadDiscovery::installProvisioned(uint32_t newContext, uint64_t timestamp, const Bytes& name)
{
    Enter_Method("installProvisioned");
    if (parentRole || !attach || !par("waitForProvisioning").boolValue() || phase != DETACHED ||
            timer->isScheduled() || !newContext || !timestamp || (timestamp & 0xffff) ||
            name.empty() || name.size() > 16 || (!formPartitions && timestamp != 0x10000) ||
            !std::all_of(name.begin(), name.end(), [](uint8_t c) { return c >= 32 && c <= 126; }))
        return false;
    context = newContext;
    activeTimestamp = timestamp;
    networkName = name;
    attempts = 0;
    scheduleAfter(par("startDelay"), timer);
    EV_INFO << "Installed commissioning context=" << context << " activeSeconds=" << (timestamp >> 16) << endl;
    return true;
}

void ThreadDiscovery::handleStopOperation(LifecycleOperation *)
{
    cancelEvent(timer);
    cancelEvent(pendingActivation);
    if (roleChange) cancelEvent(roleChange);
    if (poll) cancelEvent(poll);
    if (routing)
        stopRouting();
    socket.destroy();
    if (attach)
        stopAttachment();
    if (!attach && parentRole && !peer.isUnspecified())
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
    message.activeTimestamp = activeTimestamp;
    message.partition = partition;
    message.weight = weight;
    message.leader = leader;
    if (!parentRole && par("sleepy").boolValue())
        message.mode = 0x04;
    const auto& local = radioInterface->getProtocolData<Ipv6InterfaceData>()->getLinkLocalAddress();
    if (local.isUnspecified())
        throw cRuntimeError("MLE discovery requires a link-local address");
    static const char *names[] = {"ParentRequest", "ParentResponse", "ChildIdRequest",
            "ChildIdResponse", "ChildUpdateRequest", "ChildUpdateResponse"};
    const char *name = message.command == DiscoveryMessage::LINK_REQUEST ? "LinkRequest" :
                       message.command == DiscoveryMessage::LINK_ACCEPT ? "LinkAccept" :
                       message.command == DiscoveryMessage::ADVERTISEMENT ? "Advertisement" :
                       names[message.command - DiscoveryMessage::PARENT_REQUEST];
    auto packet = new Packet(name);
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
    if (parentRole) {
        DiscoveryMessage reply{DiscoveryMessage::PARENT_RESPONSE, 0, newChallenge(), *challenge,
                uint16_t(attach ? locator : 0x0400), checked_int_cast<uint8_t>(par("linkMargin").intValue())};
        if (corruptChallenge())
            reply.response ^= 1;
        if (attach) {
            offers[peer] = {reply.challenge, simTime() + 2 * par("responseWindow").doubleValue()};
            expireChildren();
        }
        transmit(peer, reply);
        ++responsesSent;
        challenge.reset();
        return;
    }
    if (phase == SET_ADDRESS || phase == CLEAR_ADDRESS || phase == PROMOTING || phase == DEMOTING) {
        submitAddress();
        return;
    }
    if (phase == SEARCHING && candidate) {
        selectParent();
        return;
    }
    if (phase == WAIT_ID) {
        EV_INFO << "Child ID response timeout on attempt " << attempts << endl;
        domain->removeDynamicNeighbor(radioInterface->getId(), peer, this);
        candidate.reset();
        phase = DETACHED;
    }
    if (challenge) {
        ++expired;
        challenge.reset();
        EV_INFO << "Parent search window expired for attempt " << attempts << endl;
    }
    if (attempts < par("maxRequests").intValue()) {
        ++attempts;
        ++requestsSent;
        phase = SEARCHING;
        challenge = newChallenge();
        transmit(Ipv6Address::ALL_ROUTERS_2, {DiscoveryMessage::PARENT_REQUEST, 0, *challenge});
        deadline = simTime() + par("responseWindow");
        scheduleAt(deadline, timer);
    }
}

void ThreadDiscovery::handleMessageWhenUp(cMessage *msg)
{
    if (msg == roleChange) {
        if (par("autoRouterRoles").boolValue()) evaluateRole();
        else changeRole();
    }
    else if (msg == pendingActivation) {
        if (pendingActiveTimestamp > activeTimestamp) {
            activeTimestamp = pendingActiveTimestamp;
            networkName = pendingNetworkName;
            ++datasetUpdates;
            EV_INFO << "Activated pending dataset network=" << std::string(networkName.begin(), networkName.end())
                    << " seconds=" << (activeTimestamp >> 16) << endl;
        }
        pendingTimestamp = pendingActiveTimestamp = 0;
        pendingNetworkName.clear();
        pendingDeadline = -1;
    }
    else if (msg == poll)
        sendPoll();
    else if (msg == requestLinks || msg == advertise || msg == acceptLink)
        routingTimer(msg);
    else if (msg == timer)
        onTimer();
    else if (msg == expiry)
        expireChildren();
    else if (msg == update)
        sendUpdate();
    else
        socket.processMessage(msg);
}

void ThreadDiscovery::socketDataArrived(UdpSocket *incoming, Packet *packet)
{
    std::unique_ptr<Packet> owner(packet);
    emit(packetReceivedSignal, packet);
    const auto& addresses = packet->getTag<L3AddressInd>();
    const auto& source = addresses->getSrcAddress();
    const auto& target = addresses->getDestAddress();
    auto local = radioInterface->getProtocolData<Ipv6InterfaceData>()->getLinkLocalAddress();
    if (packet->getTag<InterfaceInd>()->getInterfaceId() != radioInterface->getInterfaceId() ||
        packet->getTag<L4PortInd>()->getSrcPort() != MLE_PORT || packet->getTag<HopLimitInd>()->getHopLimit() != 255 ||
        source.getType() != L3Address::IPv6 || !source.toIpv6().isLinkLocal() || source == local) {
        ++rejected;
        EV_WARN << "Rejected MLE transport envelope from " << source << " to " << target << endl;
        return;
    }
    if (packet->getDataLength() < B(16)) {
        ++rejected;
        return;
    }
    auto message = DiscoveryMessage::decode(packet->peekDataAsBytes()->getBytes(), context, formPartitions);
    bool routerCommand = message && message->command < DiscoveryMessage::PARENT_REQUEST;
    bool request = message && (message->command == DiscoveryMessage::PARENT_REQUEST ||
        message->command == DiscoveryMessage::LINK_REQUEST || message->command == DiscoveryMessage::ADVERTISEMENT);
    bool childAdvertisement = message && message->command == DiscoveryMessage::ADVERTISEMENT && !parentRole &&
            par("autoRouterRoles").boolValue();
    if (message && routerCommand && !parentRole && par("autoRouterRoles").boolValue() && !childAdvertisement)
        return;
    if (!message || target != (request ? Ipv6Address::ALL_ROUTERS_2 : local) ||
        (routerCommand ? (!routing || (!parentRole && !childAdvertisement)) : parentRole != (message->command % 2 == 1)) || (!attach && message->command > DiscoveryMessage::PARENT_RESPONSE)) {
        ++rejected;
        EV_WARN << "Rejected MLE message or context from " << source << endl;
        return;
    }
    const auto& address = source.toIpv6();
    auto prev = lastCounter.find(address);
    if (prev != lastCounter.end() && message->counter <= prev->second) {
        ++rejected;
        return;
    }
    if (childAdvertisement) {
        if (message->locator >= 1024 && message->locator <= 3072 && !(message->locator & 0x3ff) &&
                par("inboundQuality").stdstringValue().at(message->locator / 1024 - 1) != '0') {
            heardRouters[message->locator] = simTime() + SimTime(par("routerObservationWindow").doubleValue());
            lastCounter[address] = message->counter;
        }
    }
    else if (routerCommand) {
        if (handleRouterMessage(address, *message)) {
            lastCounter[address] = message->counter;
            if (par("autoRouterRoles").boolValue() && message->command == DiscoveryMessage::ADVERTISEMENT)
                heardRouters[message->locator] = simTime() + SimTime(par("routerObservationWindow").doubleValue());
        }
        else
            ++rejected;
    }
    else if (message->command <= DiscoveryMessage::PARENT_RESPONSE)
        handleDiscovery(address, *message);
    else if (handleAttachment(address, *message))
        lastCounter[address] = message->counter;
    else
        ++rejected;
}

void ThreadDiscovery::handleDiscovery(const Ipv6Address& source, const DiscoveryMessage& message)
{
    if (!attach && !peer.isUnspecified() && peer != source) {
        ++rejected;
        return;
    }
    if (parentRole) {
        if (challenge) {
            ++rejected;
            EV_INFO << "Parent Response already pending for " << peer << endl;
            return;
        }
        auto replyAt = simTime() + par("responseDelay");
        if (!bindPeer(source, replyAt + (attach ? 2 : 1) * par("responseWindow").doubleValue())) {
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
        if (attach) {
            if (message.margin < par("minLinkMargin").intValue() || !bindPeer(source, deadline + par("responseWindow"))) {
                ++rejected;
                EV_INFO << "Ineligible parent " << source << " margin=" << int(message.margin) << endl;
                return;
            }
            ++eligible;
            // Keep just the best response. Lower router ID breaks a tie.
            if (candidate && (message.margin < candidate->margin ||
                    (message.margin == candidate->margin && message.locator >= candidate->locator))) {
                lastCounter[source] = message.counter;
                EV_INFO << "Lower ranked candidate " << source << endl;
                return;
            }
        }
        else {
            cancelEvent(timer);
            challenge.reset();
        }
        candidate = message;
        EV_INFO << "Parent candidate " << source << " locator=" << message.locator << " attempt=" << attempts << endl;
    }
    peer = source;
    lastCounter[source] = message.counter;
}

bool ThreadDiscovery::bindPeer(const Ipv6Address& address, simtime_t until)
{
    // Link-local identifiers on this PAN are modified EUI-64 addresses.
    uint64_t iid = (uint64_t(address.words()[2]) << 32) | address.words()[3];
    LowpanAddress radio(LowpanAddress::EXTENDED, iid ^ UINT64_C(0x0200000000000000));
    return domain->contains(radio) && domain->installDynamicNeighbor(radioInterface->getId(), address, radio, until, this);
}

void ThreadDiscovery::finish()
{
    if (attach)
        recordAttachment();
    if (routing)
        recordRouting();
    if (roleChange) recordScalar("roleChanges", roleChanges);
    if (formPartitions) {
        recordScalar("activeSeconds", activeTimestamp >> 16);
        recordScalar("datasetUpdates", datasetUpdates);
    }
    recordScalar("sleepyPolls", pollCount);
    recordScalar("sleepyEmptyPolls", emptyPollCount);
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


// The example owns the data port and all traffic timers. ThreadMle can run
// alongside an ordinary INET application without binding its UDP port.
class ThreadProbe : public ThreadDiscovery, public cListener
{
    static constexpr int PROBE_PORT = 30001;
    UdpSocket probeSocket;
    cMessage *probe = nullptr, *downlink = nullptr;
    Ipv6Address probeTarget, downlinkTarget;
    bool downlinkScheduled = false;
    int lost = 0, probes = 0, echoes = 0, blocked = 0;

    static Ipv6Address mesh(uint64_t iid) { return Ipv6Address(0xfd123456789a0001ULL, iid); }
    static Ipv6Address rloc(uint16_t address) { return mesh(0x000000fffe000000ULL | address); }
    void sendProbe(const Ipv6Address& destination, uint8_t sequence = 1);
    void receiveProbe(Packet *packet);
    void receiveSignal(cComponent *, simsignal_t, long, cObject *) override;
    bool corruptChallenge() const override { return par("staleResponse").boolValue(); }
    bool discardIdResponse() override
    {
        if (lost || !par("loseFirstChildId").boolValue()) return false;
        ++lost;
        EV_INFO << "Discarded complete Child ID response before address installation" << endl;
        return true;
    }
    void initialize(int stage) override
    {
        ThreadDiscovery::initialize(stage);
        if (stage != INITSTAGE_LOCAL) return;
        if (attach) probe = new cMessage("probe");
        if (par("sleepyProbe").boolValue() || par("directProbeDelay").doubleValue() >= 0) {
            if (!parentRole || !attach || par("sleepyProbeFrames").intValue() < 1 || par("sleepyProbeFrames").intValue() > 255) throw cRuntimeError("Sleepy probe requires an attached parent");
            downlink = new cMessage("sleepyDownlink");
        }
    }
    void handleStartOperation(LifecycleOperation *operation) override
    {
        ThreadDiscovery::handleStartOperation(operation);
        if (!attach) return;
        if (par("probeTargetId").intValue() <= 0) throw cRuntimeError("Invalid probe target");
        probeTarget = mesh(par("probeTargetId").intValue());
        probeSocket.setOutputGate(gate("socketOut"));
        probeSocket.setCallback(this);
        probeSocket.bind(endpoint, PROBE_PORT);
        if (!parentRole && par("probeTime").doubleValue() >= 0)
            scheduleAfter(par("probeTime"), probe);
        if (downlink) {
            if (par("sleepyProbe").boolValue()) radioInterface->getSubmodule("mac")->subscribe("threadChildPoll", this);
            if (par("directProbeDelay").doubleValue() >= 0) getParentModule()->getParentModule()->subscribe("threadAttached", this);
        }
    }
    void handleStopOperation(LifecycleOperation *operation) override
    {
        if (probe) {
            cancelEvent(probe);
            probeSocket.destroy();
        }
        if (downlink) {
            cancelEvent(downlink);
            if (par("sleepyProbe").boolValue()) radioInterface->getSubmodule("mac")->unsubscribe("threadChildPoll", this);
            if (par("directProbeDelay").doubleValue() >= 0) getParentModule()->getParentModule()->unsubscribe("threadAttached", this);
        }
        ThreadDiscovery::handleStopOperation(operation);
    }
    void onAttached() override
    {
        if (par("probeTime").doubleValue() < 0)
            scheduleAfter(1, probe);
    }
    void handleMessageWhenUp(cMessage *msg) override
    {
        if (msg == downlink) {
            for (int i = 0; i < par("sleepyProbeFrames").intValue(); ++i) sendProbe(downlinkTarget, i + 1);
            if (par("directProbeEndpointId").intValue()) sendProbe(Ipv6Address(0xfd123456789a0001ULL, par("directProbeEndpointId").intValue()));
        }
        else if (msg == probe) {
            if (phase == ATTACHED)
                sendProbe(probeTarget);
            else {
                ++blocked;
                EV_INFO << "Probe blocked while detached" << endl;
            }
        }
        else if (attach && !msg->isSelfMessage() && probeSocket.belongsToSocket(msg))
            probeSocket.processMessage(msg);
        else
            ThreadDiscovery::handleMessageWhenUp(msg);
    }
    void socketDataArrived(UdpSocket *incoming, Packet *packet) override
    {
        if (incoming != &probeSocket) {
            ThreadDiscovery::socketDataArrived(incoming, packet);
            return;
        }
        std::unique_ptr<Packet> owner(packet);
        emit(packetReceivedSignal, packet);
        receiveProbe(packet);
    }
    using cListener::finish;
    void finish() override
    {
        if (attach) {
            recordScalar("discardedResponses", lost);
            recordScalar("probeBlocked", blocked);
            recordScalar("probesReceived", probes);
            recordScalar("echoesReceived", echoes);
        }
        ThreadDiscovery::finish();
    }
  public:
    ~ThreadProbe() override
    {
        cancelAndDelete(probe);
        cancelAndDelete(downlink);
    }
};

Define_Module(ThreadProbe);

void ThreadProbe::sendProbe(const Ipv6Address& destination, uint8_t sequence)
{
    auto packet = new Packet(parentRole ? "ThreadEcho" : "ThreadProbe");
    Bytes payload{0, 0, 0, 1};
    payload.back() = sequence;
    packet->insertAtBack(makeShared<BytesChunk>(payload));
    packet->addTag<L3AddressReq>()->setSrcAddress(endpoint);
    packet->addTag<InterfaceReq>()->setInterfaceId(radioInterface->getInterfaceId());
    packet->addTag<NextHopAddressReq>()->setNextHopAddress(parentRole ? destination : rloc(candidate->locator));
    emit(packetSentSignal, packet);
    probeSocket.sendTo(packet, destination, PROBE_PORT);
}

void ThreadProbe::receiveProbe(Packet *packet)
{
    auto addresses = packet->getTag<L3AddressInd>();
    auto source = addresses->getSrcAddress().toIpv6();
    if (routing && !parentRole && phase == ATTACHED && addresses->getDestAddress() == endpoint &&
        source == mesh(par("routedSourceId").intValue()) && packet->getTag<L4PortInd>()->getSrcPort() == PROBE_PORT &&
        packet->getTag<InterfaceInd>()->getInterfaceId() == radioInterface->getInterfaceId() && packet->getDataLength() >= B(2)) {
        auto body = packet->peekDataAsBytes()->getBytes();
        for (size_t i = 1; i < body.size(); ++i)
            if (body[i] != uint8_t(body[0] + i))
                throw cRuntimeError("Thread datagram payload mismatch");
        ++delivered;
        EV_INFO << "Routed delivery sequence=" << int(body[0]) << " bytes=" << body.size() << " from " << source
                << " to " << endpoint << " via=" << candidate->locator
                << " hopLimit=" << packet->getTag<HopLimitInd>()->getHopLimit() << endl;
        return;
    }
    if (addresses->getDestAddress() != endpoint || packet->getTag<L4PortInd>()->getSrcPort() != PROBE_PORT ||
        packet->getTag<InterfaceInd>()->getInterfaceId() != radioInterface->getInterfaceId() ||
        packet->getDataLength() != B(4))
        return;
    auto body = packet->peekDataAsBytes()->getBytes();
    if (body[0] || body[1] || body[2] || !body[3] ||
            (body[3] != 1 && (parentRole || !par("sleepy").boolValue()))) return;
    if (parentRole) {
        expireChildren();
        bool registered = false;
        for (const auto& child : children)
            registered |= source == mesh(child.second.endpoint);
        if (!registered)
            return;
        ++probes;
        sendProbe(source, body[3]);
    }
    else if (phase == ATTACHED && source == probeTarget)
        ++echoes;
    else
        return;
    EV_INFO << (parentRole ? "Probe" : "Echo") << " sequence=" << int(body[3]) << " from " << source << " to " << endpoint << endl;
}

void ThreadProbe::receiveSignal(cComponent *, simsignal_t signal, long value, cObject *)
{
    if (!downlink || downlinkScheduled) return;
    bool attachment = signal == registerSignal("threadAttached");
    if (!attachment && (value & 0x10000)) return;
    auto directEndpoint = par("directProbeEndpointId").intValue();
    if (directEndpoint) {
        bool found = false;
        for (const auto& [source, child] : children) found |= child.reachable && child.endpoint == uint64_t(directEndpoint);
        if (!found) return;
    }
    for (const auto& [source, child] : children) {
        if ((attachment || child.reachable) && child.address == (value & 0xffff)) {
            downlinkTarget = mesh(child.endpoint);
            downlinkScheduled = true;
            auto delay = attachment ? SimTime(par("directProbeDelay")) : SimTime(100, SIMTIME_MS);
            EV_INFO << (attachment ? "Child attachment" : "Empty child poll") << " locator=" << child.address << "; scheduling downlink in " << delay << endl;
            scheduleAfter(delay, downlink);
            break;
        }
    }
}
} // namespace inet::thread
