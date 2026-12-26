// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef __MIOT_LWM2MSERVER_H
#define __MIOT_LWM2MSERVER_H

#include "LwM2mEndpoint.h"

namespace inet::lwm2m {

class LwM2mServer : public LwM2mEndpoint
{
  protected:
    struct Command {
        uint64_t id;
        simtime_t due;
        uint8_t method;
        std::string uri;
        Bytes body;
        int format;
        int accept;
        int observe;
        size_t offset = 0;
    };
    struct Observation {
        Bytes token;
        int sequence;
        simtime_t received;
    };
    struct Registration {
        std::string endpoint;
        Peer peer;
        int lifetime = 0;
        simtime_t expires;
        simtime_t lastContact;
        bool queueMode = false;
        std::set<std::string> instances;
        std::deque<Command> future, queued;
        std::map<std::string, Observation> observers;
        uint64_t pending = 0;
        Command active{};
        Bytes token;
        simtime_t sent;
    };
    std::map<std::string, Registration> registrations;
    std::set<std::string> knownEndpoints;
    uint64_t nextGeneration = 1, nextOperation = 1;
    long expired = 0, discarded = 0, completed = 0, failed = 0, notifications = 0, reports = 0;
    void configure(Registration& reg);
    void dispatch(Registration& reg);
    void retire(const std::string& location);
    void expire();
    void contact(Registration& reg);
    void advance() override;
    void onEndpointStart() override;
    void onCoapTransmission(const Peer& peer, uint64_t requestId) override;
    void onEndpointStop() override;
    void onEndpointCrash() override;
    void onDtlsSessionClosed(uint64_t sessionId, const char *reason) override;
    void handleInboundRequest(const Peer& peer, bool multicast, const Header& header, const Bytes& payload) override;
    bool handleUnsolicitedResponse(const Peer& peer, bool multicast, const Header& header, const Bytes& payload) override;
    void onRequestCompleted(uint64_t id, const Peer& peer, const Header& header, const Bytes& payload) override;
    void onRequestFailed(uint64_t id, const char *reason, uint8_t code) override;
    void finish() override;
};

} // namespace inet::lwm2m

#endif
