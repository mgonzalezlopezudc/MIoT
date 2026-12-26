// SPDX-License-Identifier: LGPL-3.0-or-later
import inet.common.INETDefs;
import inet.common.packet.chunk.Chunk;

namespace inet::mqtt;

enum MqttPacketType
{
    CONNECT = 1;
    CONNACK = 2;
    PUBLISH = 3;
    PUBACK = 4;
    PUBREC = 5;
    PUBREL = 6;
    PUBCOMP = 7;
    SUBSCRIBE = 8;
    SUBACK = 9;
    UNSUBSCRIBE = 10;
    UNSUBACK = 11;
    PINGREQ = 12;
    PINGRESP = 13;
    DISCONNECT = 14;
    AUTH = 15;
}

// The identifier determines the wire type. Keep repeated properties in wire order.
class MqttProperty
{
    int id;
    bool will = false;
    uint32_t number = 0;
    string name;
    string value;
    uint8_t bytes[];
}

// One complete control packet. Local publication metadata is never serialized.
class MqttPacket extends FieldsChunk
{
    int type @enum(MqttPacketType) = PINGREQ;
    bool duplicate = false;
    int qos = 0;
    bool retain = false;
    int packetIdentifier = 0;
    string protocolName = "MQTT";
    int protocolLevel = 4;
    string clientIdentifier;
    bool cleanSession = true; // Clean Start at level 5
    MqttProperty properties[];
    simtime_t expiresAt @packetData(false) = -1;
    simtime_t receivedAt @packetData(false) = -1;
    string sharedFilter @packetData(false);
    string publisherId @packetData(false);
    int keepAlive = 0; // seconds, unsigned 16-bit wire value
    bool will = false;
    int willQos = 0;
    bool willRetain = false;
    string willTopic;
    uint8_t willPayload[];
    bool userNamePresent = false;
    string userName;
    bool passwordPresent = false;
    uint8_t password[];
    bool sessionPresent = false;
    int returnCode = 0;
    string topic;
    uint8_t payload[];
    string filters[];
    int results[]; // requested QoS in SUBSCRIBE, return codes in SUBACK
}
