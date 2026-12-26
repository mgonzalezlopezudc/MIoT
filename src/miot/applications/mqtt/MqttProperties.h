// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __MIOT_MQTTPROPERTIES_H
#define __MIOT_MQTTPROPERTIES_H
#include "miot/applications/mqtt/MqttPacket_m.h"

namespace inet::mqtt {
enum PropertyId {
    PAYLOAD_FORMAT = 1, MESSAGE_EXPIRY = 2, CONTENT_TYPE = 3, RESPONSE_TOPIC = 8, CORRELATION_DATA = 9,
    SUBSCRIPTION_ID = 11, SESSION_EXPIRY = 17, ASSIGNED_ID = 18, SERVER_KEEP_ALIVE = 19,
    AUTH_METHOD = 21, AUTH_DATA = 22, REQUEST_PROBLEM_INFO = 23, WILL_DELAY = 24,
    REQUEST_RESPONSE_INFO = 25, RESPONSE_INFO = 26, SERVER_REFERENCE = 28, REASON_STRING = 31,
    RECEIVE_MAXIMUM = 33, TOPIC_ALIAS_MAXIMUM = 34, TOPIC_ALIAS = 35, MAXIMUM_QOS = 36,
    RETAIN_AVAILABLE = 37, USER_PROPERTY = 38, MAXIMUM_PACKET_SIZE = 39,
    WILDCARDS_AVAILABLE = 40, SUBSCRIPTION_IDS_AVAILABLE = 41, SHARED_AVAILABLE = 42
};

inline const MqttProperty *property(const MqttPacket& p, int id, bool will = false)
{
    for (size_t i = 0; i < p.getPropertiesArraySize(); ++i)
        if (p.getProperties(i).getId() == id && p.getProperties(i).getWill() == will)
            return &p.getProperties(i);
    return nullptr;
}

inline uint32_t number(const MqttPacket& p, int id, uint32_t fallback = 0, bool will = false)
{
    auto field = property(p, id, will);
    return field ? field->getNumber() : fallback;
}

inline void addProperty(MqttPacket& p, int id, uint32_t value, bool will = false)
{
    MqttProperty field;
    field.setId(id);
    field.setNumber(value);
    field.setWill(will);
    p.appendProperties(field);
}

inline void addText(MqttPacket& p, int id, const char *value, const char *name = "")
{
    MqttProperty field;
    field.setId(id);
    field.setValue(value);
    field.setName(name);
    p.appendProperties(field);
}

inline std::vector<uint8_t> binaryProperty(const MqttPacket& p, int id)
{
    std::vector<uint8_t> result;
    if (auto field = property(p, id))
        for (size_t i = 0; i < field->getBytesArraySize(); ++i)
            result.push_back(field->getBytes(i));
    return result;
}

inline void addBinary(MqttPacket& p, int id, const std::vector<uint8_t>& bytes)
{
    MqttProperty field;
    field.setId(id);
    field.setBytesArraySize(bytes.size());
    for (size_t i = 0; i < bytes.size(); ++i) field.setBytes(i, bytes[i]);
    p.appendProperties(field);
}

inline bool sameMethod(const MqttPacket& p, const std::string& method)
{
    auto field = property(p, AUTH_METHOD);
    return field ? method == field->getValue() : method.empty();
}

inline simtime_t deadlineAfter(uint32_t seconds)
{
    // At picosecond resolution an unsigned four-byte lifetime can exceed the clock.
    return seconds > (SIMTIME_MAX - simTime()).inUnit(SIMTIME_S) ? SIMTIME_MAX : simTime() + SimTime(seconds, SIMTIME_S);
}
}
#endif
