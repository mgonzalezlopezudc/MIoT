// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef MIOT_TESTS_MQTTSN_ROUTINGCHECKS_H
#define MIOT_TESTS_MQTTSN_ROUTINGCHECKS_H

#include "MqttSnPacketChecks.h"
#include "miot/applications/mqtt/MqttPacket_m.h"

namespace inet::mqttsntest {
using namespace protocoltest;

struct Publication {
    std::string topic;
    std::vector<uint8_t> payload;
    int qos;
    bool uplink;
    // Copies of this expectation track the same three successive PUBLISH receipts.
    std::shared_ptr<int> receipts = std::make_shared<int>(0);
};

// In these fixtures the uplink finishes before the observer publishes at 1 s.
// The two MQTT hops may overlap. Check each hop independently, including both
// ends of every acknowledgment, without prescribing the broker's forwarding order.
inline void mqttHop(ProtocolTest& test, const char *sender, const char *receiver, Publication publication, int hop)
{
    auto identifier = std::make_shared<int>();
    auto stage = std::make_shared<int>();
    int next = 0;
    auto frame = [&](const char *app, const char *signal, int type) {
        auto pattern = on(app).signal(signal).filterEvent([=](const MatchContext& c) {
            auto p = dynamicPtrCast<const mqtt::MqttPacket>(c.event.packet->peekAtFront<Chunk>());
            return p && p->getType() == type && (c.event.time < SimTime(1)) == publication.uplink;
        }).within(2.5);
        // An assertion selects only the first match. Count all matches separately.
        test.meanwhile(exactlyTimes(1, pattern));
        int expected = next++;
        test.meanwhile(exactlyTimes(1, pattern.assertEvent([=](const MatchContext& c) {
            if (*stage != expected)
                return false;
            auto p = c.event.packet->peekAtFront<mqtt::MqttPacket>();
            if (expected == 0)
                *identifier = p->getPacketIdentifier();
            if (p->getPacketIdentifier() != *identifier)
                return false;
            if (type == mqtt::PUBLISH) {
                if (*publication.receipts != hop - 1)
                    return false;
                if (p->getDuplicate() || p->getQos() != publication.qos || p->getTopic() != publication.topic ||
                        (publication.qos == 0 ? *identifier != 0 : *identifier <= 0) ||
                        p->getPayloadArraySize() != publication.payload.size())
                    return false;
                for (size_t i = 0; i < publication.payload.size(); ++i)
                    if (p->getPayload(i) != publication.payload[i])
                        return false;
                if (expected == 1)
                    ++*publication.receipts;
            }
            ++*stage;
            return true;
        })));
    };
    auto transfer = [&](const char *from, const char *to, int type) {
        frame(from, "packetSentToLower", type);
        frame(to, "packetReceivedFromLower", type);
    };
    transfer(sender, receiver, mqtt::PUBLISH);
    if (publication.qos == 1)
        transfer(receiver, sender, mqtt::PUBACK);
    if (publication.qos == 2) {
        transfer(receiver, sender, mqtt::PUBREC);
        transfer(sender, receiver, mqtt::PUBREL);
        transfer(receiver, sender, mqtt::PUBCOMP);
    }
}

inline ProtocolTest routing(const char *name, int qos)
{
    const char *sensor = "sensor.app[0]";
    const char *gateway = "gateway.app[0]";
    const char *broker = "broker.app[0]";
    const char *observer = "observer.app[0]";
    Publication up{"to/broker", {0, 255, 65}, qos, true};
    Publication down{"from/broker", {66, 0, 255}, qos, false};
    ProtocolTest test(name);
    mqttHop(test, gateway, broker, up, 2);
    mqttHop(test, broker, observer, up, 3);
    mqttHop(test, observer, broker, down, 1);
    mqttHop(test, broker, gateway, down, 2);

    // Every role sends and receives one exchange's worth of MQTT frames per
    // adjacent link across the two directions. Count unexpected reply types too.
    int frames = qos == 2 ? 4 : qos + 1;
    for (auto signal : {"packetSentToLower", "packetReceivedFromLower"}) {
        for (auto app : {gateway, broker, observer})
            test.meanwhile(exactlyTimes(app == broker ? 2 * frames : frames, on(app).signal(signal).filterEvent([](const MatchContext& c) {
                auto p = dynamicPtrCast<const mqtt::MqttPacket>(c.event.packet->peekAtFront<Chunk>());
                return p && p->getType() >= mqtt::PUBLISH && p->getType() <= mqtt::PUBCOMP;
            }).within(2.5)));
        for (auto app : {sensor, gateway})
            test.meanwhile(exactlyTimes(frames + 2, on(app).signal(signal).filterEvent([](const MatchContext& c) {
                if (dynamicPtrCast<const mqtt::MqttPacket>(c.event.packet->peekAtFront<Chunk>()))
                    return false;
                auto bytes = c.event.packet->peekDataAsBytes();
                int type = bytes->getBytes().at(1);
                return type >= 10 && type <= 16;
            }).within(2.5)));
    }
    auto delivery = [&](const char *app, Publication p) {
        auto pattern = on(app).signal("packetSentToUpper").within(2.5);
        test.meanwhile(exactlyTimes(1, pattern));
        test.meanwhile(exactlyTimes(1, pattern.assertEvent(datagram(p.payload)).assertEvent([=](const MatchContext&) {
            return *p.receipts == 3;
        })));
    };
    delivery(observer, up);
    delivery(sensor, down);
    test.once(on(sensor).signal("sessionStateChanged").filterValue(2).within(0.5));

    // The scenario fixes the two normal-topic bindings and identifier allocation.
    // Check the whole datagram on both sides, skipping the gateway's MQTT traffic.
    auto transfer = [&](const char *from, const char *to, std::vector<uint8_t> bytes, const Publication *publication = nullptr) {
        auto sn = [](const MatchContext& c) {
            return !dynamicPtrCast<const mqtt::MqttPacket>(c.event.packet->peekAtFront<Chunk>());
        };
        auto sent = sentBy(from, bytes).filterEvent(sn).within(0.8);
        auto received = receivedBy(to, bytes).filterEvent(sn).within(0.05);
        if (publication) {
            auto receipts = publication->receipts;
            int prior = publication->uplink ? 0 : 2;
            sent.assertEvent([=](const MatchContext&) { return *receipts == prior; });
            received.assertEvent([=](const MatchContext&) {
                ++*receipts;
                return true;
            });
        }
        test.once(sent);
        test.once(received.assertEvent([](const MatchContext& c) { return c.event.time < SimTime(2500, SIMTIME_MS); }));
    };
    auto publish = [&](const char *from, const char *to, Publication p, uint8_t topic, uint8_t id) {
        uint8_t message = qos == 0 ? 0 : id;
        transfer(from, to, {10, 12, uint8_t(qos << 5), 0, topic, 0, message, p.payload[0], p.payload[1], p.payload[2]}, &p);
        if (qos == 1)
            transfer(to, from, {7, 13, 0, topic, 0, message, 0});
        if (qos == 2) {
            transfer(to, from, {4, 15, 0, message});
            transfer(from, to, {4, 16, 0, message});
            transfer(to, from, {4, 14, 0, message});
        }
    };
    transfer(sensor, gateway, {11, 18, uint8_t(qos << 5), 0, 1, 'f', 'r', 'o', 'm', '/', '+'});
    transfer(gateway, sensor, {8, 19, uint8_t(qos << 5), 0, 0, 0, 1, 0});
    transfer(sensor, gateway, {15, 10, 0, 0, 0, 2, 't', 'o', '/', 'b', 'r', 'o', 'k', 'e', 'r'});
    transfer(gateway, sensor, {7, 11, 0, 1, 0, 2, 0});
    publish(sensor, gateway, up, 1, 3);
    transfer(gateway, sensor, {17, 10, 0, 2, 0, 1, 'f', 'r', 'o', 'm', '/', 'b', 'r', 'o', 'k', 'e', 'r'});
    transfer(sensor, gateway, {7, 11, 0, 2, 0, 1, 0});
    publish(gateway, sensor, down, 2, 2);
    return test;
}

} // namespace inet::mqttsntest
#endif
