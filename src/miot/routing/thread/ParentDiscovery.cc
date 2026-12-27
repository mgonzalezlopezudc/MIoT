// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/routing/thread/ParentDiscovery.h"
#include <array>
#include <cstddef>

namespace inet::thread {

namespace {

enum Field : uint8_t {
    SOURCE_ADDRESS = 0, MODE = 1, CHALLENGE = 3, RESPONSE = 4,
    LINK_COUNTER = 5, MLE_COUNTER = 8, LEADER_DATA = 11,
    SCAN_MASK = 14, CONNECTIVITY = 15, LINK_MARGIN = 16, VERSION = 18
};

void append(Bytes& wire, uint64_t value, size_t width)
{
    while (width)
        wire.push_back(value >> (8 * --width));
}

uint64_t read(const uint8_t *bytes, size_t width)
{
    uint64_t value = 0;
    while (width--)
        value = (value << 8) | *bytes++;
    return value;
}

// A deterministic model of a four-byte MIC. It provides no authentication.
uint32_t marker(const uint8_t *data, size_t length, uint32_t context)
{
    while (length--)
        context = (context ^ *data++) * 16777619u;
    return context;
}

} // namespace

Bytes DiscoveryMessage::encode(uint32_t context) const
{
    // Suite 0, key identifier mode 2, ENC-MIC-32. The frame counter is
    // little endian. This profile fixes the key sequence at zero, index 1.
    Bytes wire{0, 0x15};
    for (int shift = 0; shift < 32; shift += 8)
        wire.push_back(counter >> shift);
    wire.insert(wire.end(), {0, 0, 0, 0, 1, command});
    auto field = [&](Field type, uint8_t length, uint64_t value) {
        wire.push_back(type);
        wire.push_back(length);
        append(wire, value, length);
    };
    if (command == PARENT_REQUEST) {
        field(MODE, 1, 0x0c);
        field(CHALLENGE, 8, challenge);
        field(SCAN_MASK, 1, 0x80);
    }
    else {
        field(SOURCE_ADDRESS, 2, locator);
        // Fixed partition 1, weight 64, data versions 1, Leader router ID 1.
        field(LEADER_DATA, 8, 0x0000000140010101ULL);
        field(LINK_COUNTER, 4, 0);
        field(MLE_COUNTER, 4, counter);
        field(RESPONSE, 8, response);
        field(CHALLENGE, 8, challenge);
        field(LINK_MARGIN, 1, 40);
        field(CONNECTIVITY, 7, 1); // One active router, no neighboring routers.
    }
    field(VERSION, 2, 5);
    append(wire, marker(wire.data(), wire.size(), context), 4);
    return wire;
}

std::optional<DiscoveryMessage> DiscoveryMessage::decode(const Bytes& wire, uint32_t context)
{
    if (wire.size() < 16 || wire[0] != 0 || wire[1] != 0x15 ||
        read(&wire[6], 4) != 0 || wire[10] != 1 ||
        (wire[11] != PARENT_REQUEST && wire[11] != PARENT_RESPONSE))
        return {};
    const size_t end = wire.size() - 4;
    if (read(&wire[end], 4) != marker(wire.data(), end, context))
        return {};
    uint32_t counter = 0;
    for (int i = 0; i < 4; ++i)
        counter |= uint32_t(wire[2 + i]) << (8 * i);
    // Only the two supported command profiles are admitted. Validate each
    // complete TLV before reading it, independently of field order.
    static constexpr std::array<uint8_t, VERSION + 1> lengths{
        2, 1, 0, 8, 8, 4, 0, 0, 4, 0, 0, 8, 0, 0, 1, 7, 1, 0, 2};
    std::array<std::optional<uint64_t>, VERSION + 1> fields;
    size_t count = 0;
    for (size_t pos = 12; pos < end; ) {
        if (end - pos < 2)
            return {};
        uint8_t type = wire[pos++];
        uint8_t length = wire[pos++];
        if (type >= fields.size() || fields[type] || !length || length != lengths[type] || length > end - pos)
            return {};
        fields[type] = read(&wire[pos], length);
        pos += length;
        ++count;
    }
    if (fields[VERSION] != 5 || !fields[CHALLENGE])
        return {};
    if (wire[11] == PARENT_REQUEST) {
        if (count != 4 || fields[MODE] != 0x0c || fields[SCAN_MASK] != 0x80)
            return {};
        return DiscoveryMessage{PARENT_REQUEST, counter, *fields[CHALLENGE]};
    }
    if (count != 9 || fields[SOURCE_ADDRESS] != 0x0400 || fields[LEADER_DATA] != 0x0000000140010101ULL ||
        !fields[LINK_COUNTER] || fields[MLE_COUNTER] != counter || !fields[RESPONSE] ||
        !fields[LINK_MARGIN] || !fields[CONNECTIVITY])
        return {};
    return DiscoveryMessage{PARENT_RESPONSE, counter, *fields[CHALLENGE], *fields[RESPONSE],
            uint16_t(*fields[SOURCE_ADDRESS])};
}

} // namespace inet::thread
