// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __INET_MQTTCONNECTION_H
#define __INET_MQTTCONNECTION_H

#include <deque>
#include <set>
#include "miot/applications/mqtt/MqttPacketSerializer.h"
#include "inet/transportlayer/contract/tcp/TcpSocket.h"

namespace inet::mqtt {

class INET_API MqttProtocolError : public cRuntimeError
{
  public:
    int reason;
    MqttProtocolError(int code, const char *description) : cRuntimeError("%s", description), reason(code) {}
};

struct INET_API MqttConnection
{
    enum Phase { WAITING, ACTIVE, CLOSING };
    Phase phase = WAITING;
    std::string clientIdentifier;
    bool cleanSession = true;
    Ptr<const MqttPacket> will;
    simtime_t deadline = SIMTIME_ZERO;
    int keepAlive = 0;
    simtime_t lastSent = SIMTIME_ZERO;
    int maximumQos = 2;
    bool retainAvailable = true;
    bool wildcardAvailable = true;
    bool sharedAvailable = true;
    bool subscriptionIdsAvailable = true;

    Ptr<MqttPacket> pendingConnect;
    bool authenticated = false;
    int level = 4;
    int sendQuota = 65535;
    int initialQuota = 65535;
    uint32_t maximumSize = 268435460;
    int aliasLimit = 0;
    std::map<int, std::string> incomingAliases;
    std::map<std::string, int> outgoingAliases;
    std::deque<int> replay;
    std::set<int> receivedQos2; // counted on this connection, distinct from session duplicate state
    void countReceived(const MqttPacket& packet, int limit);
    uint32_t sessionExpiry = 0;
    uint32_t willDelay = 0;

    static void advertise(MqttPacket& packet, cModule& owner);
    void negotiate(const MqttPacket& packet);
    void resolveAlias(MqttPacket& packet, int localLimit);
    bool prepare(MqttPacket& packet);
    static Ptr<MqttPacket> extract(ChunkQueue& queue, int level = 4, size_t limit = 268435460);
};

} // namespace inet::mqtt
#endif
