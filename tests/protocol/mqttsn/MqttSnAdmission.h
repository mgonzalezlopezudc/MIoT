// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef MIOT_TESTS_MQTTSN_ADMISSION_H
#define MIOT_TESTS_MQTTSN_ADMISSION_H

#include "ProtocolTest.h"
#include "../mqtt/MqttScriptedPeer.h"
#include "miot/applications/mqttsn/MqttSnProtocol.h"
#include "miot/applications/mqtt/MqttProtocol.h"
#include "inet/common/ProtocolTag_m.h"

namespace inet::mqttsntest {

inline protocoltest::ProtocolTest admission(const char *name, int refusal, int reason)
{
    using namespace protocoltest;
    bool reject = getEnvir()->getConfigEx()->getActiveRunNumber() == 0;
    int brokerCode = reject ? refusal : 0;
    int sensorCode = reject ? reason : 0;
    auto sharedSocket = std::make_shared<int>(-1);
    auto brokerReply = [](int code) {
        return [code](const MatchContext& c) {
            auto p = c.event.packet->peekAtFront<mqtt::MqttPacket>();
            return c.event.packet->getTag<PacketProtocolTag>()->getProtocol() == &mqtt::mqttProtocol &&
                   p->getType() == mqtt::CONNACK && p->getReturnCode() == code;
        };
    };
    auto sensorReply = [sensorCode](const MatchContext& c) {
        auto p = c.event.packet->peekAtFront<mqttsn::MqttSnPacket>();
        return simTime() < SimTime(1) && p->getType() == 5 && p->getReturnCode() == sensorCode;
    };
    ProtocolTest test(name);
    test.act(action().at(0).run<mqtttest::MqttScriptedPeer>("broker.app[0]", [=](auto& app) {
        app.socket().bind(1883);
        app.socket().listen();
        app.responder = [=](auto& peer, auto& socket, const auto& request) {
            if (request->getType() != mqtt::CONNECT || request->getProtocolLevel() != 4)
                throw cRuntimeError("Expected MQTT 3.1.1 CONNECT");
            std::string id = request->getClientIdentifier();
            if (*sharedSocket == -1 && id == "gateway")
                *sharedSocket = socket.getSocketId();
            else if (*sharedSocket == -1 || id != "sensor" || socket.getSocketId() == *sharedSocket)
                throw cRuntimeError("Expected gateway then sensor on separate broker sockets");
            auto reply = makeShared<mqtt::MqttPacket>();
            reply->setType(mqtt::CONNACK);
            reply->setReturnCode(id == "sensor" ? brokerCode : 0);
            peer.sendMqtt(socket, reply);
        };
    }));
    // Bound the entire exchange. An extra early reply cannot be skipped by the ordered steps.
    test.meanwhile(exactlyTimes(2, on("broker.app[0]").signal("packetReceivedFromLower").within(1)));
    test.meanwhile(exactlyTimes(3, on("gateway.app[0]").signal("packetReceivedFromLower").within(1)));
    test.meanwhile(exactlyTimes(1, on("gateway.app[0]").signal("packetSentToLower").filterEvent([](const MatchContext& c) {
        return c.event.packet->getTag<PacketProtocolTag>()->getProtocol() == &mqttsn::mqttSnProtocol;
    }).within(1)));
    test.meanwhile(exactlyTimes(1, on("sensor.app[0]").signal("packetReceivedFromLower").within(1)));
    test.meanwhile(exactlyTimes(reject ? 0 : 1, on("sensor.app[0]").signal("sessionStateChanged").filterValue(2).within(1)));
    test.once(on("broker.app[0]").signal("packetReceivedFromLower").within(1));
    test.once(on("gateway.app[0]").signal("packetReceivedFromLower").assertEvent(brokerReply(0)).within(1));
    // MQTT-SN 1.2 §§5.4.4–5.4.5, 6.2. With Will clear, the direct response is CONNACK.
    test.once(on("gateway.app[0]").signal("packetReceivedFromLower").assertEvent([](const MatchContext& c) {
        auto p = c.event.packet->peekAtFront<mqttsn::MqttSnPacket>();
        return p->getType() == 4 && p->getProtocolId() == 1 && !(p->getFlags() & 0x08) &&
               std::string(p->getClientIdentifier()) == "sensor";
    }).within(1));
    test.once(on("broker.app[0]").signal("packetReceivedFromLower").within(1));
    test.once(on("gateway.app[0]").signal("packetReceivedFromLower").assertEvent(brokerReply(brokerCode)).within(1));
    test.once(on("gateway.app[0]").signal("packetSentToLower").assertEvent([=](const MatchContext& c) {
        return c.event.packet->getTag<PacketProtocolTag>()->getProtocol() == &mqttsn::mqttSnProtocol && sensorReply(c);
    }).within(1));
    test.once(on("sensor.app[0]").signal("packetReceivedFromLower").assertEvent(sensorReply).within(1));
    return test;
}

} // namespace inet::mqttsntest
#endif
