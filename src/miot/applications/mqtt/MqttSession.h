// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __INET_MQTTSESSION_H
#define __INET_MQTTSESSION_H
#include <set>
#include <deque>
#include "miot/applications/mqtt/MqttPacket_m.h"
namespace inet::mqtt {
struct MqttConnection;
struct INET_API MqttSession
{
    std::map<std::string, int> subscriptions;
    std::set<int> allocatedIdentifiers;
    int nextIdentifier = 1;
    std::deque<Ptr<const MqttPacket>> pendingPublications;
    std::map<int, Ptr<const MqttPacket>> outgoing;
    std::deque<int> outgoingOrder;
    std::set<int> incomingQos2;
    int level = 4;
    simtime_t expiresAt = SIMTIME_MAX;
    simtime_t willAt = SIMTIME_MAX;
    Ptr<const MqttPacket> pendingWill;
    std::map<std::string, uint32_t> subscriptionIds;

    int allocateIdentifier();
    std::vector<Ptr<MqttPacket>> drain(MqttConnection& connection, bool resume = false);
    void releaseIdentifier(int identifier);
    void enqueue(const Ptr<const MqttPacket>& publication);
    std::vector<Ptr<MqttPacket>> flush();
    std::vector<Ptr<MqttPacket>> retry() const;
    Ptr<MqttPacket> acknowledge(const Ptr<const MqttPacket>& packet);
    bool acceptPublication(const Ptr<const MqttPacket>& packet);
    void clearExchanges();
};
}
#endif
