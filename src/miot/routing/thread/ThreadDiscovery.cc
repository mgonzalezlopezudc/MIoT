// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/routing/thread/ThreadDiscovery.h"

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
    routing = par("routing");
    if (routing && !attach)
        throw cRuntimeError("Thread routing requires attachment");
    if (routing && parentRole) {
        requestLinks = new cMessage("linkRequest");
        acceptLink = new cMessage("linkAccept");
        advertise = new cMessage("advertise");
    }
    if (attach) {
        expiry = new cMessage("expireChild");
        probe = new cMessage("probe");
        update = new cMessage("childUpdate");
    }
    if (par("sleepy").boolValue()) {
        if (parentRole || !attach || par("pollPeriod").doubleValue() <= 0) throw cRuntimeError("Sleepy polling requires an attached child and positive period");
        poll = new cMessage("threadPoll");
    }
    if (par("sleepyProbe").boolValue() || par("directProbeDelay").doubleValue() >= 0) {
        if (!parentRole || !attach || par("sleepyProbeFrames").intValue() < 1 || par("sleepyProbeFrames").intValue() > 255) throw cRuntimeError("Sleepy probe requires an attached parent");
        downlink = new cMessage("sleepyDownlink");
    }
    timer = new cMessage(parentRole ? "sendParentResponse" : "parentSearch");
}

void ThreadDiscovery::handleStartOperation(LifecycleOperation *)
{
    if (attach)
        startAttachment();
    if (downlink) {
        if (par("sleepyProbe").boolValue()) radioInterface->getSubmodule("mac")->subscribe("threadChildPoll", this);
        if (par("directProbeDelay").doubleValue() >= 0) getParentModule()->getParentModule()->subscribe("threadAttached", this);
    }
    if (routing)
        startRouting();
    socket.setOutputGate(gate("socketOut"));
    socket.setCallback(this);
    socket.bind(MLE_PORT);
    socket.setTimeToLive(255);
    socket.setMulticastLoop(false);
    if (parentRole)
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
    if (poll) cancelEvent(poll);
    if (downlink) {
        cancelEvent(downlink);
        if (par("sleepyProbe").boolValue()) radioInterface->getSubmodule("mac")->unsubscribe("threadChildPoll", this);
        if (par("directProbeDelay").doubleValue() >= 0) getParentModule()->getParentModule()->unsubscribe("threadAttached", this);
    }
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
        if (par("staleResponse").boolValue())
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
    if (phase == SET_ADDRESS || phase == CLEAR_ADDRESS) {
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
    if (msg == downlink) {
        for (int i = 0; i < par("sleepyProbeFrames").intValue(); ++i) sendProbe(downlinkTarget, i + 1);
        if (par("directProbeEndpointId").intValue()) sendProbe(Ipv6Address(0xfd123456789a0001ULL, par("directProbeEndpointId").intValue()));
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
    else if (msg == probe) {
        if (phase == ATTACHED)
            sendProbe(probeTarget);
        else {
            ++blocked;
            EV_INFO << "Probe blocked while detached" << endl;
        }
    }
    else if (attach && probeSocket.belongsToSocket(msg))
        probeSocket.processMessage(msg);
    else
        socket.processMessage(msg);
}

void ThreadDiscovery::socketDataArrived(UdpSocket *incoming, Packet *packet)
{
    std::unique_ptr<Packet> owner(packet);
    emit(packetReceivedSignal, packet);
    if (incoming == &probeSocket) {
        receiveProbe(packet);
        return;
    }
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
    auto message = DiscoveryMessage::decode(packet->peekDataAsBytes()->getBytes(), context);
    bool routerCommand = message && message->command < DiscoveryMessage::PARENT_REQUEST;
    bool request = message && (message->command == DiscoveryMessage::PARENT_REQUEST ||
        message->command == DiscoveryMessage::LINK_REQUEST || message->command == DiscoveryMessage::ADVERTISEMENT);
    if (!message || target != (request ? Ipv6Address::ALL_ROUTERS_2 : local) ||
        (routerCommand ? (!routing || !parentRole) : parentRole != (message->command % 2 == 1)) || (!attach && message->command > DiscoveryMessage::PARENT_RESPONSE)) {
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
    if (routerCommand) {
        if (handleRouterMessage(address, *message))
            lastCounter[address] = message->counter;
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

} // namespace inet::thread
