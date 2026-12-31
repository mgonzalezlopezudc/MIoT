// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/routing/rpl/Rpl.h"
#include <algorithm>
#include "miot/linklayer/lowpan/LowpanNativeBoundary.h"
#include "miot/linklayer/lowpan/LowpanIpv6NeighbourDiscovery.h"
#include "miot/linklayer/lowpan/LowpanTransmissionReq_m.h"
#include "inet/common/ModuleAccess.h"
#include "inet/linklayer/common/InterfaceTag_m.h"
#include "inet/networklayer/common/HopLimitTag_m.h"
#include "inet/networklayer/common/L3AddressTag_m.h"
#include "inet/networklayer/common/NextHopAddressTag_m.h"
#include "inet/networklayer/contract/IInterfaceTable.h"
#include "inet/networklayer/ipv6/Ipv6InterfaceData.h"

namespace inet::rpl {

Define_Module(Rpl);
static const Ipv6Address ALL_RPL_NODES("ff02::1a");
static const char *names[] = {"DIS", "DIO", "DAO", "DAO-ACK", nullptr, nullptr, nullptr, "DCO", "DCO-ACK"};

Rpl::~Rpl()
{
    for (auto timer : {start, transmit, end, maintenance, repair, recompute, retry, expiry})
        cancelAndDelete(timer);
}

void Rpl::initialize(int stage)
{
    OperationalBase::initialize(stage);
    if (stage != INITSTAGE_LOCAL)
        return;
    auto parameter = [&](const char *name, int min, int max) {
        auto n = par(name).intValue();
        if (n < min || n > max)
            throw cRuntimeError("RPL %s must be in [%d,%d]", name, min, max);
        return int(n);
    };
    root = par("root");
    const char *selectedDodag = par("dodagId");
    if (*selectedDodag) {
        configuredDodag = Ipv6Address(selectedDodag);
        if (!configuredDodag.isGlobal())
            throw cRuntimeError("RPL dodagId must be a global IPv6 address");
    }
    instance = parameter("instanceId", 0, 127);
    mode = parameter("mode", 0, 3);
    const char *group = par("multicastGroup");
    if (*group) {
        multicastGroup = Ipv6Address(group);
        if (mode != 3 || (multicastGroup.words()[0] >> 16) != 0xff03)
            throw cRuntimeError("RPL multicastGroup requires mode 3 and a realm-local multicast address");
    }
    auto network = getParentModule();
    int extra = network->hasPar("numExtraRpl") ? network->par("numExtraRpl").intValue() : 0;
    if (extra && !network->par("enableRpl").boolValue())
        throw cRuntimeError("Concurrent RPL instances require the primary instance");
    if (extra) {
        bool downward = network->getSubmodule("rpl")->par("mode").intValue() != 0;
        for (int i = 0; i < extra; ++i)
            downward |= network->getSubmodule("rplExtra", i)->par("mode").intValue() != 0;
        if (downward) {
            int owner = network->par("rplDownwardOwner").intValue();
            cModule *ownerModule = nullptr;
            auto inspectOwner = [&](cModule *peer) {
                if (peer->par("mode").intValue() == 3 || peer->par("proxyEdar").boolValue())
                    throw cRuntimeError("Concurrent downward RPL does not support multicast or proxy registration");
                if (peer->par("instanceId").intValue() == owner)
                    ownerModule = peer;
                if (peer->par("root").boolValue() && peer->par("instanceId").intValue() != owner)
                    throw cRuntimeError("A concurrent RPL root must own its node's address");
            };
            inspectOwner(network->getSubmodule("rpl"));
            for (int i = 0; i < extra; ++i)
                inspectOwner(network->getSubmodule("rplExtra", i));
            if (!ownerModule || !ownerModule->par("mode").intValue())
                throw cRuntimeError("rplDownwardOwner must select a downward-capable instance");
            advertiseSelf = owner == instance;
        }
        if (configuredDodag.isUnspecified())
            throw cRuntimeError("Concurrent RPL instances require distinct configured dodagId addresses");
        auto checkPeer = [&](cModule *other) {
            if (other == this)
                return;
            if (other->par("instanceId").intValue() == instance)
                throw cRuntimeError("Concurrent RPL instance IDs must be distinct");
            const char *selected = other->par("dodagId");
            if (!*selected || Ipv6Address(selected) == configuredDodag)
                throw cRuntimeError("Concurrent RPL instances require distinct configured dodagId addresses");
        };
        auto primary = network->getSubmodule("rpl");
        checkPeer(primary);
        for (int i = 0; i < extra; ++i)
            checkPeer(network->getSubmodule("rplExtra", i));
    }
    version = parameter("initialVersion", 0, 255);
    mrhof = !strcmp(par("objective"), "MRHOF");
    if (!mrhof && strcmp(par("objective"), "OF0"))
        throw cRuntimeError("Unknown RPL objective");
    minHop = mrhof ? 128 : 256;
    if (!mrhof)
        rankFactor = parameter("rankFactor", 1, 4);
    parameter("cmprI", 0, 15);
    parameter("cmprE", 0, 15);
    if (root)
        configurationFlags = (par("use6LoRH").boolValue() ? 0x20 : 0) | (par("useRpi23").boolValue() ? 0x10 : 0);
    int exponent = parameter("intervalMin", 0, 30);
    minimum = SimTime(1 << exponent, SIMTIME_MS);
    maximum = SimTime(1 << (exponent + parameter("intervalDoublings", 0, 30 - exponent)), SIMTIME_MS);
    parameter("redundancy", 0, 255);
    parameter("lifetime", 1, 254);
    lifetimeUnit = parameter("lifetimeUnit", 1, 65535);
    if (par("proxyEdar").boolValue()) {
        if (!root || mode != 1)
            throw cRuntimeError("Proxy EDAR requires a non-storing RPL root");
        configurationFlags |= 0x40;
    }
    parameter("maxNeighbors", 1, 65535);
    parameter("maxTargets", 1, 65535);
    parameter("switchThreshold", 0, 65535);
    if (par("probeInterval").doubleValue() <= 0 || par("parentLifetime").doubleValue() <= 0 ||
            par("ackTimeout").doubleValue() <= 0 || par("startDelay").doubleValue() < 0)
        throw cRuntimeError("Invalid RPL timer");
    start = new cMessage("RPL start");
    transmit = new cMessage("Trickle transmit");
    end = new cMessage("Trickle interval");
    maintenance = new cMessage("RPL maintenance");
    repair = new cMessage("Global repair");
    recompute = new cMessage("Link estimate changed");
    retry = new cMessage("DAO acknowledgement timeout");
    expiry = new cMessage("RPL route expiry");
    WATCH(rank);
    WATCH(preferred);
    WATCH(version);
    WATCH(interval);
}

void Rpl::handleStartOperation(LifecycleOperation *)
{
    auto ift = getModuleFromPar<IInterfaceTable>(par("interfaceTableModule"), this);
    table = getModuleFromPar<Ipv6RoutingTable>(par("routingTableModule"), this);
    interface = ift->findInterfaceByName(par("interfaceName"));
    if (!interface)
        throw cRuntimeError("RPL interface not found");
    interface->subscribe("lowpanUnicastAttempt", this);
    scheduleAfter(par("startDelay"), start);
}

void Rpl::handleStopOperation(LifecycleOperation *)
{
    if (!start->isScheduled() && interface->findProtocolData<Ipv6InterfaceData>())
        interface->getProtocolDataForUpdate<Ipv6InterfaceData>()->leaveMulticastGroup(ALL_RPL_NODES);
    interface->unsubscribe("lowpanUnicastAttempt", this);
    for (auto timer : {start, transmit, end, maintenance, repair, recompute, retry, expiry})
        cancelEvent(timer);
    clearRoutes();
    recentRouteErrors.clear();
    leaves.clear();
    neighbors.clear();
    alternatives.clear();
    preferred = dodag = Ipv6Address();
    rank = INFINITE_RANK;
    if (root)
        version = advance(version);
}

void Rpl::finish()
{
    recordScalar("ICMPv6 control bytes sent", controlBytes);
    for (int i : {DIS, DIO, DAO, DAO_ACK, DCO, DCO_ACK}) {
        recordScalar((std::string(names[i]) + " sent").c_str(), sent[i]);
        recordScalar((std::string(names[i]) + " received").c_str(), received[i]);
    }
    recordScalar("Trickle suppressions", suppressed);
    recordScalar("Trickle resets", resets);
    recordScalar("parent changes", switches);
    recordScalar("rejected control packets", rejected);
    recordScalar("rank errors", rankErrors);
    recordScalar("source route errors sent", routeErrorsSent);
    recordScalar("source route errors received", routeErrorsReceived);
    recordScalar("UDP source route errors received", udpRouteErrorsReceived);
    recordScalar("final rank", rank);
    recordScalar("known targets", paths.size());
    OperationalBase::finish();
}

void Rpl::beginInterval(simtime_t length)
{
    interval = length;
    consistent = 0;
    rescheduleAfter(interval * uniform(0.5, 1.0), transmit);
    rescheduleAfter(interval, end);
}

void Rpl::inconsistent()
{
    if (interval > minimum) {
        ++resets;
        beginInterval(minimum);
    }
}

void Rpl::handleMessageWhenUp(cMessage *msg)
{
    if (msg == start) {
        auto data = interface->getProtocolDataForUpdate<Ipv6InterfaceData>();
        local = data->getLinkLocalAddress();
        global = data->getGlblAddress();
        if (local.isUnspecified() || global.isUnspecified())
            throw cRuntimeError("RPL requires both link-local and routable IPv6 addresses");
        data->joinMulticastGroup(ALL_RPL_NODES);
        if (root) {
            if (!configuredDodag.isUnspecified() && configuredDodag != global)
                throw cRuntimeError("RPL root dodagId must match its global address");
            dodag = global;
            rank = minHop;
            emit(registerSignal("rankChanged"), rank);
            if (simtime_t(par("repairAt")) > simTime())
                scheduleAt(par("repairAt"), repair);
        }
        beginInterval(minimum);
        scheduleAfter(uniform(0, minimum.dbl()), maintenance);
    }
    else if (msg == transmit) {
        EV_INFO << "Trickle expiry interval=" << interval << " consistent=" << consistent << endl;
        if (!dodag.isUnspecified()) {
            if (!par("redundancy").intValue() || consistent < par("redundancy").intValue())
                advertise(ALL_RPL_NODES);
            else
                suppressed++;
        }
    }
    else if (msg == end)
        beginInterval(std::min(maximum, interval * 2));
    else if (msg == maintenance)
        maintain();
    else if (msg == recompute)
        selectParent("MAC feedback");
    else if (msg == repair)
        changeVersion(advance(version));
    else if (msg == expiry)
        expirePaths();
    else if (msg == retry) {
        for (auto it = pending.begin(); it != pending.end();) {
            auto& p = it->second;
            if (p.deadline <= simTime()) {
                if (p.retries++ == 2) {
                    if (p.message.external)
                        completeLeaf(p.message, 0x80, false);
                    it = pending.erase(it);
                    continue;
                }
                sendControl(p.message, p.destination);
                p.deadline = simTime() + par("ackTimeout");
            }
            ++it;
        }
        scheduleRetry();
    }
    else {
        if (start->isScheduled() || !process(check_and_cast<Packet *>(msg)))
            rejected++;
        delete msg;
    }
}

void Rpl::maintain()
{
    for (auto it = neighbors.begin(); it != neighbors.end();) {
        auto& n = it->second;
        if (simTime() - n.seen >= simtime_t(par("parentLifetime"))) {
            it = neighbors.erase(it);
            continue;
        }
        if (!root && n.rank < rank && simTime() - n.lastProbe >= simtime_t(par("probeInterval"))) {
            sendControl(RplMessage(DIS), it->first);
            n.lastProbe = simTime();
        }
        ++it;
    }
    for (auto it = alternatives.begin(); it != alternatives.end();) {
        if (simTime() - it->second.seen >= simtime_t(par("parentLifetime")))
            it = alternatives.erase(it);
        else
            ++it;
    }
    for (auto it = leaves.begin(); it != leaves.end();) {
        if (it->second.expires <= simTime())
            it = leaves.erase(it);
        else
            ++it;
    }
    selectParent("neighbor expiry");
    maintainMulticast();
    // A one-way link can keep delivering DIOs long after outbound probes
    // fail. Give it a full parent lifetime to recover and keep probing
    // indefinitely if there is no other DODAG to try.
    bool failedLinks = !alternatives.empty() && std::all_of(neighbors.begin(), neighbors.end(), [this](const auto& entry) {
        const auto& n = entry.second;
        return n.unreachable() && simTime() - n.failedSince >= simtime_t(par("parentLifetime"));
    });
    if (!root && configuredDodag.isUnspecified() && !dodag.isUnspecified() &&
            preferred.isUnspecified() && (neighbors.empty() || failedLinks)) {
        neighbors.clear();
        for (const auto& [id, transaction] : pending)
            if (transaction.message.external)
                completeLeaf(transaction.message, 0x80, false);
        clearRoutes();
        while (!leaves.empty()) {
            auto entry = *leaves.begin();
            RplMessage withdrawn(DAO);
            withdrawn.target = entry.first;
            withdrawn.rovr = entry.second.rovr;
            withdrawn.pathSequence = entry.second.tid;
            completeLeaf(withdrawn, 0x80, true);
        }
        dodag = Ipv6Address();
        configurationFlags = 0;
        lifetimeUnit = par("lifetimeUnit");
        beginInterval(minimum);
        EV_INFO << "RPL lost its DODAG; soliciting a new root" << endl;
        // Rank alternatives by advertised rank, with stable address tie-breaks.
        // Link cost is not known across DODAGs until the new parent is probed.
        auto best = alternatives.end();
        for (auto it = alternatives.begin(); it != alternatives.end(); ++it) {
            const auto& d = it->second.dio;
            if (best == alternatives.end() || d.rank < best->second.dio.rank ||
                    (d.rank == best->second.dio.rank &&
                     (d.dodag < best->second.dio.dodag ||
                      (d.dodag == best->second.dio.dodag && it->first < best->first))))
                best = it;
        }
        if (best != alternatives.end()) {
            auto address = best->first;
            auto dio = best->second.dio;
            auto receivedAt = best->second.seen;
            alternatives.erase(best);
            EV_INFO << "RPL selecting alternative DODAG=" << dio.dodag << " via=" << address
                    << " advertised rank=" << dio.rank << endl;
            processDio(dio, address);
            // Replaying the cached DIO must not renew its lifetime.
            if (auto n = neighbors.find(address); n != neighbors.end())
                n->second.seen = receivedAt;
        }
    }
    if (!root && preferred.isUnspecified())
        sendControl(RplMessage(DIS), ALL_RPL_NODES);
    if (!preferred.isUnspecified() && mode && simTime() >= refresh) {
        pathSequence = advance(pathSequence);
        if (advertiseSelf)
            announce(global, pathSequence, par("lifetime"));
        refresh = simTime() + par("lifetime").intValue() * lifetimeUnit / 3.0;
    }
    scheduleAfter(par("probeInterval"), maintenance);
}

void Rpl::setPath(const Ipv6Address& target, Path path)
{
    auto [it, inserted] = paths.try_emplace(target, std::move(path));
    if (!inserted) {
        if (it->second.expires != SimTime::getMaxTime())
            pathDeadlines.erase({it->second.expires, target});
        it->second = std::move(path);
    }
    if (it->second.expires != SimTime::getMaxTime())
        pathDeadlines.emplace(it->second.expires, target);
}

void Rpl::erasePath(std::map<Ipv6Address, Path>::iterator it)
{
    if (it->second.expires != SimTime::getMaxTime())
        pathDeadlines.erase({it->second.expires, it->first});
    paths.erase(it);
}

void Rpl::expirePaths()
{
    while (!pathDeadlines.empty() && pathDeadlines.begin()->first <= simTime()) {
        const auto& target = pathDeadlines.begin()->second;
        if (mode == 2 || mode == 3)
            setRoute(target, {});
        paths.erase(target);
        pathDeadlines.erase(pathDeadlines.begin());
    }
    // Reinsert even an unchanged deadline to preserve the original event
    // ordering among timers scheduled for the same simulation time.
    cancelEvent(expiry);
    if (!pathDeadlines.empty())
        scheduleAt(pathDeadlines.begin()->first, expiry);
}

void Rpl::changeVersion(uint8_t newVersion)
{
    EV_INFO << "RPL version " << int(version) << " -> " << int(newVersion) << endl;
    version = newVersion;
    clearRoutes();
    neighbors.clear();
    selectParent("global repair");
    beginInterval(minimum);
}

void Rpl::clearRoutes()
{
    for (int i = table->getNumRoutes() - 1; i >= 0; --i) {
        auto route = table->getRoute(i);
        if (route->getSource() == this) {
            table->purgeDestCacheEntriesToNeighbour(route->getNextHop(), interface->getInterfaceId());
            table->deleteRoute(route);
        }
    }
    cancelEvent(expiry);
    paths.clear();
    pathDeadlines.clear();
    multicastBranches.clear();
    multicastAdvertised = false;
    pending.clear();
    lastDao.clear();
    cancelEvent(retry);
}

void Rpl::setRoute(const Ipv6Address& target, const Ipv6Address& via)
{
    for (int i = table->getNumRoutes() - 1; i >= 0; --i) {
        auto route = table->getRoute(i);
        if (route->getSource() == this && route->getDestPrefix() == target) {
            if (route->getNextHop() == via)
                return;
            table->purgeDestCacheEntriesToNeighbour(route->getNextHop(), interface->getInterfaceId());
            table->deleteRoute(route);
        }
    }
    EV_INFO << "RPL route target=" << target << " via=" << via << endl;
    if (!via.isUnspecified()) {
        auto route = new Ipv6Route(target, 128, IRoute::MANET2);
        route->setSource(this);
        route->setNextHop(via);
        route->setInterface(interface);
        route->setMetric(1);
        table->addRoute(route);
    }
}

// Sliding window over actual MAC transmissions. Four consecutive missed
// ACKs invalidate the estimate until an acknowledged probe is received.
int Rpl::Neighbor::cost(bool mrhof, int rankFactor) const
{
    if (unreachable())
        return INFINITE_RANK;
    int acks = std::count(attempts.begin(), attempts.end(), true);
    if (mrhof && !acks)
        return INFINITE_RANK;
    int etx = acks ? (128 * attempts.size() + acks / 2) / acks : 128;
    if (etx > 512)
        return INFINITE_RANK;
    int step = std::clamp((3 * etx + 64) / 128 - 2, 1, 9);
    return std::min(INFINITE_RANK, rank + (mrhof ? etx : 256 * rankFactor * step));
}

void Rpl::receiveSignal(cComponent *, simsignal_t, bool success, cObject *details)
{
    auto frame = check_and_cast<Packet *>(details);
    auto boundary = dynamic_cast<lowpan::LowpanNativeBoundary *>(interface->getSubmodule("boundary"));
    if (!boundary)
        return;
    auto& destination = frame->getTag<lowpan::LowpanTransmissionReq>()->getDestAddress();
    for (auto& [address, n] : neighbors) {
        auto link = boundary->resolveNeighbor(address);
        if (link && *link == destination) {
            if (success && n.unreachable())
                n.attempts.clear();
            n.failures = success ? 0 : n.failures + 1;
            if (n.failures == Neighbor::FAILURE_LIMIT)
                n.failedSince = simTime();
            n.attempts.push_back(success);
            if (n.attempts.size() > 16)
                n.attempts.pop_front();
            EV_INFO << "RPL attempt peer=" << address << " ack=" << success << " cost=" << n.cost(mrhof, rankFactor) << endl;
            // Do not re-enter the MAC from its synchronous signal callback.
            if (!recompute->isScheduled())
                scheduleAfter(SIMTIME_ZERO, recompute);
            break;
        }
    }
}

std::vector<Ipv6Address> Rpl::getEligibleParents() const
{
    std::vector<Ipv6Address> result;
    for (const auto& [address, n] : neighbors)
        if (n.rank / minHop < rank / minHop && n.cost(mrhof, rankFactor) < INFINITE_RANK)
            result.push_back(address);
    return result;
}

void Rpl::selectParent(const char *cause)
{
    if (root)
        return;
    Ipv6Address best;
    int cost = INFINITE_RANK;
    for (auto& address : getEligibleParents()) {
        int candidate = neighbors.at(address).cost(mrhof, rankFactor);
        if (candidate < cost || (candidate == cost && address == preferred)) {
            best = address;
            cost = candidate;
        }
    }
    if (mrhof && neighbors.count(preferred)) {
        auto& current = neighbors.at(preferred);
        int old = current.cost(true, rankFactor);
        if (current.rank / minHop < rank / minHop && old < INFINITE_RANK && old - cost < par("switchThreshold").intValue()) {
            best = preferred;
            cost = old;
        }
    }
    if (rank != cost) {
        rank = cost;
        emit(registerSignal("rankChanged"), rank);
        inconsistent();
    }
    if (best == preferred)
        return;
    ParentChange event;
    event.previous = preferred;
    event.current = best;
    event.interfaceId = interface->getInterfaceId();
    event.instance = instance;
    event.cause = cause;
    if (!preferred.isUnspecified() && (mode == 2 || mode == 3) && strcmp(cause, "global repair")) {
        if (multicastAdvertised) {
            multicastSequence = advance(multicastSequence);
            announce(multicastGroup, multicastSequence, 0);
            multicastAdvertised = false;
        }
        if (advertiseSelf)
            announce(global, pathSequence, 0);
        for (auto& [target, path] : paths)
            announce(target, path.sequence, 0);
    }
    preferred = best;
    setRoute(dodag, preferred);
    ++switches;
    EV_INFO << "RPL parent " << event.previous << " -> " << best << " rank=" << rank << " cause=" << cause << endl;
    emit(registerSignal("parentChanged"), this, &event);
    if (mode && !preferred.isUnspecified()) {
        pathSequence = advance(pathSequence);
        if (advertiseSelf)
            announce(global, pathSequence, par("lifetime"));
        refresh = simTime() + par("lifetime").intValue() * lifetimeUnit / 3.0;
        if (mode == 2 || mode == 3)
            for (auto& [target, path] : paths)
                announce(target, path.sequence, std::max(1, int((path.expires - simTime()).dbl() / lifetimeUnit)));
    }
}

void Rpl::sendControl(const RplMessage& message, const Ipv6Address& destination)
{
    auto packet = new Packet(names[message.code], message.encode());
    bool oneHop = destination.isLinkLocal() || destination == ALL_RPL_NODES;
    auto addresses = packet->addTag<L3AddressReq>();
    addresses->setSrcAddress(oneHop ? local : global);
    addresses->setDestAddress(destination);
    if (oneHop) {
        packet->addTag<InterfaceReq>()->setInterfaceId(interface->getInterfaceId());
        packet->addTag<HopLimitReq>()->setHopLimit(1);
        if (!destination.isMulticast())
            packet->addTag<NextHopAddressReq>()->setNextHopAddress(destination);
    }
    ++sent[message.code];
    controlBytes += packet->getDataLength().get<B>();
    EV_INFO << "Sending " << names[message.code] << " to " << destination << " rank=" << rank
            << " sequence=" << int(message.sequence) << " path=" << int(message.pathSequence)
            << " target=" << message.target << endl;
    send(packet, "out");
}

void Rpl::advertise(const Ipv6Address& destination)
{
    RplMessage dio(DIO);
    dio.instance = instance;
    dio.mode = mode;
    dio.configurationFlags = configurationFlags;
    dio.version = version;
    dio.rank = rank;
    dio.dodag = dodag;
    dio.minHop = minHop;
    dio.ocp = mrhof;
    dio.intervalMin = par("intervalMin");
    dio.doublings = par("intervalDoublings");
    dio.redundancy = par("redundancy");
    dio.lifetime = par("lifetime");
    dio.lifetimeUnit = lifetimeUnit;
    sendControl(dio, destination);
}

void Rpl::announce(const Ipv6Address& target, uint8_t pathSeq, int lifetime)
{
    RplMessage dao(DAO);
    dao.instance = instance;
    dao.ack = true;
    dao.sequence = sequence = advance(sequence);
    dao.target = target;
    dao.pathSequence = pathSeq;
    dao.lifetime = lifetime;
    // In non-storing mode the selected profile assigns the DODAG prefix
    // and the same IID as the link-local address to every router.
    if (mode == 1) {
        dao.parent = preferred;
        dao.parent.setPrefix(dodag, 64);
    }
    auto destination = mode == 1 ? dodag : preferred;
    sendControl(dao, destination);
    pending.insert_or_assign(sequence, Pending{destination, dao, simTime() + par("ackTimeout"), 0});
    scheduleRetry();
}

void Rpl::scheduleRetry()
{
    cancelEvent(retry);
    if (!pending.empty()) {
        auto earliest = std::min_element(pending.begin(), pending.end(),
                [](auto& a, auto& b) { return a.second.deadline < b.second.deadline; });
        scheduleAt(earliest->second.deadline, retry);
    }
}

bool Rpl::process(Packet *packet)
{
    if (packet->getTag<InterfaceInd>()->getInterfaceId() != interface->getInterfaceId())
        return false;
    auto addresses = packet->getTag<L3AddressInd>();
    auto source = addresses->getSrcAddress().toIpv6();
    auto destination = addresses->getDestAddress().toIpv6();
    auto icmp = packet->peekAtFront<Icmpv6Header>();
    auto error = dynamicPtrCast<const Icmpv6DestUnreachableMsg>(icmp);
    if (error && error->getCode() == SOURCE_ROUTE_ERROR)
        return root && mode == 1 && source.isGlobal() && source != global && destination == global &&
                processSourceRouteError(packet, source);
    auto header = dynamicPtrCast<const RplHeader>(icmp);
    RplMessage message(DIS);
    if (!header || !message.decode(*header) || source == local || source == global)
        return false;
    if (message.code != DIS && message.instance != instance)
        return false;
    if ((message.code == DIS || message.code == DIO) && (!source.isLinkLocal() ||
            (destination != ALL_RPL_NODES && destination != local)))
        return false;
    ++received[message.code];
    EV_INFO << "Received " << names[message.code] << " from " << source << " rank=" << message.rank << endl;
    switch (message.code) {
        case DIS:
            if (rank == INFINITE_RANK || ((message.predicates & 0x80) && message.version != version) ||
                    ((message.predicates & 0x40) && message.instance != instance) ||
                    ((message.predicates & 0x20) && message.dodag != dodag))
                return false;
            if (destination.isMulticast())
                inconsistent();
            else
                advertise(source);
            return true;
        case DIO:
            return processDio(message, source);
        case DAO:
            return mode && processDao(message, source);
        case DCO:
            return processCleanup(message, source);
        case DCO_ACK:
            return false; // The root sends unsolicited cleanup without requesting DCO-ACK.
        case DAO_ACK: {
            auto it = pending.find(message.sequence);
            if (it == pending.end() || source != it->second.destination ||
                    (!message.dodag.isUnspecified() && message.dodag != dodag))
                return false;
            auto dao = it->second.message;
            pending.erase(it);
            if (dao.external)
                completeLeaf(dao, message.status, false);
            scheduleRetry();
            return message.status < 128;
        }
    }
    return false;
}

bool Rpl::processDio(const RplMessage& dio, const Ipv6Address& source)
{
    if (!dio.dodag.isGlobal() ||
            dio.ocp != mrhof || dio.minHop != minHop || dio.mode != mode || dio.rank < minHop ||
            dio.intervalMin != par("intervalMin").intValue() || dio.doublings != par("intervalDoublings").intValue() ||
            dio.redundancy != par("redundancy").intValue() || dio.lifetime != par("lifetime").intValue()) {
        alternatives.erase(source);
        return false;
    }
    // A neighbor advertising a different DODAG can no longer be a
    // parent in this one, even when policy pins us to the old root.
    if (dodag != dio.dodag && neighbors.erase(source))
        selectParent("DODAG change");
    if (!configuredDodag.isUnspecified() && configuredDodag != dio.dodag)
        return false;
    if (!dodag.isUnspecified() && dodag != dio.dodag) {
        if (root)
            return false;
        // A poison or a change of DODAG from this sender invalidates its
        // previous advertisement; do not allow unbounded candidate growth.
        if (dio.rank == INFINITE_RANK)
            alternatives.erase(source);
        else if (alternatives.count(source) || alternatives.size() < size_t(par("maxNeighbors").intValue())) {
            EV_INFO << "RPL alternative DODAG=" << dio.dodag << " via=" << source
                    << " advertised rank=" << dio.rank << endl;
            alternatives.insert_or_assign(source, Alternative{dio, simTime()});
        }
        return true;
    }
    alternatives.erase(source);
    if (dodag.isUnspecified()) {
        if (dio.rank == INFINITE_RANK)
            return false;
        dodag = dio.dodag;
        version = dio.version;
    }
    if (version != dio.version) {
        if (root || !newer(dio.version, version)) {
            inconsistent();
            return false;
        }
        changeVersion(dio.version);
    }
    if (!root && (preferred.isUnspecified() || preferred == source)) {
        configurationFlags = dio.configurationFlags;
        lifetimeUnit = dio.lifetimeUnit;
    }
    if (dio.rank == INFINITE_RANK)
        inconsistent();
    if (root)
        return true;
    if (!neighbors.count(source) && dio.rank >= rank)
        return true;
    if (!neighbors.count(source) && neighbors.size() >= size_t(par("maxNeighbors").intValue())) {
        EV_WARN << "RPL neighbor table full, ignoring " << source << endl;
        return false;
    }
    bool known = neighbors.count(source);
    auto previous = preferred;
    auto oldRank = rank;
    auto& n = neighbors[source];
    n.rank = dio.rank;
    n.seen = simTime();
    if (n.rank < rank && n.attempts.empty() && n.lastProbe == SIMTIME_ZERO) {
        n.lastProbe = simTime();
        sendControl(RplMessage(DIS), source);
    }
    selectParent("DIO");
    if (known && previous == preferred && rank == oldRank && dio.rank / minHop < rank / minHop)
        consistent++;
    return true;
}

bool Rpl::handlesMulticast(const Ipv6Address& group) const
{
    return isUp() && mode == 3 && !multicastGroup.isUnspecified() && multicastGroup == group;
}

std::vector<Ipv6Address> Rpl::getMulticastNextHops(const Ipv6Address& group) const
{
    std::vector<Ipv6Address> result;
    if (!handlesMulticast(group) || start->isScheduled() || rank == INFINITE_RANK)
        return result;
    if (!preferred.isUnspecified())
        result.push_back(preferred);
    for (const auto& [child, branch] : multicastBranches)
        if (branch.active && branch.expires > simTime())
            result.push_back(child);
    return result;
}

void Rpl::maintainMulticast()
{
    if (mode != 3 || multicastGroup.isUnspecified())
        return;
    for (auto it = multicastBranches.begin(); it != multicastBranches.end();)
        if (it->second.expires <= simTime())
            it = multicastBranches.erase(it);
        else
            ++it;
    auto data = interface->findProtocolData<Ipv6InterfaceData>();
    bool active = std::any_of(multicastBranches.begin(), multicastBranches.end(),
            [](const auto& entry) { return entry.second.active; }) ||
            (data && data->isMemberOfMulticastGroup(multicastGroup));
    if (!root && !preferred.isUnspecified() && (active || multicastAdvertised)) {
        multicastSequence = advance(multicastSequence);
        announce(multicastGroup, multicastSequence, active ? par("lifetime").intValue() : 0);
        multicastAdvertised = active;
    }
}

bool Rpl::processMulticastDao(const RplMessage& dao, const Ipv6Address& source)
{
    if (!handlesMulticast(dao.target) || start->isScheduled() || rank == INFINITE_RANK || !source.isLinkLocal() || source == preferred ||
            !dao.parent.isUnspecified() || dao.external || !dao.rovr.empty() || dao.proxy ||
            (!dao.dodag.isUnspecified() && dao.dodag != dodag))
        return false;
    auto acknowledge = [&](uint8_t status) {
        if (dao.ack) {
            RplMessage reply(DAO_ACK);
            reply.instance = instance;
            reply.sequence = dao.sequence;
            reply.status = status;
            sendControl(reply, source);
        }
    };
    auto last = lastDao.find(source);
    if (last != lastDao.end() && !newer(dao.sequence, last->second.sequence)) {
        if (last->second.sequence != dao.sequence || last->second.target != dao.target)
            return false;
        acknowledge(last->second.status);
        return true;
    }
    auto branch = multicastBranches.find(source);
    if ((branch == multicastBranches.end() &&
            multicastBranches.size() >= size_t(par("maxTargets").intValue())) ||
            (last == lastDao.end() && lastDao.size() >= size_t(par("maxTargets").intValue()))) {
        acknowledge(128);
        return false;
    }
    if (branch != multicastBranches.end() && dao.pathSequence != branch->second.sequence &&
            !newer(dao.pathSequence, branch->second.sequence)) {
        lastDao[source] = {dao.sequence, 0, dao.target};
        acknowledge(0);
        return true;
    }
    // Keep a bounded No-Path tombstone to reject an older path sequence
    // arriving later in a fresh DAO transaction.
    if (!dao.lifetime)
        multicastBranches[source] = {dao.pathSequence, simTime() + par("lifetime").intValue() * lifetimeUnit, false};
    else {
        auto expires = dao.lifetime == 255 ? SimTime::getMaxTime() : simTime() + dao.lifetime * lifetimeUnit;
        if (branch != multicastBranches.end() && branch->second.sequence == dao.pathSequence) {
            if (!branch->second.active) {
                lastDao[source] = {dao.sequence, 0, dao.target};
                acknowledge(0);
                return true;
            }
            expires = std::min(expires, branch->second.expires);
        }
        multicastBranches[source] = {dao.pathSequence, expires, true};
    }
    lastDao[source] = {dao.sequence, 0, dao.target};
    acknowledge(0);
    return true;
}

bool Rpl::registerLeaf(const Ipv6Address& target, const std::vector<uint8_t>& rovr, uint8_t tid, int lifetimeMinutes,
        bool refresh)
{
    Enter_Method("registerLeaf");
    if ((getParentModule()->hasPar("numExtraRpl") && getParentModule()->par("numExtraRpl").intValue()) ||
            !isUp() || start->isScheduled() || root || mode != 1 || preferred.isUnspecified() ||
            !target.isGlobal() || target == global || target == dodag || lifetimeMinutes < 0 || lifetimeMinutes > 65535 ||
            rovr.empty() || rovr.size() > 32 || rovr.size() % 8 ||
            (!leaves.count(target) && leaves.size() >= size_t(par("maxTargets").intValue())))
        return false;
    // Keep the advertised route alive beyond the registration, including
    // the acknowledgement round trip. 255 denotes infinity, not saturation.
    int units = lifetimeMinutes ? 1 + int((60 * lifetimeMinutes + par("ackTimeout").doubleValue()) / lifetimeUnit) : 0;
    if (units > 254 || pending.count(advance(sequence)))
        return false;
    RplMessage dao(DAO);
    dao.instance = instance;
    dao.sequence = sequence = advance(sequence);
    dao.target = target;
    dao.parent = global;
    dao.ack = dao.external = true;
    dao.rovr = rovr;
    dao.proxy = proxiesEdar() && refresh;
    dao.pathSequence = tid;
    dao.lifetime = units;
    leaves[target] = {tid, rovr, simTime() + 60 * lifetimeMinutes};
    sendControl(dao, dodag);
    pending.emplace(sequence, Pending{dodag, dao, simTime() + par("ackTimeout"), 0});
    scheduleRetry();
    return true;
}

void Rpl::completeLeaf(const RplMessage& dao, uint8_t status, bool cleanup)
{
    auto it = leaves.find(dao.target);
    bool current = it != leaves.end() && it->second.rovr == dao.rovr &&
            (it->second.tid == dao.pathSequence || (cleanup && newer(dao.pathSequence, it->second.tid)));
    // A DCO may arrive before the DAO-ACK. Still let ND retire the pending
    // transaction, without touching a newer binding for the same address.
    auto tid = current ? it->second.tid : dao.pathSequence;
    if (current && (cleanup || (status & 0x80) || !dao.lifetime))
        leaves.erase(it);
    auto nd = check_and_cast<lowpan::LowpanIpv6NeighbourDiscovery *>(getParentModule()->getSubmodule("neighbourDiscovery"));
    nd->leafResult(dao.target, tid, status, cleanup);
}

bool Rpl::processCleanup(const RplMessage& dco, const Ipv6Address& source)
{
    if (root || mode != 1 || source != dodag || dco.lifetime || !dco.external ||
            (!dco.dodag.isUnspecified() && dco.dodag != dodag))
        return false;
    auto it = leaves.find(dco.target);
    bool valid = it != leaves.end() && it->second.rovr == dco.rovr && newer(dco.pathSequence, it->second.tid);
    if (valid)
        completeLeaf(dco, dco.status, true);
    if (dco.ack) {
        RplMessage reply(DCO_ACK);
        reply.instance = instance;
        reply.sequence = dco.sequence;
        reply.status = valid ? 0 : 0x81;
        sendControl(reply, source);
    }
    return valid;
}

bool Rpl::processDao(const RplMessage& dao, const Ipv6Address& source)
{
    if (mode == 3 && dao.target.isMulticast())
        return processMulticastDao(dao, source);
    bool storing = mode == 2 || mode == 3;
    if (rank == INFINITE_RANK || !dao.target.isGlobal() || dao.target == global || dao.target == dodag ||
            (!dao.dodag.isUnspecified() && dao.dodag != dodag) ||
            (storing && (!source.isLinkLocal() || source == preferred || !dao.parent.isUnspecified() || dao.external)) ||
            (!storing && (!root || !dao.parent.isGlobal() || dao.parent == dao.target ||
                    source != (dao.external ? dao.parent : dao.target))) ||
            dao.external != !dao.rovr.empty() || (dao.proxy && (!dao.external || !proxiesEdar())))
        return false;
    auto acknowledge = [&](int status) {
        if (dao.ack) {
            RplMessage reply(DAO_ACK);
            reply.instance = instance;
            reply.sequence = dao.sequence;
            reply.status = status;
            sendControl(reply, source);
        }
    };
    // A destination can belong to only one concurrent instance in this
    // profile: the IPv6 routing table has no instance selector.
    auto network = getParentModule();
    int extra = network->hasPar("numExtraRpl") ? network->par("numExtraRpl").intValue() : 0;
    auto conflicts = [&](cModule *module) {
        auto peer = dynamic_cast<Rpl *>(module);
        if (!peer || peer == this)
            return false;
        auto existing = peer->paths.find(dao.target);
        return peer->dodag == dao.target ||
                (existing != peer->paths.end() && existing->second.expires > simTime());
    };
    bool collision = extra && conflicts(network->getSubmodule("rpl"));
    for (int i = 0; i < extra; ++i)
        collision |= conflicts(network->getSubmodule("rplExtra", i));
    if (collision) {
        acknowledge(128);
        return false;
    }
    auto last = lastDao.find(source);
    if (last != lastDao.end() && !newer(dao.sequence, last->second.sequence)) {
        if (last->second.sequence != dao.sequence || last->second.target != dao.target)
            return false;
        acknowledge(last->second.status);
        return true;
    }
    auto it = paths.find(dao.target);
    if ((it == paths.end() && paths.size() >= size_t(par("maxTargets").intValue())) ||
            (last == lastDao.end() && lastDao.size() >= size_t(par("maxTargets").intValue()))) {
        EV_WARN << "RPL destination table full, ignoring " << dao.target << endl;
        acknowledge(128);
        return false;
    }
    auto finishDao = [&](uint8_t status) {
        lastDao[source] = {dao.sequence, status, dao.target};
        acknowledge(status);
        return status < 128;
    };
    auto via = storing ? source : dao.parent;
    if (it != paths.end()) {
        if (dao.rovr != it->second.rovr)
            return finishDao(0xc1); // EARO duplicate
        if (dao.pathSequence != it->second.sequence && !newer(dao.pathSequence, it->second.sequence))
            return finishDao(dao.external ? 0xc3 : 0); // stale external registration moved
        if (dao.external && via != it->second.next && dao.pathSequence == it->second.sequence)
            return finishDao(0xc3);
    }
    if (!dao.lifetime && (it == paths.end() || it->second.next != via))
        return finishDao(0);
    if (dao.proxy) {
        auto nd = check_and_cast<lowpan::LowpanIpv6NeighbourDiscovery *>(getParentModule()->getSubmodule("neighbourDiscovery"));
        auto status = nd->proxyLeaf(dao.target, dao.rovr, dao.pathSequence, dao.lifetime * lifetimeUnit / 60);
        if (status)
            return finishDao(0xc0 | (status & 63));
    }
    if (dao.lifetime == 0) {
        erasePath(it);
        if (storing)
            setRoute(dao.target, {});
    }
    else {
        if (dao.external && it != paths.end() && it->second.next != via) {
            RplMessage dco(DCO);
            dco.instance = instance;
            dco.sequence = cleanupSequence = advance(cleanupSequence);
            dco.status = 0xc3; // U + A + EARO Moved
            dco.external = true;
            dco.target = dao.target;
            dco.pathSequence = dao.pathSequence;
            dco.rovr = dao.rovr;
            sendControl(dco, it->second.next);
        }
        auto expires = dao.lifetime == 255 ? SimTime::getMaxTime() : simTime() + dao.lifetime * lifetimeUnit;
        if (it != paths.end() && it->second.sequence == dao.pathSequence)
            expires = std::min(expires, it->second.expires);
        setPath(dao.target, {via, dao.pathSequence, expires, dao.rovr});
        if (storing)
            setRoute(dao.target, via);
    }
    expirePaths();
    if (storing && !root)
        announce(dao.target, dao.pathSequence, dao.lifetime);
    return finishDao(dao.proxy ? 0x40 : 0);
}

} // namespace inet::rpl
