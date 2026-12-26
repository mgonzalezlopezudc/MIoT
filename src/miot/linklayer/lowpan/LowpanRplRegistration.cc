// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/linklayer/lowpan/LowpanIpv6NeighbourDiscovery.h"
#include "miot/linklayer/lowpan/LowpanRegistrationAuthority.h"
#include "miot/routing/rpl/Rpl.h"

namespace inet::lowpan {

void LowpanIpv6NeighbourDiscovery::completeRegistration(const RegistrationKey& key, const Registration& requested,
        const Ipv6NdOption& aro, int status, const Ipv6Address& routerAddress)
{
    if (!rplRegistration || key.second.isLinkLocal() || !requested.info.tidKnown || !requested.info.reachability) {
        sendRegistrationAdvertisement(key, requested, aro, status, routerAddress);
        return;
    }
    // RFC 9010 section 8.2. The address and the route have separate outcomes.
    // Wait for the DAO result before replying, even if address validation succeeded.
    if (!status) {
        auto pending = pendingLeaves.find(key);
        if (pending != pendingLeaves.end() && pending->second.info.sameTransaction(requested.info) &&
                pending->second.lifetimeMinutes == requested.lifetimeMinutes)
            return;
        auto rpl = check_and_cast<rpl::Rpl *>(getParentModule()->getSubmodule("rpl"));
        if (rpl->registerLeaf(key.second, requested.info.rovr, requested.info.tid, requested.lifetimeMinutes,
                requested.proxyRefresh)) {
            pendingLeaves[key] = requested;
            return;
        }
    }
    auto response = requested;
    response.info.reachability = false;
    sendRegistrationAdvertisement(key, response, aro, status, routerAddress);
}

void LowpanIpv6NeighbourDiscovery::leafResult(const Ipv6Address& target, uint8_t tid, uint8_t rplStatus, bool cleanup)
{
    Enter_Method("leafResult");
    expireRegistrations();
    if (cleanup) {
        for (auto it = registrations.begin(); it != registrations.end(); ++it) {
            if (it->first.second != target || it->second.info.tid != tid) continue;
            auto key = it->first;
            auto previous = it->second;
            protectRemoval(key, previous, true);
            scheduleRegistrationExpiry();
            break;
        }
        // Keep the transaction until its own ACK or timeout. A stale ACK cannot
        // restore a removed binding or change a newer registration.
        return;
    }
    for (auto it = pendingLeaves.begin(); it != pendingLeaves.end(); ++it) {
        if (it->first.second != target || it->second.info.tid != tid) continue;
        auto key = it->first;
        auto response = it->second;
        pendingLeaves.erase(it);
        auto current = registrations.find(key);
        auto interface = ift->getInterfaceById(key.first);
        if (!interface || !interface->isUp() || interface->getId() != response.interfaceModuleId || !response.domain)
            return;
        if (response.lifetimeMinutes && (current == registrations.end() ||
                !current->second.info.sameTransaction(response.info))) return;
        if (!response.lifetimeMinutes && current != registrations.end()) return;
        int status = (rplStatus & 0x40) ? rplStatus & 0x3f : 0;
        response.info.reachability = !(rplStatus & 0x80);
        if (status && current != registrations.end()) protectRemoval(key, response);
        std::unique_ptr<Ipv6NdOption> option(response.info.makeOption(status, response.lifetimeMinutes, true));
        sendRegistrationAdvertisement(key, response, *option, status, response.replySource);
        scheduleRegistrationExpiry();
        return;
    }
}

uint8_t LowpanIpv6NeighbourDiscovery::proxyLeaf(const Ipv6Address& target, const std::vector<uint8_t>& rovr,
        uint8_t tid, int lifetimeMinutes)
{
    Enter_Method("proxyLeaf");
    // Root and 6LBR share an authority in this profile. Use one stable proxy
    // location so duplicate and stale transaction checks also cover refreshes.
    if (!registrationAuthority || !extendedRegistration || lifetimeMinutes < 0 || lifetimeMinutes > 65535)
        return 2;
    LowpanRegistrationAuthority::Location entry;
    entry.info.tidKnown = true;
    entry.info.tid = tid;
    entry.info.rovr = rovr;
    entry.lifetimeMinutes = lifetimeMinutes;
    entry.validUntil = 60 * lifetimeMinutes > (SIMTIME_MAX - simTime()).inUnit(SIMTIME_S) ?
            SIMTIME_MAX : simTime() + SimTime(60 * lifetimeMinutes, SIMTIME_S);
    LowpanRegistrationAuthority::LocationKey location{-1, Ipv6Address()};
    int status = registrationAuthority->checkExtended(target, entry.info, location, lifetimeMinutes == 0);
    if (!status) {
        registrationAuthority->commitExtended(target, entry.info, location, entry);
        registrationAuthority->publishEntryCount();
    }
    return status;
}

} // namespace inet::lowpan
