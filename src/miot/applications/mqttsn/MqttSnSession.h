// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __INET_MQTTSNSESSION_H
#define __INET_MQTTSNSESSION_H

#include <deque>
#include <map>
#include <set>
#include "miot/applications/mqttsn/MqttSnProtocol.h"

namespace inet::mqttsn {

struct INET_API MqttSnTransaction
{
    Ptr<const MqttSnPacket> packet;
    simtime_t deadline = SIMTIME_ZERO;
    int retries = 0;
};

// A name may have several IDs. The lowest ID wins, as in an ordered ID scan.
class INET_API MqttSnTopics
{
    std::map<int, std::string> entries;
    std::set<std::pair<std::string, int>> byName;

  public:
    void set(int id, const std::string& name);
    // Keep indexed assignments synchronized without exposing a mutable string.
    class Reference {
        MqttSnTopics& owner;
        int id;
      public:
        Reference(MqttSnTopics& owner, int id) : owner(owner), id(id) {}
        Reference& operator=(const std::string& name) { owner.set(id, name); return *this; }
        Reference& operator=(const Reference& other) { return *this = static_cast<const std::string&>(other); }
        operator const std::string&() const { return owner.entries.at(id); }
    };

    Reference operator[](int id) {
        if (!entries.count(id)) set(id, {});
        return Reference(*this, id);
    }
    const std::string& at(int id) const { return entries.at(id); }
    size_t size() const { return entries.size(); }
    size_t count(int id) const { return entries.count(id); }
    void erase(int id);
    void clear();
    int findName(const std::string& name) const;
    std::string resolve(int id) const;
};

// No scheduled event or socket lives in a session. Their module owns that lifetime.
struct INET_API MqttSnSession
{
    MqttSnTopics topics;
    std::map<int, std::string> predefinedTopics;
    std::map<std::string, int> subscriptions;
    std::set<std::string> excludedTopics;
    std::set<int> inboundQos2;
    std::map<int, int> qosZeroTopics; // Latest representation sent with each feedback TopicId.
    std::map<int, MqttSnTransaction> transactions;
    std::map<int, std::pair<Ptr<const MqttSnPacket>, Ptr<const MqttSnPacket>>> replies;
    std::deque<Ptr<MqttSnPacket>> publications;
    int nextMessageId = 1;
    int nextTopicId = 1;
    simtime_t publishAfter = SIMTIME_ZERO;

    int allocateMessageId();
    int allocateTopic(const std::string& name);
    int findTopic(const std::string& name) const;
    std::string resolveTopic(const MqttSnPacket& packet) const;
    void clearExchanges();
    static bool sameRequest(const MqttSnPacket& first, const MqttSnPacket& second);
    static Ptr<MqttSnPacket> makePacket(int type, int messageId = 0);
    static std::vector<uint8_t> payload(const MqttSnPacket& packet);
    static void setPayload(const Ptr<MqttSnPacket>& packet, const std::vector<uint8_t>& bytes);
    static std::vector<uint8_t> parseHex(const char *text);
    static void readPredefined(cXMLElement *configuration, std::map<int, std::string>& topics);
};

} // namespace inet::mqttsn
#endif
