// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/routing/thread/ThreadDiscovery.h"

#include "inet/common/packet/chunk/BytesChunk.h"
#include "inet/linklayer/common/InterfaceTag_m.h"
#include "inet/networklayer/common/L3AddressTag_m.h"
#include "inet/networklayer/common/HopLimitTag_m.h"
#include "inet/networklayer/common/NextHopAddressTag_m.h"
#include "inet/networklayer/ipv6/Ipv6InterfaceData.h"
#include "inet/transportlayer/common/L4PortTag_m.h"
#include "miot/linklayer/ieee802154/Ieee802154InterfaceData.h"
#include "miot/linklayer/ieee802154/Ieee802154StandardMac.h"

namespace inet::thread {

namespace {

constexpr uint64_t PREFIX = 0xfd123456789a0001ULL;
Ipv6Address mesh(uint64_t iid) { return Ipv6Address(PREFIX, iid); }
Ipv6Address rloc(uint16_t address) { return mesh(0x000000fffe000000ULL | address); }
const Bytes sequenceOne{0, 0, 0, 1};

} // namespace

void ThreadDiscovery::startAttachment()
{
    lifetime = checked_int_cast<uint32_t>(par("childTimeout").intValue());
    capacity = checked_int_cast<int>(par("childCapacity").intValue());
    locator = parentRole ? checked_int_cast<uint16_t>(par("routerLocator").intValue()) : 0;
    auto identity = radioInterface->getProtocolData<Ieee802154InterfaceData>();
    if (lifetime < 3 || capacity < 0 || capacity > 511 || par("endpointId").intValue() <= 0 ||
        par("probeTargetId").intValue() <= 0 || par("minLinkMargin").intValue() < 0 ||
        par("minLinkMargin").intValue() > 255 || par("updateRetries").intValue() < 1 ||
        par("updateRetryInterval").doubleValue() <= 0 || identity->getPanId() != domain->getPanId() ||
        (parentRole && (!locator || locator >= 0xfc00 || (locator & 0x3ff) ||
                identity->getShortAddress().getShort() != locator)))
        throw cRuntimeError("Invalid Thread parent, endpoint, timeout or PAN configuration");
    endpoint = mesh(par("endpointId").intValue());
    probeTarget = mesh(par("probeTargetId").intValue());
    auto data = radioInterface->getProtocolDataForUpdate<Ipv6InterfaceData>();
    data->assignAddress(endpoint, false, 0, 0);
    if (parentRole)
        data->assignAddress(rloc(locator), false, 0, 0);
    probeSocket.setOutputGate(gate("socketOut"));
    probeSocket.setCallback(this);
    probeSocket.bind(endpoint, PROBE_PORT);
    if (!parentRole && par("probeTime").doubleValue() >= 0)
        scheduleAfter(par("probeTime"), probe);
}

void ThreadDiscovery::stopAttachment()
{
    for (auto event : {probe, update, expiry})
        cancelEvent(event);
    probeSocket.destroy();
    auto data = radioInterface->getProtocolDataForUpdate<Ipv6InterfaceData>();
    data->removeAddress(endpoint);
    if (parentRole || phase == ATTACHED)
        data->removeAddress(rloc(locator));
    for (const auto& entry : children) {
        check_and_cast<Ieee802154StandardMac *>(radioInterface->getSubmodule("mac"))->retireThreadPeer(entry.second.address);
        domain->removeDynamicNeighbor(radioInterface->getId(), mesh(entry.second.endpoint), this);
    }
    for (const auto& entry : lastCounter)
        domain->removeDynamicNeighbor(radioInterface->getId(), entry.first, this);
    domain->removeDynamicNeighbor(radioInterface->getId(), probeTarget, this);
    if (candidate)
        domain->removeDynamicNeighbor(radioInterface->getId(), rloc(candidate->locator), this);
    children.clear();
    offers.clear();
    updatePending = false;
    phase = DETACHED;
}

void ThreadDiscovery::selectParent()
{
    ++selections;
    challenge.reset();
    EV_INFO << "Selected parent " << peer << " locator=" << candidate->locator
            << " margin=" << int(candidate->margin) << endl;
    DiscoveryMessage request{DiscoveryMessage::CHILD_ID_REQUEST, 0, 0, candidate->challenge};
    request.endpoint = par("endpointId").intValue();
    request.timeout = lifetime;
    ++idRequests;
    phase = WAIT_ID;
    transmit(peer, request);
    deadline = simTime() + par("responseWindow");
    scheduleAt(deadline, timer);
}

void ThreadDiscovery::expireChildren()
{
    // One deadline for the current table. Replacing a registration cannot
    // leave an old timer pointing at a newly allocated child ID.
    cancelEvent(expiry);
    simtime_t next = SIMTIME_MAX;
    for (auto it = children.begin(); it != children.end(); ) {
        if (it->second.until <= simTime()) {
            EV_INFO << "Expired child " << it->first << " locator=" << it->second.address << endl;
            check_and_cast<Ieee802154StandardMac *>(radioInterface->getSubmodule("mac"))->retireThreadPeer(it->second.address);
            domain->removeDynamicNeighbor(radioInterface->getId(), mesh(it->second.endpoint), this);
            if (routing && it->second.reachable)
                childRoute(it->second.endpoint, false);
            it = children.erase(it);
            ++expirations;
        }
        else {
            next = std::min(next, it->second.until);
            ++it;
        }
    }
    for (auto it = offers.begin(); it != offers.end(); ) {
        if (it->second.until <= simTime())
            it = offers.erase(it);
        else {
            next = std::min(next, it->second.until);
            ++it;
        }
    }
    if (next != SIMTIME_MAX)
        scheduleAt(next, expiry);
}

bool ThreadDiscovery::registerChild(const Ipv6Address& source, const DiscoveryMessage& message)
{
    auto offer = offers.find(source);
    if (offer == offers.end() || offer->second.until <= simTime() || offer->second.challenge != message.response ||
        mesh(message.endpoint) == endpoint || message.timeout < 3)
        return false;
    offers.erase(offer);
    expireChildren();
    auto found = children.find(source);
    if (found != children.end() && found->second.endpoint != message.endpoint)
        return false;
    uint16_t address = 0;
    if (found != children.end())
        address = found->second.address;
    else {
        if (int(children.size()) >= capacity) {
            EV_INFO << "Child table full for " << source << endl;
            ++full;
            return false;
        }
        std::set<uint16_t> used;
        for (const auto& entry : children) {
            if (entry.second.endpoint == message.endpoint)
                return false;
            used.insert(entry.second.address);
        }
        address = locator + 1;
        while (used.count(address))
            ++address;
    }
    auto until = simTime() + SimTime(message.timeout);
    if (!bindPeer(source, until))
        return false;
    children[source] = {address, message.endpoint, until, simTime(), found != children.end() && found->second.reachable};
    check_and_cast<Ieee802154StandardMac *>(radioInterface->getSubmodule("mac"))->setThreadSleepyChild(address, !(message.mode & 0x08));
    expireChildren();
    DiscoveryMessage reply{DiscoveryMessage::CHILD_ID_RESPONSE, 0, 0, 0, locator};
    reply.assigned = address;
    reply.endpoint = message.endpoint;
    if (routing)
        populateData(reply, true);
    ++idResponses;
    transmit(source, reply);
    EV_INFO << "Registered child " << source << " locator=" << address << " endpoint=" << mesh(message.endpoint) << endl;
    return true;
}

bool ThreadDiscovery::handleAttachment(const Ipv6Address& source, const DiscoveryMessage& message)
{
    if (parentRole) {
        if (message.command == DiscoveryMessage::CHILD_ID_REQUEST)
            return registerChild(source, message);
        expireChildren();
        auto found = children.find(source);
        if (found == children.end() || found->second.address != message.locator ||
            found->second.endpoint != message.endpoint || message.timeout < 3)
            return false;
        auto until = simTime() + SimTime(message.timeout);
        LowpanAddress child(LowpanAddress::SHORT, message.locator);
        // The child's first update follows its successful MAC SET. Only then
        // is the new short address usable for return traffic.
        if (!domain->contains(child) || !bindPeer(source, until) ||
            !domain->installDynamicNeighbor(radioInterface->getId(), mesh(message.endpoint), child, until, this))
            return false;
        // The first update completes while the newly attached child is still
        // listening. Later responses use the child's installed short address.
        if (found->second.reachable && !(message.mode & 0x08) &&
            !domain->installDynamicNeighbor(radioInterface->getId(), source, child, until, this))
            return false;
        if (routing && !found->second.reachable)
            childRoute(message.endpoint, true);
        found->second.reachable = true;
        found->second.until = until;
        found->second.contact = simTime();
        check_and_cast<Ieee802154StandardMac *>(radioInterface->getSubmodule("mac"))->setThreadSleepyChild(message.locator, !(message.mode & 0x08));
        expireChildren();
        auto reply = message;
        reply.command = DiscoveryMessage::CHILD_UPDATE_RESPONSE;
        reply.locator = locator;
        if (routing)
            populateData(reply, true);
        transmit(source, reply);
        ++updates;
        return true;
    }
    if (!candidate || peer != source || message.locator != candidate->locator ||
        mesh(message.endpoint) != endpoint)
        return false;
    if (message.command == DiscoveryMessage::CHILD_ID_RESPONSE) {
        if (phase != WAIT_ID || simTime() >= deadline)
            return false;
        if (!lost && par("loseFirstChildId").boolValue()) {
            ++lost;
            EV_INFO << "Discarded complete Child ID response before address installation" << endl;
            return true;
        }
        if (routing && !learnData(message, true))
            return false;
        cancelEvent(timer);
        locator = message.assigned;
        phase = SET_ADDRESS;
        setAttempts = 0;
        submitAddress();
        return true;
    }
    if (phase != ATTACHED || !updatePending || message.timeout != lifetime)
        return false;
    if (routing && !learnData(message, true))
        return false;
    updatePending = false;
    if (poll && !receiverSleeping) {
        auto adapter = check_and_cast<Ieee802154MacServiceAdapter *>(radioInterface->getSubmodule("adapter"));
        auto admission = adapter->submitSet(this, {"macRxOnWhenIdle", false});
        if (admission != Ieee802154MacServiceAdmission::ACCEPTED)
            throw cRuntimeError("Thread receiver-off SET refused");
    }
    if (par("reattach").boolValue()) {
        cancelEvent(update);
        scheduleAfter(SimTime(lifetime) / 2, update);
    }
    ++updates;
    return true;
}

void ThreadDiscovery::submitAddress()
{
    auto adapter = check_and_cast<Ieee802154MacServiceAdapter *>(radioInterface->getSubmodule("adapter"));
    // The confirmation may arrive before submitSet returns.
    ++setAttempts;
    auto result = restoreRxPending ? adapter->submitSet(this, {"macRxOnWhenIdle", true}) :
            adapter->submitSet(this, {"macShortAddress", uint64_t(phase == SET_ADDRESS ? locator : 0xffff)});
    if (result == Ieee802154MacServiceAdmission::BUSY && setAttempts < 20)
        scheduleAfter(SimTime(5, SIMTIME_MS), timer);
    else if (result != Ieee802154MacServiceAdmission::ACCEPTED)
        throw cRuntimeError("Thread address SET refused (%d)", int(result));
}

void ThreadDiscovery::handleAdapterSetConfirm(Ieee802154MacServiceRequestId id, const Ieee802154MacSetConfirm& confirm)
{
    Enter_Method("handleAdapterSetConfirm");
    if (confirm.attribute == "macRxOnWhenIdle") {
        if (confirm.result != Ieee802154MacServiceResult(Ieee802154MacStatus::SUCCESS))
            throw cRuntimeError("Thread receiver-off SET failed");
        if (!restoreRxPending) {
            receiverSleeping = true;
            return;
        }
        receiverSleeping = false;
        restoreRxPending = false;
        phase = DETACHED;
        candidate.reset();
        locator = 0;
        if (par("reattach").boolValue() && par("maintain").boolValue()) {
            attempts = 0;
            updatePending = false;
            EV_INFO << "Restarting parent discovery after Child Update failure" << endl;
            scheduleAfter(SIMTIME_ZERO, timer);
        }
        return;
    }
    if (phase != SET_ADDRESS && phase != CLEAR_ADDRESS)
        return;
    auto status = std::get_if<Ieee802154MacStatus>(&confirm.result);
    if (confirm.attribute != "macShortAddress" || !status || *status != Ieee802154MacStatus::SUCCESS)
        throw cRuntimeError("Thread address SET failed");
    if (phase == CLEAR_ADDRESS) {
        if (receiverSleeping) {
            restoreRxPending = true;
            setAttempts = 0;
            submitAddress();
            return;
        }
        phase = DETACHED;
        candidate.reset();
        locator = 0;
        if (par("reattach").boolValue() && par("maintain").boolValue()) {
            attempts = 0;
            updatePending = false;
            EV_INFO << "Restarting parent discovery after Child Update failure" << endl;
            scheduleAfter(SIMTIME_ZERO, timer);
        }
        return;
    }
    radioInterface->getProtocolDataForUpdate<Ipv6InterfaceData>()->assignAddress(rloc(locator), false, 0, 0);
    phase = ATTACHED;
    attachedAt = simTime();
    emit(registerSignal("threadAttached"), long(locator));
    EV_INFO << "Child attached locator=" << locator << " endpoint=" << endpoint << " address=" << rloc(locator)
            << " SET=" << id << " at=" << attachedAt << endl;
    scheduleAfter(SimTime(10, SIMTIME_MS), update);
    if (poll) scheduleAfter(SimTime(100, SIMTIME_MS), poll);
    if (par("probeTime").doubleValue() < 0)
        scheduleAfter(1, probe);
}

void ThreadDiscovery::sendUpdate()
{
    bool retry = par("reattach").boolValue() && updatePending &&
                 updateAttempts < par("updateRetries").intValue();
    if ((updatePending && !retry) || (!par("maintain").boolValue() && updates)) {
        EV_INFO << "Retiring child locator=" << locator << " pending=" << updatePending << endl;
        radioInterface->getProtocolDataForUpdate<Ipv6InterfaceData>()->removeAddress(rloc(locator));
        domain->removeDynamicNeighbor(radioInterface->getId(), probeTarget, this);
        domain->removeDynamicNeighbor(radioInterface->getId(), rloc(candidate->locator), this);
        domain->removeDynamicNeighbor(radioInterface->getId(), peer, this);
        phase = CLEAR_ADDRESS;
        if (poll) cancelEvent(poll);
        setAttempts = 0;
        submitAddress();
        return;
    }
    if (!updatePending)
        updateAttempts = 0;
    ++updateAttempts;
    auto until = simTime() + SimTime(lifetime);
    LowpanAddress router(LowpanAddress::SHORT, candidate->locator);
    if (!domain->contains(router) || !bindPeer(peer, until) ||
        !domain->installDynamicNeighbor(radioInterface->getId(), rloc(candidate->locator), router, until, this) ||
        !domain->installDynamicNeighbor(radioInterface->getId(), probeTarget, router, until, this))
        throw cRuntimeError("Thread parent binding unavailable");
    DiscoveryMessage request{DiscoveryMessage::CHILD_UPDATE_REQUEST, 0, 0, 0, locator};
    request.timeout = lifetime;
    request.endpoint = par("endpointId").intValue();
    transmit(peer, request);
    updatePending = true;
    scheduleAfter(par("reattach").boolValue() ? SimTime(par("updateRetryInterval").doubleValue()) :
            (par("maintain").boolValue() ? SimTime(lifetime) / 2 : SimTime(lifetime)), update);
}

void ThreadDiscovery::sendProbe(const Ipv6Address& destination, uint8_t sequence)
{
    auto packet = new Packet(parentRole ? "ThreadEcho" : "ThreadProbe");
    auto payload = sequenceOne;
    payload.back() = sequence;
    packet->insertAtBack(makeShared<BytesChunk>(payload));
    packet->addTag<L3AddressReq>()->setSrcAddress(endpoint);
    packet->addTag<InterfaceReq>()->setInterfaceId(radioInterface->getInterfaceId());
    packet->addTag<NextHopAddressReq>()->setNextHopAddress(destination);
    emit(packetSentSignal, packet);
    probeSocket.sendTo(packet, destination, PROBE_PORT);
}

void ThreadDiscovery::receiveProbe(Packet *packet)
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

void ThreadDiscovery::recordAttachment()
{
    recordScalar("eligibleResponses", eligible);
    recordScalar("parentSelections", selections);
    recordScalar("childIdRequests", idRequests);
    recordScalar("childIdResponses", idResponses);
    recordScalar("discardedResponses", lost);
    recordScalar("childUpdates", updates);
    recordScalar("expiredChildren", expirations);
    recordScalar("tableFull", full);
    recordScalar("liveChildren", children.size());
    recordScalar("probeBlocked", blocked);
    recordScalar("probesReceived", probes);
    recordScalar("echoesReceived", echoes);
    recordScalar("attached", phase == ATTACHED);
    if (phase == ATTACHED) {
        recordScalar("attachedAt", attachedAt);
        recordScalar("childRloc16", locator);
    }
}

void ThreadDiscovery::sendPoll()
{
    if (phase != ATTACHED || !candidate) return;
    auto mac = check_and_cast<Ieee802154StandardMac *>(radioInterface->getSubmodule("mac"));
    auto adapter = check_and_cast<Ieee802154MacServiceAdapter *>(radioInterface->getSubmodule("adapter"));
    auto id = adapter->allocateRequestId();
    auto admission = mac->submitPoll(id, {domain->getPanId(), Ieee802154Address::fromShort(candidate->locator)});
    if (admission == Ieee802154MacServiceAdmission::BUSY) {
        scheduleAfter(SimTime(5, SIMTIME_MS), poll);
        return;
    }
    if (admission != Ieee802154MacServiceAdmission::ACCEPTED)
        throw cRuntimeError("Thread poll refused (%d)", int(admission));
    ++pollCount;
    emit(registerSignal("threadPoll"), long(id));
    scheduleAfter(par("pollPeriod"), poll);
}

void ThreadDiscovery::handlePollConfirm(uint64_t id, const Ieee802154MacPollConfirm& confirm)
{
    Enter_Method("handlePollConfirm");
    auto status = std::get_if<Ieee802154MacStatus>(&confirm.result);
    auto value = status ? long(*status) : -1;
    if (status && *status == Ieee802154MacStatus::NO_DATA) ++emptyPollCount;
    emit(registerSignal("threadPollResult"), value);
    EV_INFO << "Thread poll " << id << " result=" << value << endl;
}

void ThreadDiscovery::receiveSignal(cComponent *, simsignal_t signal, long value, cObject *)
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
