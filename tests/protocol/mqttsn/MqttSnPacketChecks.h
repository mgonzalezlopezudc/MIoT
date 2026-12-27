// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef MIOT_TESTS_MQTTSN_PACKETCHECKS_H
#define MIOT_TESTS_MQTTSN_PACKETCHECKS_H

#include "ProtocolTest.h"
#include "inet/common/packet/chunk/BytesChunk.h"

namespace inet::mqttsntest {

// Compare the complete MQTT-SN datagram, including its length and type.
// Use assertions so a later matching packet cannot hide a wrong first one.
inline protocoltest::MatchPredicate datagram(std::vector<uint8_t> expected)
{
    return [expected](const protocoltest::MatchContext& c) {
        return c.event.packet->peekDataAsBytes()->getBytes() == expected;
    };
}

inline protocoltest::EventPattern sentBy(const char *app, std::vector<uint8_t> bytes)
{
    return protocoltest::on(app).signal("packetSentToLower").assertEvent(datagram(bytes));
}

inline protocoltest::EventPattern receivedBy(const char *app, std::vector<uint8_t> bytes)
{
    return protocoltest::on(app).signal("packetReceivedFromLower").assertEvent(datagram(bytes));
}

} // namespace inet::mqttsntest
#endif
