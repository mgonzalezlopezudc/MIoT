// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/applications/mqtt/MqttConnection.h"

#include "miot/applications/mqtt/MqttProperties.h"
#include "inet/common/packet/chunk/BytesChunk.h"

namespace inet::mqtt {

void MqttConnection::advertise(MqttPacket& packet, cModule& owner)
{
    auto receive = owner.par("receiveMaximum").intValue();
    auto size = owner.par("maximumPacketSize").intValue();
    auto aliases = owner.par("topicAliasMaximum").intValue();
    if (receive < 1 || receive > 65535 || size < 1 || size > UINT32_MAX || aliases < 0 || aliases > 65535)
        throw cRuntimeError("Invalid MQTT 5 receive limits");
    if (receive != 65535) addProperty(packet, RECEIVE_MAXIMUM, receive);
    if (size < 268435460) addProperty(packet, MAXIMUM_PACKET_SIZE, size);
    if (aliases) addProperty(packet, TOPIC_ALIAS_MAXIMUM, aliases);
}

void MqttConnection::negotiate(const MqttPacket& packet)
{
    initialQuota = sendQuota = number(packet, RECEIVE_MAXIMUM, 65535);
    maximumSize = number(packet, MAXIMUM_PACKET_SIZE, 268435460);
    aliasLimit = number(packet, TOPIC_ALIAS_MAXIMUM);
    maximumQos = number(packet, MAXIMUM_QOS, 2);
    retainAvailable = number(packet, RETAIN_AVAILABLE, 1);
    wildcardAvailable = number(packet, WILDCARDS_AVAILABLE, 1);
    sharedAvailable = number(packet, SHARED_AVAILABLE, 1);
    subscriptionIdsAvailable = number(packet, SUBSCRIPTION_IDS_AVAILABLE, 1);
}

void MqttConnection::countReceived(const MqttPacket& packet, int limit)
{
    // QoS 1 is acknowledged in the same event. QoS 2 keeps its slot until PUBCOMP.
    if (packet.getQos() && !receivedQos2.count(packet.getPacketIdentifier()) && receivedQos2.size() >= size_t(limit))
        throw MqttProtocolError(0x93, "Receive Maximum exceeded");
    if (packet.getQos() == 2) receivedQos2.insert(packet.getPacketIdentifier());
}

void MqttConnection::resolveAlias(MqttPacket& packet, int localLimit)
{
    int alias = number(packet, TOPIC_ALIAS);
    if (!alias) return;
    if (alias > localLimit) throw MqttProtocolError(0x94, "Topic Alias out of range");
    if (*packet.getTopic()) incomingAliases[alias] = packet.getTopic();
    else if (incomingAliases.count(alias)) packet.setTopic(incomingAliases.at(alias).c_str());
    else throw MqttProtocolError(0x82, "Unbound Topic Alias");
    for (size_t i = 0; i < packet.getPropertiesArraySize(); ++i)
        if (packet.getProperties(i).getId() == TOPIC_ALIAS) { packet.eraseProperties(i); break; }
}

// The session retains full topics. Only the per-connection copy is compressed.
bool MqttConnection::prepare(MqttPacket& packet)
{
    if (packet.getQos() > maximumQos || (packet.getRetain() && !retainAvailable))
        return false;
    packet.setProtocolLevel(level);
    if (level != 5) packet.setPropertiesArraySize(0);
    if (level == 5 && packet.getExpiresAt() >= SIMTIME_ZERO) {
        // Round remaining seconds down, even if the absolute deadline saturates.
        auto elapsed = simTime() - packet.getReceivedAt();
        auto seconds = elapsed.inUnit(SIMTIME_S);
        if (elapsed > SimTime(seconds, SIMTIME_S)) ++seconds;
        for (size_t i = 0; i < packet.getPropertiesArraySize(); ++i) {
            auto& field = packet.getPropertiesForUpdate(i);
            if (field.getId() == MESSAGE_EXPIRY)
                field.setNumber(seconds >= field.getNumber() ? 0 : field.getNumber() - seconds);
        }
    }
    std::string topic = packet.getTopic();
    if (aliasLimit && topic.size() > 3) {
        auto it = outgoingAliases.find(topic);
        if (it != outgoingAliases.end()) {
            addProperty(packet, TOPIC_ALIAS, it->second);
            packet.setTopic("");
        }
        else {
            bool full = outgoingAliases.size() == size_t(aliasLimit);
            int alias = full ? outgoingAliases.begin()->second : outgoingAliases.size() + 1;
            addProperty(packet, TOPIC_ALIAS, alias);
            if (MqttPacketSerializer::encode(packet).size() <= maximumSize) {
                if (full) outgoingAliases.erase(outgoingAliases.begin());
                outgoingAliases[topic] = alias;
            }
            else packet.eraseProperties(packet.getPropertiesArraySize() - 1);
        }
    }
    return MqttPacketSerializer::encode(packet).size() <= maximumSize;
}

Ptr<MqttPacket> MqttConnection::extract(ChunkQueue& queue, int level, size_t limit)
{
    if (queue.getLength() < B(2)) return nullptr;
    auto prefixLength = std::min(queue.getLength(), b(B(5)));
    auto prefix = queue.peek<BytesChunk>(prefixLength)->getBytes();
    auto length = MqttPacketSerializer::frameLength(prefix);
    if (level == 5 && length > limit) throw MqttProtocolError(0x95, "MQTT packet exceeds Maximum Packet Size");
    if (!length || queue.getLength() < B(length)) return nullptr;
    auto bytes = queue.peek<BytesChunk>(B(length))->getBytes();
    auto packet = MqttPacketSerializer::decode(bytes, level);
    queue.pop(B(length));
    return packet;
}

} // namespace inet::mqtt
