// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef MIOT_TESTS_MQTTSN_SUBACKCHECKS_H
#define MIOT_TESTS_MQTTSN_SUBACKCHECKS_H

#include "MqttSnPacketChecks.h"
#include "../mqtt/MqttScriptedPeer.h"
#include "inet/transportlayer/tcp_common/TcpHeader.h"

namespace inet::mqttsntest {
using namespace protocoltest;

inline ProtocolTest subscriptionResult(const char *name, uint8_t requested, std::vector<uint8_t> reply,
                                       std::vector<uint8_t> expected)
{
    const char *sensor = "sensor.app[0]";
    const char *gateway = "gateway.app[0]";
    const char *broker = "broker.app[0]";
    ProtocolTest test(name);
    test.act(action().at(0).run<mqtttest::MqttScriptedPeer>(broker, [=](auto& app) {
        app.socket().bind(1883);
        app.socket().listen();
        app.closeOnPeerClose = true;
        app.responder = [=](auto& peer, auto& socket, const auto& p) {
            if (p->getType() == mqtt::CONNECT)
                peer.sendBytes(socket, {0x20, 2, 0, 0});
            else if (p->getType() == mqtt::SUBSCRIBE)
                peer.sendBytes(socket, reply);
        };
    }));
    auto subscription = [=](const MatchContext& c) {
        auto p = c.event.packet->peekAtFront<mqtt::MqttPacket>();
        return p->getType() == mqtt::SUBSCRIBE && p->getPacketIdentifier() == 1 &&
               p->getFiltersArraySize() == 1 && std::string(p->getFilters(0)) == "data/#" &&
               p->getResultsArraySize() == 1 && p->getResults(0) == requested;
    };
    test.meanwhile(exactlyTimes(2, on(sensor).signal("packetReceivedFromLower").within(0.9)));
    test.meanwhile(exactlyTimes(1, on(broker).signal("packetReceivedFromLower").filterEvent(subscription).within(0.9)));
    test.once(receivedBy(sensor, {3, 5, 0}).within(0.25));
    std::vector<uint8_t> request{11, 18, uint8_t(requested << 5), 0, 1, 'd', 'a', 't', 'a', '/', '#'};
    test.once(sentBy(sensor, request).within(0.05));
    test.once(receivedBy(gateway, request).within(0.05));
    test.once(on(gateway).signal("packetSentToLower").assertEvent(subscription).within(0.05));
    test.once(on(broker).signal("packetReceivedFromLower").assertEvent(subscription).within(0.05));
    // A malformed SUBACK can be rejected before the gateway emits a decoded packet.
    test.once(on("broker.tcp").signal("packetSentToLower").filterEvent([](const MatchContext& c) {
        auto p = c.event.packet;
        return p->getDataLength() > p->peekAtFront<tcp::TcpHeader>()->getHeaderLength();
    }).assertEvent([=](const MatchContext& c) {
        auto p = c.event.packet;
        auto h = p->peekAtFront<tcp::TcpHeader>();
        return h->getSrcPort() == 1883 && p->peekDataAt<BytesChunk>(h->getHeaderLength())->getBytes() == reply;
    }).within(0.05));
    test.once(sentBy(gateway, expected).filterEvent([](const MatchContext& c) {
        return c.event.protocolName == "mqttsn";
    }).within(0.1));
    test.once(receivedBy(sensor, expected).within(0.05));
    return test;
}

} // namespace inet::mqttsntest
#endif
