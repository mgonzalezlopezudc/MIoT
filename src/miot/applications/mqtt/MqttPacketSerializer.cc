// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/applications/mqtt/MqttPacketSerializer.h"

#include "miot/applications/mqtt/MqttProperties.h"
#include "miot/applications/mqtt/MqttTopicFilter.h"
#include "inet/common/packet/serializer/ChunkSerializerRegistry.h"

namespace inet::mqtt {

Register_Serializer(MqttPacket, MqttPacketSerializer);

namespace {
void require(bool condition, const char *reason)
{
    if (!condition)
        throw cRuntimeError("Malformed MQTT packet: %s", reason);
}

struct Writer {
    std::vector<uint8_t> data;
    void byte(unsigned value) { require(value <= 255, "byte overflow"); data.push_back(value); }
    void word(unsigned value) { require(value <= 65535, "word overflow"); byte(value >> 8); byte(value & 255); }
    void variable(uint32_t value) {
        require(value <= 268435455, "Variable Byte Integer overflow");
        do {
            byte((value & 127) | (value > 127 ? 128 : 0));
            value >>= 7;
        } while (value);
    }
    void binary(const std::vector<uint8_t>& value) {
        require(value.size() <= 65535, "binary field exceeds two-byte length");
        word(value.size());
        data.insert(data.end(), value.begin(), value.end());
    }
    void text(const std::string& value) {
        require(MqttPacketSerializer::isValidUtf8(value), "invalid UTF-8");
        binary(std::vector<uint8_t>(value.begin(), value.end()));
    }
};

struct Reader {
    const std::vector<uint8_t>& data;
    size_t position = 0;
    unsigned byte() { require(position < data.size(), "truncated field"); return data[position++]; }
    unsigned word() { unsigned high = byte(); return (high << 8) | byte(); }
    uint32_t variable() {
        uint32_t result = 0;
        for (int shift = 0; shift < 28; shift += 7) {
            unsigned part = byte();
            result |= (part & 127) << shift;
            if (!(part & 128)) {
                require(!shift || part, "non-minimal Variable Byte Integer");
                return result;
            }
        }
        throw cRuntimeError("Invalid MQTT Variable Byte Integer");
    }
    unsigned binaryLength() {
        auto length = word();
        require(length <= data.size() - position, "truncated binary field");
        return length;
    }
    std::vector<uint8_t> binary() {
        auto length = binaryLength();
        std::vector<uint8_t> value(data.begin() + position, data.begin() + position + length);
        position += length;
        return value;
    }
    std::string text() {
        auto length = binaryLength();
        std::string text(data.begin() + position, data.begin() + position + length);
        position += length;
        require(MqttPacketSerializer::isValidUtf8(text), "invalid UTF-8");
        return text;
    }
};

enum WireType { FLAG, WORD, DWORD, VARIABLE, TEXT, BINARY, PAIR };

// OASIS MQTT 5.0 section 2.2.2. Will properties have a separate length and scope.
// OASIS MQTT 5.0 section 2.4, table 2-6. Check each element of a reason list.
bool validReason(int type, int code)
{
    if (!code) return true;
    auto oneOf = [code](std::initializer_list<int> values) {
        return std::find(values.begin(), values.end(), code) != values.end();
    };
    switch (type) {
        case CONNACK:
            return oneOf({0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89, 0x8a, 0x8c,
                          0x90, 0x95, 0x97, 0x99, 0x9a, 0x9b, 0x9c, 0x9d, 0x9f});
        case PUBACK: case PUBREC:
            return oneOf({0x10, 0x80, 0x83, 0x87, 0x90, 0x91, 0x97, 0x99});
        case PUBREL: case PUBCOMP: return code == 0x92;
        case SUBACK: return oneOf({1, 2, 0x80, 0x83, 0x87, 0x8f, 0x91, 0x97, 0x9e, 0xa1, 0xa2});
        case UNSUBACK: return oneOf({0x11, 0x80, 0x83, 0x87, 0x8f, 0x91});
        case AUTH: return code == 0x18 || code == 0x19;
        case DISCONNECT:
            return oneOf({4, 0x80, 0x81, 0x82, 0x83, 0x87, 0x89, 0x8b, 0x8d, 0x8e, 0x8f, 0x90}) ||
                   (code >= 0x93 && code <= 0xa2);
        default: return false;
    }
}

WireType propertyType(int id, int type, bool will)
{
    if (will) {
        require(type == CONNECT, "Will outside CONNECT");
        if (id == WILL_DELAY) return DWORD;
        require(id != SUBSCRIPTION_ID && id != TOPIC_ALIAS, "invalid Will property");
        type = PUBLISH;
    }
    bool handshake = type == CONNECT || type == CONNACK;
    switch (id) {
        case PAYLOAD_FORMAT: case MESSAGE_EXPIRY: case CONTENT_TYPE: case RESPONSE_TOPIC: case CORRELATION_DATA:
            require(type == PUBLISH, "publication property");
            return id == PAYLOAD_FORMAT ? FLAG : id == MESSAGE_EXPIRY ? DWORD : id == CORRELATION_DATA ? BINARY : TEXT;
        case SUBSCRIPTION_ID:
            require(type == SUBSCRIBE || type == PUBLISH, "subscription identifier"); return VARIABLE;
        case SESSION_EXPIRY:
            require(handshake || type == DISCONNECT, "session expiry"); return DWORD;
        case ASSIGNED_ID: case RESPONSE_INFO: case SERVER_KEEP_ALIVE:
            require(type == CONNACK, "server property"); return id == SERVER_KEEP_ALIVE ? WORD : TEXT;
        case AUTH_DATA: case AUTH_METHOD:
            require(handshake || type == AUTH, "authentication property"); return id == AUTH_DATA ? BINARY : TEXT;
        case REQUEST_PROBLEM_INFO: case REQUEST_RESPONSE_INFO:
            require(type == CONNECT, "request property"); return FLAG;
        case SERVER_REFERENCE:
            require(type == CONNACK || type == DISCONNECT, "server reference"); return TEXT;
        case REASON_STRING:
            require(type == CONNACK || (type >= PUBACK && type <= PUBCOMP) || type == SUBACK ||
                    type == UNSUBACK || type == DISCONNECT || type == AUTH, "reason string"); return TEXT;
        case RECEIVE_MAXIMUM: case TOPIC_ALIAS_MAXIMUM: case MAXIMUM_PACKET_SIZE:
            require(handshake, "connection limit"); return id == MAXIMUM_PACKET_SIZE ? DWORD : WORD;
        case TOPIC_ALIAS:
            require(type == PUBLISH, "topic alias"); return WORD;
        case MAXIMUM_QOS: case RETAIN_AVAILABLE: case WILDCARDS_AVAILABLE: case SUBSCRIPTION_IDS_AVAILABLE: case SHARED_AVAILABLE:
            require(type == CONNACK, "server capability"); return FLAG;
        case USER_PROPERTY: return PAIR;
        default: throw cRuntimeError("Unknown MQTT property %d", id);
    }
}

void writeProperties(Writer& body, const MqttPacket& p, bool will = false)
{
    if (p.getProtocolLevel() != 5) return;
    Writer fields;
    std::set<int> seen;
    for (size_t i = 0; i < p.getPropertiesArraySize(); ++i) {
        const auto& field = p.getProperties(i);
        if (field.getWill() != will) continue;
        int id = field.getId();
        require(seen.insert(id).second || id == USER_PROPERTY || (p.getType() == PUBLISH && id == SUBSCRIPTION_ID), "duplicate property");
        if (id == RESPONSE_TOPIC) require(MqttTopicFilter::isValidTopic(field.getValue()), "Response Topic");
        fields.variable(id);
        auto n = field.getNumber();
        if (id == MAXIMUM_PACKET_SIZE || id == RECEIVE_MAXIMUM || id == SUBSCRIPTION_ID || id == TOPIC_ALIAS)
            require(n > 0, "zero property");
        switch (propertyType(id, p.getType(), will)) {
            case FLAG: require(n <= 1, "boolean property"); fields.byte(n); break;
            case WORD: fields.word(n); break;
            case DWORD: fields.word(n >> 16); fields.word(n & 65535); break;
            case VARIABLE: fields.variable(n); break;
            case PAIR: fields.text(field.getName()); [[fallthrough]];
            case TEXT: fields.text(field.getValue()); break;
            case BINARY:
                require(field.getBytesArraySize() <= 65535, "binary property too long");
                fields.word(field.getBytesArraySize());
                for (size_t j = 0; j < field.getBytesArraySize(); ++j) fields.byte(field.getBytes(j));
                break;
        }
    }
    body.variable(fields.data.size());
    body.data.insert(body.data.end(), fields.data.begin(), fields.data.end());
}

void readProperties(Reader& input, MqttPacket& p, bool will = false)
{
    if (p.getProtocolLevel() != 5) return;
    auto length = input.variable();
    require(length <= input.data.size() - input.position, "property length");
    auto end = input.position + length;
    std::vector<MqttProperty> fields;
    while (input.position < end) {
        auto id = input.variable();
        auto& field = fields.emplace_back();
        field.setId(id);
        field.setWill(will);
        switch (propertyType(id, p.getType(), will)) {
            case FLAG: field.setNumber(input.byte()); break;
            case WORD: field.setNumber(input.word()); break;
            case DWORD: {
                uint32_t high = input.word();
                field.setNumber((high << 16) | input.word()); break;
            }
            case VARIABLE: field.setNumber(input.variable()); break;
            case PAIR: field.setName(input.text().c_str()); [[fallthrough]];
            case TEXT: field.setValue(input.text().c_str()); break;
            case BINARY: {
                auto bytes = input.binary();
                field.setBytesArraySize(bytes.size());
                for (size_t j = 0; j < bytes.size(); ++j) field.setBytes(j, bytes[j]);
                break;
            }
        }
        require(input.position <= end, "property exceeds length");
    }
    if (!fields.empty()) {
        auto offset = p.getPropertiesArraySize();
        p.setPropertiesArraySize(offset + fields.size());
        for (auto& field : fields) p.setProperties(offset++, field);
    }
}
}

bool MqttPacketSerializer::isValidUtf8(const std::string& value)
{
    // MQTT 3.1.1 section 1.5.3: reject NUL, surrogates and invalid/overlong UTF-8.
    size_t i = 0;
    while (i < value.size()) {
        unsigned lead = static_cast<uint8_t>(value[i++]);
        unsigned code = lead;
        unsigned count = 0;
        unsigned minimum = 0;
        if (lead >= 0xc2 && lead <= 0xdf) { code = lead & 31; count = 1; minimum = 0x80; }
        else if (lead >= 0xe0 && lead <= 0xef) { code = lead & 15; count = 2; minimum = 0x800; }
        else if (lead >= 0xf0 && lead <= 0xf4) { code = lead & 7; count = 3; minimum = 0x10000; }
        else if (lead >= 0x80) return false;
        if (count > value.size() - i) return false;
        for (unsigned j = 0; j < count; j++) {
            unsigned next = static_cast<uint8_t>(value[i++]);
            if ((next & 0xc0) != 0x80) return false;
            code = (code << 6) | (next & 63);
        }
        if (code < minimum || code == 0 || code > 0x10ffff || (code >= 0xd800 && code <= 0xdfff)) return false;
    }
    return true;
}

size_t MqttPacketSerializer::frameLength(const std::vector<uint8_t>& prefix)
{
    // Section 2.2.3: Remaining Length has at most four base-128 digits.
    size_t remaining = 0, multiplier = 1;
    for (size_t i = 1; i <= 4; i++) {
        if (prefix.size() <= i) return 0;
        remaining += (prefix[i] & 127) * multiplier;
        if (!(prefix[i] & 128)) return 1 + i + remaining;
        require(i < 4, "Remaining Length exceeds four bytes");
        multiplier *= 128;
    }
    return 0;
}

std::vector<uint8_t> MqttPacketSerializer::encode(const MqttPacket& packet)
{
    Writer body;
    bool v5 = packet.getProtocolLevel() == 5;
    if (v5) {
        require(validReason(packet.getType(), packet.getReturnCode()), "invalid Reason Code");
        for (size_t i = 0; i < packet.getPropertiesArraySize(); ++i)
            require(!packet.getProperties(i).getWill() || (packet.getType() == CONNECT && packet.getWill()), "unexpected Will properties");
        if (packet.getType() == CONNECT && property(packet, AUTH_DATA))
            require(property(packet, AUTH_METHOD), "Authentication Data without method");
        if (packet.getType() == PUBLISH)
            require(MqttTopicFilter::isValidTopic(packet.getTopic()) || (!*packet.getTopic() && property(packet, TOPIC_ALIAS)), "Topic Name");
    }
    auto identifier = [&]() {
        require(packet.getPacketIdentifier() > 0, "zero packet identifier");
        body.word(packet.getPacketIdentifier());
    };
    unsigned flags = 0;
    switch (packet.getType()) {
        case CONNECT: {
            body.text(packet.getProtocolName());
            body.byte(packet.getProtocolLevel());
            require(packet.getWillQos() >= 0 && packet.getWillQos() <= 2, "Will QoS");
            require(packet.getWill() || (!packet.getWillRetain() && packet.getWillQos() == 0), "Will flags");
            require(v5 || !packet.getPasswordPresent() || packet.getUserNamePresent(), "password without username");
            body.byte((packet.getUserNamePresent() ? 128 : 0) | (packet.getPasswordPresent() ? 64 : 0) |
                    (packet.getWillRetain() ? 32 : 0) | (packet.getWillQos() << 3) |
                    (packet.getWill() ? 4 : 0) | (packet.getCleanSession() ? 2 : 0));
            body.word(packet.getKeepAlive());
            writeProperties(body, packet);
            body.text(packet.getClientIdentifier());
            if (packet.getWill()) {
                writeProperties(body, packet, true);
                body.text(packet.getWillTopic());
                std::vector<uint8_t> value;
                for (size_t i = 0; i < packet.getWillPayloadArraySize(); i++) value.push_back(packet.getWillPayload(i));
                body.binary(value);
            }
            if (packet.getUserNamePresent()) body.text(packet.getUserName());
            if (packet.getPasswordPresent()) {
                std::vector<uint8_t> value;
                for (size_t i = 0; i < packet.getPasswordArraySize(); i++) value.push_back(packet.getPassword(i));
                body.binary(value);
            }
            break;
        }
        case CONNACK:
            require(packet.getReturnCode() >= 0 && (v5 ? packet.getReturnCode() == 0 || packet.getReturnCode() >= 128 : packet.getReturnCode() <= 5), "CONNACK return code");
            require(packet.getReturnCode() == 0 || !packet.getSessionPresent(), "refused session present");
            body.byte(packet.getSessionPresent()); body.byte(packet.getReturnCode()); writeProperties(body, packet); break;
        case PUBLISH:
            require(packet.getQos() >= 0 && packet.getQos() <= 2, "PUBLISH QoS");
            require(packet.getQos() != 0 || !packet.getDuplicate(), "QoS 0 DUP");
            flags = (packet.getDuplicate() ? 8 : 0) | (packet.getQos() << 1) | packet.getRetain();
            body.text(packet.getTopic());
            if (packet.getQos()) identifier();
            writeProperties(body, packet);
            for (size_t i = 0; i < packet.getPayloadArraySize(); i++) body.byte(packet.getPayload(i));
            break;
        case PUBREL: flags = 2; [[fallthrough]];
        case PUBACK: case PUBREC: case PUBCOMP:
            identifier();
            if (!v5) break;
            [[fallthrough]];
        case AUTH: case DISCONNECT:
            require(v5 || packet.getType() != AUTH, "AUTH requires MQTT 5");
            if (v5 && (packet.getReturnCode() || packet.getPropertiesArraySize())) {
                body.byte(packet.getReturnCode());
                if (packet.getPropertiesArraySize()) writeProperties(body, packet);
            }
            break;
        case SUBSCRIBE: case UNSUBSCRIBE:
            flags = 2; identifier(); writeProperties(body, packet);
            require(packet.getFiltersArraySize() > 0, "empty subscription list");
            require(packet.getType() != SUBSCRIBE || packet.getResultsArraySize() == packet.getFiltersArraySize(), "subscription QoS count");
            for (size_t i = 0; i < packet.getFiltersArraySize(); i++) {
                body.text(packet.getFilters(i));
                if (packet.getType() == SUBSCRIBE) {
                    int options = packet.getResults(i);
                    require(v5 ? (options & 3) != 3 && (options >> 4) <= 2 : options >= 0 && options <= 2, "subscription options");
                    body.byte(packet.getResults(i));
                }
            }
            break;
        case SUBACK: case UNSUBACK:
            identifier();
            if (!v5 && packet.getType() == UNSUBACK) break;
            writeProperties(body, packet);
            require(packet.getResultsArraySize() > 0, "empty SUBACK");
            for (size_t i = 0; i < packet.getResultsArraySize(); i++) {
                auto result = packet.getResults(i);
                require(v5 ? validReason(packet.getType(), result) : result == 0 || result == 1 || result == 2 || result == 128, "subscription result");
                body.byte(result);
            }
            break;
        case PINGREQ: case PINGRESP: break;
        default: throw cRuntimeError("Unknown MQTT packet type");
    }
    require(body.data.size() <= 268435455, "Remaining Length overflow");
    Writer wire;
    wire.byte((packet.getType() << 4) | flags);
    size_t length = body.data.size();
    do {
        unsigned digit = length % 128;
        length /= 128;
        wire.byte(digit | (length ? 128 : 0));
    } while (length);
    wire.data.insert(wire.data.end(), body.data.begin(), body.data.end());
    return wire.data;
}

Ptr<MqttPacket> MqttPacketSerializer::decode(const std::vector<uint8_t>& bytes, int level)
{
    require(bytes.size() >= 2 && frameLength(bytes) == bytes.size(), "incomplete packet or trailing bytes");
    Reader input{bytes};
    unsigned header = input.byte();
    while (input.byte() & 128) {}
    auto packet = makeShared<MqttPacket>();
    packet->setProtocolLevel(level);
    packet->setType(header >> 4);
    unsigned flags = header & 15;
    unsigned expected = packet->getType() == PUBREL || packet->getType() == SUBSCRIBE || packet->getType() == UNSUBSCRIBE ? 2 : 0;
    // MQTT 5 §§3.14.1 and 4.13.1. Both endpoints use the recommended
    // reason-coded reply when the peer's packet size limit permits it.
    if (level == 5 && packet->getType() == DISCONNECT && flags != 0)
        throw MqttProtocolError(0x81, "Malformed MQTT DISCONNECT flags");
    require(packet->getType() == PUBLISH || flags == expected, "fixed header flags");
    auto identifier = [&]() { auto id = input.word(); require(id > 0, "zero packet identifier"); packet->setPacketIdentifier(id); };
    switch (packet->getType()) {
        case CONNECT: {
            packet->setProtocolName(input.text().c_str()); packet->setProtocolLevel(input.byte());
            auto connectFlags = input.byte();
            require(!(connectFlags & 1), "CONNECT reserved bit");
            packet->setCleanSession(connectFlags & 2); packet->setWill(connectFlags & 4);
            packet->setWillQos((connectFlags >> 3) & 3); packet->setWillRetain(connectFlags & 32);
            packet->setUserNamePresent(connectFlags & 128); packet->setPasswordPresent(connectFlags & 64);
            packet->setKeepAlive(input.word()); readProperties(input, *packet); packet->setClientIdentifier(input.text().c_str());
            if (packet->getWill()) {
                readProperties(input, *packet, true);
                packet->setWillTopic(input.text().c_str()); auto value = input.binary();
                packet->setWillPayloadArraySize(value.size());
                for (size_t i = 0; i < value.size(); i++) packet->setWillPayload(i, value[i]);
            }
            if (packet->getUserNamePresent()) packet->setUserName(input.text().c_str());
            if (packet->getPasswordPresent()) {
                auto value = input.binary(); packet->setPasswordArraySize(value.size());
                for (size_t i = 0; i < value.size(); i++) packet->setPassword(i, value[i]);
            }
            break;
        }
        case CONNACK: {
            auto acknowledgeFlags = input.byte(); require(acknowledgeFlags <= 1, "CONNACK flags");
            packet->setSessionPresent(acknowledgeFlags); packet->setReturnCode(input.byte()); readProperties(input, *packet); break;
        }
        case PUBLISH: {
            packet->setDuplicate(flags & 8); packet->setQos((flags >> 1) & 3); packet->setRetain(flags & 1);
            packet->setTopic(input.text().c_str());
            if (packet->getQos()) identifier();
            readProperties(input, *packet);
            auto length = bytes.size() - input.position; packet->setPayloadArraySize(length);
            for (size_t i = 0; i < length; i++) packet->setPayload(i, input.byte());
            break;
        }
        case PUBACK: case PUBREC: case PUBREL: case PUBCOMP:
            identifier();
            [[fallthrough]];
        case DISCONNECT: case AUTH:
            if (level == 5 && input.position < bytes.size()) {
                packet->setReturnCode(input.byte());
                if (input.position < bytes.size()) readProperties(input, *packet);
            }
            break;
        case SUBSCRIBE: case UNSUBSCRIBE: {
            identifier(); readProperties(input, *packet);
            // Generated array setters copy every prior element on resize. Walk
            // the length prefixes first so each array is allocated only once.
            bool subscribe = packet->getType() == SUBSCRIBE;
            Reader scan = input;
            size_t count = 0;
            while (scan.position < bytes.size()) {
                auto length = scan.binaryLength();
                scan.position += length;
                if (subscribe) scan.byte();
                ++count;
            }
            packet->setFiltersArraySize(count);
            if (subscribe) packet->setResultsArraySize(count);
            for (size_t i = 0; i < count; ++i) {
                packet->setFilters(i, input.text().c_str());
                if (subscribe) packet->setResults(i, input.byte());
            }
            break;
        }
        case SUBACK: case UNSUBACK: {
            identifier();
            if (level == 4 && packet->getType() == UNSUBACK) break;
            readProperties(input, *packet);
            auto count = bytes.size() - input.position;
            packet->setResultsArraySize(count);
            for (size_t i = 0; i < count; ++i) packet->setResults(i, input.byte());
            break;
        }
        case PINGREQ: case PINGRESP: break;
        default: throw cRuntimeError("Malformed MQTT packet: reserved type");
    }
    require(input.position == bytes.size(), "unexpected packet body");
    if (packet->getProtocolLevel() == 5) {
        Reader prefix{bytes, 1};
        prefix.variable();
    }
    // Apply the same field and multiplicity checks on both paths.
    encode(*packet);
    packet->setChunkLength(B(bytes.size()));
    return packet;
}

void MqttPacketSerializer::setLength(const Ptr<MqttPacket>& packet)
{
    packet->setChunkLength(B(encode(*packet).size()));
}

void MqttPacketSerializer::serializeFields(MemoryOutputStream& stream, const Ptr<const Chunk>& chunk) const
{
    for (auto byte : encode(*staticPtrCast<const MqttPacket>(chunk))) stream.writeByte(byte);
}

const Ptr<Chunk> MqttPacketSerializer::deserializeFields(MemoryInputStream& stream, const std::type_info&) const
{
    std::vector<uint8_t> bytes{stream.readByte()};
    do { bytes.push_back(stream.readByte()); } while (!frameLength(bytes));
    size_t length = frameLength(bytes);
    require(B(length - bytes.size()) <= stream.getRemainingLength(), "truncated packet");
    while (bytes.size() < length) bytes.push_back(stream.readByte());
    return decode(bytes);
}

} // namespace inet::mqtt
