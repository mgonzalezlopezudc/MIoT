// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/routing/thread/ThreadDiscovery.h"

#include <algorithm>
#include <array>
#include <functional>
#include <string>

#include "inet/networklayer/ipv6/Ipv6Route.h"
#include "inet/networklayer/ipv6/Ipv6RoutingTable.h"
#include "inet/networklayer/ipv6/Ipv6InterfaceData.h"
#include "miot/linklayer/lowpan/LowpanLayer.h"

namespace inet::thread {
namespace {
constexpr uint64_t PREFIX = 0xfd123456789a0001ULL;
Ipv6Address rloc(uint16_t locator) { return Ipv6Address(PREFIX, 0x000000fffe000000ULL | locator); }
Ipv6Address endpointAddress(uint64_t iid) { return Ipv6Address(PREFIX, iid); }
lowpan::LowpanLayer *layer(NetworkInterface *nic) { return check_and_cast<lowpan::LowpanLayer *>(nic->getSubmodule("lowpan")); }
Ipv6RoutingTable *table(ThreadDiscovery *app) {
    return check_and_cast<Ipv6RoutingTable *>(app->getParentModule()->getSubmodule("ipv6")->getSubmodule("routingTable"));
}
int idOf(uint16_t address) { return address && !(address & 0x3ff) && address <= 3072 ? address / 1024 : 0; }
int quality(const std::string& value, int id) { return value.at(id - 1) - '0'; }
int cost(int q) { static const int costs[] = {16, 4, 2, 1}; return costs[q]; }

// Thread Network Data Prefix TLV, containing a 6LoWPAN ID sub-TLV.
void addPrefix(Bytes& data, uint64_t prefix, int cid, bool stable)
{
    data.push_back((1 << 1) | stable);
    data.push_back(14); // domain, prefix length, prefix, sub-TLV header and value
    data.push_back(0); // domain ID
    data.push_back(64);
    for (int i = 7; i >= 0; --i) data.push_back(prefix >> (8 * i));
    data.push_back((3 << 1) | stable);
    data.push_back(2);
    data.push_back(0x10 | cid); // compression permitted, context ID
    data.push_back(64);
}
}

void ThreadDiscovery::formPartition()
{
    leader = idOf(locator);
    weight = par("leaderWeight").intValue();
    // Disjoint low bits prevent collisions among the three provisioned router IDs.
    partition = (uint32_t(intuniform(0, 0x3fffffff)) << 2) | leader;
    EV_INFO << "Formed partition=" << partition << " leader=" << int(leader) << endl;
}

void ThreadDiscovery::evaluateRole()
{
    for (auto it = heardRouters.begin(); it != heardRouters.end(); )
        if (it->second <= simTime()) it = heardRouters.erase(it);
        else ++it;
    const int count = heardRouters.size();
    bool eligible = parentRole ? count >= par("demoteAtRouters").intValue() :
                                phase == ATTACHED && count < par("promoteBelowRouters").intValue();
    if (!eligible)
        roleConditionSince = -1;
    else {
        if (roleConditionSince < SIMTIME_ZERO) roleConditionSince = simTime();
        if (simTime() - roleConditionSince >= SimTime(par("roleHoldTime").doubleValue())) {
            EV_INFO << "Thread role eligibility router=" << parentRole << " heard=" << count << endl;
            roleConditionSince = -1;
            changeRole();
        }
    }
    scheduleAfter(par("roleCheckInterval"), roleChange);
}

bool ThreadDiscovery::routerIdInUse(uint16_t address) const
{
    // The domain reports a short address only when exactly one interface has it.
    // Inspect Thread peers as well, so duplicates and in-flight SETs cannot make
    // an occupied ID appear free. Events execute serially within a simulation.
    std::function<bool(cModule *)> occupied = [&](cModule *module) {
        auto other = dynamic_cast<ThreadDiscovery *>(module);
        if (other && other != this && other->domain == domain) {
            if (other->phase == PROMOTING || other->phase == DEMOTING) {
                if (other->locator == address) return true;
            }
            else if (other->parentRole) {
                auto id = other->locator ? other->locator : other->par("routerLocator").intValue();
                if (id == address) return true;
            }
        }
        for (cModule::SubmoduleIterator it(module); !it.end(); ++it)
            if (occupied(*it)) return true;
        return false;
    };
    return occupied(getSimulation()->getSystemModule()) ||
            domain->contains(LowpanAddress(LowpanAddress::SHORT, address));
}

void ThreadDiscovery::changeRole()
{
    auto data = radioInterface->getProtocolDataForUpdate<Ipv6InterfaceData>();
    if (!parentRole) {
        auto reserved = checked_int_cast<uint16_t>(par("routerLocator").intValue());
        if (par("allocateRouterId").boolValue()) {
            reserved = 0;
            for (int id = 1; id <= 3; ++id)
                if (!routerIdInUse(id * 1024)) {
                    reserved = id * 1024;
                    break;
                }
        }
        if (phase != ATTACHED || !reserved || routerIdInUse(reserved)) {
            EV_WARN << "Promotion skipped: child is detached or router ID is unavailable" << endl;
            return;
        }
        if (par("allocateRouterId").boolValue())
            EV_INFO << "Allocated Thread router ID=" << reserved / 1024 << endl;
        cancelEvent(update);
        cancelEvent(timer);
        data->removeAddress(rloc(locator));
        domain->removeDynamicNeighbor(radioInterface->getId(), rloc(candidate->locator), this);
        domain->removeDynamicNeighbor(radioInterface->getId(), peer, this);
        candidate.reset();
        updatePending = false;
        locator = reserved;
        phase = PROMOTING;
    }
    else {
        expireChildren();
        if (!children.empty()) {
            EV_WARN << "Demotion skipped while children are registered" << endl;
            return;
        }
        cancelEvent(timer);
        cancelEvent(expiry);
        challenge.reset();
        offers.clear();
        stopRouting();
        // A child receives the stable subset, whose version need not equal
        // the former router's full Network Data version.
        dataVersion = stableVersion = 1;
        if (!par("autoRouterRoles").boolValue())
            socket.leaveMulticastGroup(Ipv6Address::ALL_ROUTERS_2);
        data->removeAddress(rloc(locator));
        parentRole = false;
        emit(registerSignal("threadRoleChanged"), 0L);
        phase = DEMOTING;
    }
    setAttempts = 0;
    submitAddress();
}

void ThreadDiscovery::startRouting()
{
    auto q = par("inboundQuality").stdstringValue();
    if (q.size() != 3 || !std::all_of(q.begin(), q.end(), [](char c) { return c >= '0' && c <= '3'; }) ||
            (parentRole && !idOf(locator)) || par("advertiseUntil").doubleValue() < 0 ||
            par("advertisementOffset").doubleValue() < 0)
        throw cRuntimeError("Invalid Thread routing profile");
    if (formPartitions && parentRole) formPartition();
    dataVersion = stableVersion = parentRole && locator == leader * 1024 ? 2 : 1;
    if (parentRole && locator == leader * 1024) {
        DiscoveryMessage own{DiscoveryMessage::ADVERTISEMENT, 0, 0};
        populateData(own, false);
        if (!learnData(own, false)) throw cRuntimeError("Invalid local Thread Network Data");
    }
    if (parentRole) {
        int id = idOf(locator);
        scheduleAfter(SimTime(0.15 * id), requestLinks);
        scheduleAfter(SimTime(0.7 + 0.15 * id) + SimTime(par("advertisementOffset").doubleValue()), advertise);
    }
}

void ThreadDiscovery::stopRouting()
{
    if (acceptLink) cancelEvent(acceptLink);
    linkReply.reset();
    if (requestLinks) cancelEvent(requestLinks);
    if (advertise) cancelEvent(advertise);
    if (parentRole) {
        for (const auto& entry : children)
            if (entry.second.reachable) childRoute(entry.second.endpoint, false);
        for (int id = 1; id <= 3; ++id) {
            uint16_t final = id * 1024;
            if (final != locator) {
                routerRoute(final, false);
                layer(radioInterface)->clearThreadRoute(final);
                domain->removeDynamicNeighbor(radioInterface->getId(), rloc(final), this);
            }
        }
    }
    if (stableVersion >= 2)
        layer(radioInterface)->removeLearnedContext(0);
    if (parentRole && dataVersion >= 2)
        layer(radioInterface)->removeLearnedContext(1);
    links.clear();
    paths.clear();
    linkChallenge.reset();
}

void ThreadDiscovery::routingTimer(cMessage *msg)
{
    if (msg == acceptLink) {
        transmit(linkRequester, *linkReply);
        linkReply.reset();
    }
    else if (msg == requestLinks) {
        updatePaths();
        linkChallenge = newChallenge();
        linkDeadline = simTime() + 3;
        DiscoveryMessage request{DiscoveryMessage::LINK_REQUEST, 0, *linkChallenge};
        request.locator = locator;
        transmit(Ipv6Address::ALL_ROUTERS_2, request);
        scheduleAfter(6, requestLinks);
    }
    else if (msg == advertise) {
        updatePaths();
        if (formPartitions && locator != leader * 1024 && simTime() >= leaderExpiry) {
            formPartition();
            ++partitionChanges;
        }
        if (locator == leader * 1024 && simTime() >= 5 && dataVersion == 2) {
            dataVersion = 3;
            DiscoveryMessage own{DiscoveryMessage::ADVERTISEMENT, 0, 0};
            populateData(own, false);
            if (!learnData(own, false)) throw cRuntimeError("Invalid updated Thread Network Data");
            EV_INFO << "Thread Network Data version=" << int(dataVersion) << " stable=" << int(stableVersion) << endl;
        }
        if (simTime() <= SimTime(par("advertiseUntil").doubleValue())) {
            DiscoveryMessage message{DiscoveryMessage::ADVERTISEMENT, 0, 0};
            message.locator = locator;
            for (int id = 1; id <= 3; ++id) {
                uint16_t target = id * 1024;
                auto path = paths.find(target);
                if (target != locator && path != paths.end() && path->second.until > simTime())
                    message.paths[id - 1] = uint8_t(path->second.cost);
                auto direct = links.find(target);
                if (direct != links.end() && direct->second.until > simTime())
                    message.paths[id - 1] |= (direct->second.out << 6) | (direct->second.in << 4);
            }
            populateData(message, false);
            transmit(Ipv6Address::ALL_ROUTERS_2, message);
            ++advertisements;
        }
        scheduleAfter(2, advertise);
    }
}

bool ThreadDiscovery::handleRouterMessage(const Ipv6Address& source, const DiscoveryMessage& message)
{
    int id = idOf(message.locator);
    int own = idOf(locator);
    if (!id || id == own) return false;
    auto qualities = par("inboundQuality").stdstringValue();
    auto inbound = quality(qualities, id);
    if (!inbound) return false;
    if (message.command == DiscoveryMessage::LINK_REQUEST) {
        if (linkReply || !bindPeer(source, simTime() + 8)) return false;
        DiscoveryMessage reply{DiscoveryMessage::LINK_ACCEPT, 0, 0, message.challenge};
        reply.locator = locator;
        reply.margin = 10 * inbound;
        reply.dataVersion = dataVersion;
        reply.stableVersion = stableVersion;
        // The two ends of the line cannot hear each other. Stagger
        // their replies to a common request at the middle router.
        linkRequester = source;
        linkReply = reply;
        scheduleAfter(SimTime(15 * own, SIMTIME_MS), acceptLink);
        EV_INFO << "Thread Link Accept to=" << message.locator << " margin=" << int(reply.margin) << endl;
        return true;
    }
    if (message.command == DiscoveryMessage::LINK_ACCEPT) {
        if (!linkChallenge || simTime() >= linkDeadline || message.response != *linkChallenge ||
                message.margin < 10 || message.margin > 30 || message.margin % 10 || !bindPeer(source, simTime() + 8))
            return false;
        auto& link = links[message.locator];
        link.address = source;
        link.until = simTime() + 8;
        link.in = inbound;
        link.out = message.margin / 10;
        ++acceptedLinks;
        EV_INFO << "Thread accepted link locator=" << message.locator << " inbound=" << int(link.in)
                << " outbound=" << int(link.out) << " until=" << link.until << endl;
        updatePaths();
        return true;
    }
    if (message.command != DiscoveryMessage::ADVERTISEMENT) return false;
    auto found = links.find(message.locator);
    if (found == links.end() || found->second.until <= simTime() || found->second.address != source) return false;
    if (formPartitions) {
        // With three routers a valid two-hop report comes from a direct
        // neighbor of the Leader. Never renew a lease via a reflected route.
        auto route = message.paths[message.leader - 1];
        bool direct = message.leader == id;
        if (message.leader != own && (direct || ((route >> 6) && (route & 0x30) && (route & 15)))) {
            auto incoming = std::make_pair(message.weight, message.partition);
            auto current = std::make_pair(weight, partition);
            if (incoming > current || (incoming == current && leader == message.leader)) {
                if (message.networkData.empty() || !learnData(message, false)) return false;
                if (incoming > current) {
                    ++partitionChanges;
                    partition = message.partition;
                    leader = message.leader;
                    weight = message.weight;
                    EV_INFO << "Joined partition=" << partition << " leader=" << int(leader) << endl;
                }
                leaderExpiry = simTime() + par("leaderTimeout");
            }
        }
        if (partition != message.partition || leader != message.leader || weight != message.weight)
            return false;
    }
    else if (!message.networkData.empty() && locator != 1024 && !learnData(message, false)) return false;
    found->second.paths = message.paths;
    found->second.pathsUntil = simTime() + 5;
    EV_INFO << "Thread advertisement from=" << message.locator << " routes=" << int(message.paths[0] & 15)
            << "," << int(message.paths[1] & 15) << "," << int(message.paths[2] & 15) << endl;
    updatePaths();
    return true;
}

void ThreadDiscovery::updatePaths()
{
    if (!parentRole) return;
    auto old = paths;
    paths.clear();
    for (int targetId = 1; targetId <= 3; ++targetId) {
        uint16_t target = targetId * 1024;
        if (target == locator) continue;
        for (const auto& entry : links) {
            const auto& link = entry.second;
            if (link.until <= simTime()) continue;
            int linkCost = cost(std::min(link.in, link.out));
            int remote = entry.first == target ? 0 : (link.pathsUntil > simTime() ? link.paths[targetId - 1] & 15 : 0);
            if (entry.first != target && !remote) continue;
            int total = linkCost + remote;
            if (total > 15) continue;
            simtime_t until = entry.first == target ? link.until : std::min(link.until, link.pathsUntil);
            auto current = paths.find(target);
            if (current == paths.end() || total < current->second.cost ||
                    (total == current->second.cost && entry.first < current->second.next))
                paths[target] = {entry.first, total, until};
        }
        auto current = paths.find(target);
        if (current == paths.end()) {
            layer(radioInterface)->clearThreadRoute(target);
            domain->removeDynamicNeighbor(radioInterface->getId(), rloc(target), this);
            if (old.count(target)) {
                routerRoute(target, false);
                EV_INFO << "Thread route expired final=" << target << endl;
            }
            continue;
        }
        LowpanAddress final(LowpanAddress::SHORT, target);
        if (!domain->contains(final) || !domain->installDynamicNeighbor(radioInterface->getId(), rloc(target), final, current->second.until, this)) {
            paths.erase(current);
            if (old.count(target)) routerRoute(target, false);
            layer(radioInterface)->clearThreadRoute(target);
            continue;
        }
        layer(radioInterface)->setThreadRoute(target, current->second.next, current->second.until);
        if (!old.count(target)) routerRoute(target, true);
        if (!old.count(target) || old[target].next != current->second.next || old[target].cost != current->second.cost)
            EV_INFO << "Thread route final=" << target << " next=" << current->second.next
                    << " cost=" << current->second.cost << " until=" << current->second.until << endl;
    }
}

void ThreadDiscovery::populateData(DiscoveryMessage& message, bool stable) const
{
    message.dataVersion = stable ? stableVersion : dataVersion;
    message.stableVersion = stableVersion;
    message.networkData.clear();
    if (stableVersion < 2) return;
    addPrefix(message.networkData, PREFIX, 0, true);
    if (!stable) addPrefix(message.networkData, dataVersion >= 3 ? 0xfd123456789a0003ULL : 0xfd123456789a0002ULL, 1, false);
}

bool ThreadDiscovery::learnData(const DiscoveryMessage& message, bool stable)
{
    if (message.stableVersion != 2 || (message.dataVersion != 2 && message.dataVersion != 3)) return false;
    Bytes expected;
    addPrefix(expected, PREFIX, 0, true);
    if (!stable) addPrefix(expected, message.dataVersion == 3 ? 0xfd123456789a0003ULL : 0xfd123456789a0002ULL, 1, false);
    if (message.networkData != expected || message.dataVersion < dataVersion) return false;
    auto lowpan = layer(radioInterface);
    lowpan->setCompressionContext(0, Ipv6Address(PREFIX, 0), 64, true, SIMTIME_MAX);
    if (!stable) {
        uint64_t temporary = message.dataVersion == 3 ? 0xfd123456789a0003ULL : 0xfd123456789a0002ULL;
        lowpan->setCompressionContext(1, Ipv6Address(temporary, 0), 64, true, SIMTIME_MAX);
    }
    if (formPartitions && !parentRole) {
        partition = message.partition;
        weight = message.weight;
        leader = message.leader;
    }
    dataVersion = message.dataVersion;
    stableVersion = message.stableVersion;
    EV_INFO << "Thread Network Data learned version=" << int(dataVersion) << " stable=" << int(stableVersion)
            << " stableOnly=" << stable << endl;
    return true;
}

void ThreadDiscovery::routerRoute(uint16_t target, bool add)
{
    auto routingTable = table(this);
    auto address = rloc(target);
    for (int i = routingTable->getNumRoutes() - 1; i >= 0; --i) {
        auto route = routingTable->getRoute(i);
        if (route->getSource() == this && route->getDestPrefix() == address && route->getPrefixLength() == 128) {
            routingTable->purgeDestCacheEntriesToNeighbour(address, radioInterface->getInterfaceId());
            routingTable->deleteRoute(route);
        }
    }
    if (add) {
        auto route = new Ipv6Route(address, 128, IRoute::MANET2);
        route->setSource(this);
        route->setInterface(radioInterface);
        route->setMetric(1);
        routingTable->addRoute(route);
    }
}

void ThreadDiscovery::childRoute(uint64_t iid, bool add)
{
    auto routingTable = table(this);
    auto target = endpointAddress(iid);
    for (int i = routingTable->getNumRoutes() - 1; i >= 0; --i) {
        auto route = routingTable->getRoute(i);
        if (route->getSource() == this && route->getDestPrefix() == target && route->getPrefixLength() == 128) {
            routingTable->purgeDestCacheEntriesToNeighbour(target, radioInterface->getInterfaceId());
            routingTable->deleteRoute(route);
        }
    }
    if (add) {
        auto route = new Ipv6Route(target, 128, IRoute::MANET2);
        route->setSource(this);
        route->setInterface(radioInterface);
        route->setMetric(1);
        routingTable->addRoute(route);
    }
    EV_INFO << "Thread child route " << (add ? "added " : "removed ") << target << endl;
}

bool ThreadDiscovery::hasPath(uint16_t target) const
{
    if (target == locator && parentRole) return true;
    auto it = paths.find(target);
    return it != paths.end() && it->second.until > simTime();
}

std::optional<uint32_t> ThreadDiscovery::childAge(const Ipv6Address& target) const
{
    for (const auto& entry : children)
        if (entry.second.reachable && entry.second.until > simTime() && endpointAddress(entry.second.endpoint) == target)
            return uint32_t((simTime() - entry.second.contact).dbl());
    return std::nullopt;
}

void ThreadDiscovery::recordRouting()
{
    recordScalar("linksAccepted", acceptedLinks);
    recordScalar("advertisements", advertisements);
    if (formPartitions) {
        // An unattached child does not belong to the default wire partition.
        bool member = parentRole || phase == ATTACHED;
        recordScalar("partitionId", member ? partition : 0);
        recordScalar("leaderId", member ? leader : 0);
        recordScalar("partitionChanges", partitionChanges);
    }
    auto route = paths.find(leader * 1024);
    recordScalar("routeToLeader", route != paths.end() && route->second.until > simTime() ? route->second.next : 0);
    recordScalar("networkDataVersion", dataVersion);
    recordScalar("stableDataVersion", stableVersion);
    recordScalar("routedDeliveries", delivered);
}

} // namespace inet::thread
