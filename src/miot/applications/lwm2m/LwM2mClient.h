// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __MIOT_LWM2MCLIENT_H
#define __MIOT_LWM2MCLIENT_H

#include "LwM2mEndpoint.h"

namespace inet::lwm2m {

class LwM2mClient : public LwM2mEndpoint
{
  protected:
    struct Observation {
        Header request;
        simtime_t last;
        std::string reported;
        bool pending = false;
        int sequence = 0;
    };
    struct DelayedRead {
        Header request;
        Bytes payload;
        int format;
    };
    enum Action { REGISTER, UPDATE, DEREGISTER, BOOTSTRAP };
    const simtime_t never = SimTime::getMaxTime();
    Peer management, bootstrap;
    std::string endpoint, location, advertisedLinks;
    Records objects, staged;
    struct Reporting {
        std::map<std::string, Query> attributes;
        std::map<std::string, Observation> observers;
        int setting(std::string path, const std::string& name, int fallback = -1) const;
    };
    Reporting primary, secondary;
    Peer observerPeer;
    std::string observerLocation;
    uint64_t observerRegistration = 0;
    simtime_t observerRefresh = never, observerExpiry = never;
    void registerObserver();
    std::multimap<simtime_t, DelayedRead> delayed;
    std::multimap<simtime_t, int> samples;
    Action action = REGISTER;
    uint64_t registrationId = 0, firmwareId = 0;
    int advertisedLifetime = 0;
    simtime_t refresh = never, expiry = never, sleep = never, wake = never;
    simtime_t sendReport = never, deregister = never, install = never, bootstrapTimeout = never;
    bool started = false, offline = false, provisioned = false;
    long executionCount = 0, notificationCount = 0, registrations = 0;
    bool registered() const { return !location.empty() && expiry != never && expiry > simTime(); }
    int lifetime() const { return number(objects.at("/1/0/1").value); }
    std::string links() const;
    void configureObjects();
    void change(const std::string& path, const std::string& value);
    void manage(const Peer& peer, Header req, const Bytes& payload);
    void read(const Peer& peer, Header req, const std::string& path);
    void writeAttributes(const Peer& peer, Header req, const std::string& path, const Query& query);
    void write(Header req, const std::string& path, const Bytes& payload);
    void provision(Header req, const Bytes& payload);
    void firmwareState(int state, int result);
    void download(const std::string& uri);
    void completeDownload(const Bytes& data);
    void receivePackage(Header req, const Bytes& payload);
    Bytes package;
    simtime_t uploadExpiry = never;
    void report(const Peer& peer, Reporting& state);
    void scheduleRegistration(Action next, simtime_t when);
    void requestRegistration();
    void clearRegistration();
    void initializeScript();
    void advance() override;
    void onEndpointStart() override;
    void onEndpointStop() override;
    void onEndpointCrash() override;
    void onDtlsSessionClosed(uint64_t sessionId, const char *reason) override;
    void onCoapTransmission(const Peer& peer, uint64_t requestId) override;
    void socketDataArrived(UdpSocket *socket, Packet *packet) override;
    void dataArrived(dtls::IDtls::AssociationId id, Packet *packet) override;
    void handleInboundRequest(const Peer& peer, bool multicast, const Header& header, const Bytes& payload) override;
    void onRequestCompleted(uint64_t id, const Peer& peer, const Header& header, const Bytes& payload) override;
    void onRequestFailed(uint64_t id, const char *reason, uint8_t code) override;
    void finish() override;
};

} // namespace inet::lwm2m

#endif
