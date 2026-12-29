// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/routing/thread/ParentDiscovery.h"
#include <algorithm>
#include <array>
#include <cstddef>

namespace inet::thread {

namespace {

enum Field : uint8_t {
    SOURCE_ADDRESS = 0, MODE = 1, TIMEOUT = 2, CHALLENGE = 3, RESPONSE = 4,
    LINK_COUNTER = 5, ROUTE = 9, MLE_COUNTER = 8, ADDRESS16 = 10, LEADER_DATA = 11, NETWORK_DATA = 12, REQUEST = 13,
    SCAN_MASK = 14, CONNECTIVITY = 15, LINK_MARGIN = 16, VERSION = 18, REGISTRATION = 19, TIMESTAMP = 22,
    PENDING_TIMESTAMP = 23, ACTIVE_DATASET = 24, PENDING_DATASET = 25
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
    auto registration = [&]() {
        wire.insert(wire.end(), {REGISTRATION, 9, 0x80});
        append(wire, endpoint, 8);
    };
    auto sourceAndLeader = [&]() {
        field(SOURCE_ADDRESS, 2, locator);
        field(LEADER_DATA, 8, (uint64_t(partition) << 32) | (uint64_t(weight) << 24) |
              (uint64_t(dataVersion) << 16) | (uint64_t(stableVersion) << 8) | leader);
    };
    auto data = [&]() {
        wire.insert(wire.end(), {NETWORK_DATA, uint8_t(networkData.size())});
        wire.insert(wire.end(), networkData.begin(), networkData.end());
    };
    switch (command) {
    case LINK_REQUEST:
        field(SOURCE_ADDRESS, 2, locator);
        field(CHALLENGE, 8, challenge);
        field(VERSION, 2, 5);
        break;
    case LINK_ACCEPT:
        sourceAndLeader();
        field(RESPONSE, 8, response);
        field(LINK_MARGIN, 1, margin);
        field(LINK_COUNTER, 4, 0);
        field(MLE_COUNTER, 4, counter);
        field(VERSION, 2, 5);
        break;
    case ADVERTISEMENT:
        sourceAndLeader();
        // ID sequence 1, mask for router IDs 1 through 3.
        wire.insert(wire.end(), {ROUTE, 12, 1, 0x70, 0, 0, 0, 0, 0, 0, 0});
        wire.insert(wire.end(), paths.begin(), paths.end());
        if (!networkData.empty())
            data();
        break;
    case PARENT_REQUEST:
        field(MODE, 1, mode);
        field(CHALLENGE, 8, challenge);
        field(SCAN_MASK, 1, 0x80);
        field(VERSION, 2, 5);
        break;
    case PARENT_RESPONSE:
        sourceAndLeader();
        field(LINK_COUNTER, 4, 0);
        field(MLE_COUNTER, 4, counter);
        field(RESPONSE, 8, response);
        field(CHALLENGE, 8, challenge);
        field(LINK_MARGIN, 1, margin);
        field(CONNECTIVITY, 7, 1);
        field(VERSION, 2, 5);
        break;
    case CHILD_ID_REQUEST:
        field(RESPONSE, 8, response);
        field(LINK_COUNTER, 4, 0);
        field(MLE_COUNTER, 4, counter);
        field(MODE, 1, mode);
        field(TIMEOUT, 4, timeout);
        field(VERSION, 2, 5);
        registration();
        field(REQUEST, 2, (ADDRESS16 << 8) | NETWORK_DATA);
        field(TIMESTAMP, 8, activeTimestamp);
        break;
    case CHILD_ID_RESPONSE:
        sourceAndLeader();
        field(TIMESTAMP, 8, activeTimestamp);
        if (!networkName.empty()) {
            wire.insert(wire.end(), {ACTIVE_DATASET, uint8_t(2 + networkName.size()), 3, uint8_t(networkName.size())});
            wire.insert(wire.end(), networkName.begin(), networkName.end());
        }
        if (pendingTimestamp) {
            field(PENDING_TIMESTAMP, 8, pendingTimestamp);
            wire.insert(wire.end(), {PENDING_DATASET, uint8_t(18 + pendingNetworkName.size()),
                    14, 8});
            append(wire, pendingActiveTimestamp, 8);
            wire.insert(wire.end(), {52, 4});
            append(wire, pendingDelayMs, 4);
            wire.insert(wire.end(), {3, uint8_t(pendingNetworkName.size())});
            wire.insert(wire.end(), pendingNetworkName.begin(), pendingNetworkName.end());
        }
        field(ADDRESS16, 2, assigned);
        data();
        registration();
        break;
    case CHILD_UPDATE_REQUEST:
    case CHILD_UPDATE_RESPONSE:
        field(MODE, 1, mode);
        sourceAndLeader();
        field(TIMEOUT, 4, timeout);
        if (command == CHILD_UPDATE_RESPONSE && !networkData.empty())
            data();
        registration();
        break;
    }
    append(wire, marker(wire.data(), wire.size(), context), 4);
    return wire;
}

std::optional<DiscoveryMessage> DiscoveryMessage::decode(const Bytes& wire, uint32_t context, bool dynamicLeader)
{
    if (wire.size() < 16 || wire[0] != 0 || wire[1] != 0x15 ||
        read(&wire[6], 4) != 0 || wire[10] != 1 ||
        (wire[11] < PARENT_REQUEST && wire[11] != LINK_REQUEST && wire[11] != LINK_ACCEPT && wire[11] != ADVERTISEMENT) ||
        wire[11] > CHILD_UPDATE_RESPONSE)
        return {};
    const size_t end = wire.size() - 4;
    if (read(&wire[end], 4) != marker(wire.data(), end, context))
        return {};
    uint32_t counter = 0;
    for (int i = 0; i < 4; ++i)
        counter |= uint32_t(wire[2 + i]) << (8 * i);
    // Check widths and duplicates before reading fields in any order.
    static constexpr std::array<int, PENDING_DATASET + 1> lengths{
        2, 1, 4, 8, 8, 4, -1, -1, 4, -1, 2, 8, 0, 2, 1, 7, 1, -1, 2, 9, -1, -1, 8, 8, -1, -1};
    std::array<std::optional<uint64_t>, PENDING_DATASET + 1> fields;
    std::array<uint8_t, 3> paths{};
    Bytes networkData, networkName, pendingName;
    uint64_t pendingActive = 0;
    uint32_t pendingDelay = 0;
    size_t count = 0;
    for (size_t pos = 12; pos < end; ) {
        if (end - pos < 2)
            return {};
        uint8_t type = wire[pos++];
        uint8_t length = wire[pos++];
        if (type >= fields.size() || fields[type] || length > end - pos)
            return {};
        if (type == PENDING_DATASET) {
            if (!dynamicLeader || length < 19 || length > 34 || wire[pos] != 14 || wire[pos + 1] != 8 ||
                    wire[pos + 10] != 52 || wire[pos + 11] != 4 || wire[pos + 16] != 3 ||
                    wire[pos + 17] != length - 18)
                return {};
            pendingActive = read(&wire[pos + 2], 8);
            pendingDelay = read(&wire[pos + 12], 4);
            pendingName.assign(wire.begin() + pos + 18, wire.begin() + pos + length);
            if (!pendingActive || (pendingActive & 0xffff) || !pendingDelay ||
                    !std::all_of(pendingName.begin(), pendingName.end(), [](uint8_t c) { return c >= 32 && c <= 126; }))
                return {};
            fields[type] = 0;
            pos += length;
            ++count;
            continue;
        }
        if (type == ACTIVE_DATASET) {
            if (!dynamicLeader || length < 3 || length > 18 || wire[pos] != 3 || wire[pos + 1] != length - 2)
                return {};
            networkName.assign(wire.begin() + pos + 2, wire.begin() + pos + length);
            if (!std::all_of(networkName.begin(), networkName.end(), [](uint8_t c) { return c >= 32 && c <= 126; }))
                return {};
            fields[type] = 0;
            pos += length;
            ++count;
            continue;
        }
        if (type == NETWORK_DATA || type == ROUTE) {
            if (type == ROUTE) {
                if (length != 12 || wire[pos] != 1 || read(&wire[pos + 1], 8) != 0x7000000000000000ULL)
                    return {};
                std::copy_n(wire.begin() + pos + 9, 3, paths.begin());
            }
            else
                networkData.assign(wire.begin() + pos, wire.begin() + pos + length);
            fields[type] = 0;
            pos += length;
            ++count;
            continue;
        }
        if (length != lengths[type])
            return {};
        if (type == REGISTRATION) {
            if (wire[pos++] != 0x80)
                return {};
            --length;
        }
        fields[type] = read(&wire[pos], length);
        pos += length;
        ++count;
    }
    auto exact = [&](std::initializer_list<Field> required) {
        if (count != required.size())
            return false;
        for (auto type : required)
            if (!fields[type])
                return false;
        return true;
    };
    if ((fields[MODE] && fields[MODE] != 0x0c && fields[MODE] != 0x04) || (fields[VERSION] && fields[VERSION] != 5) ||
        (fields[MLE_COUNTER] && fields[MLE_COUNTER] != counter) || fields[TIMEOUT] == 0 ||
        fields[REGISTRATION] == 0 || (fields[TIMESTAMP] && (!*fields[TIMESTAMP] ||
            (*fields[TIMESTAMP] & 0xffff) || (!dynamicLeader && fields[TIMESTAMP] != 0x10000))) ||
        (!dynamicLeader && fields[LEADER_DATA] && (*fields[LEADER_DATA] & ~0xffff00ULL) != 0x0000000140000001ULL))
        return {};
    DiscoveryMessage msg{Command(wire[11]), counter, fields[CHALLENGE].value_or(0),
        fields[RESPONSE].value_or(0), uint16_t(fields[SOURCE_ADDRESS].value_or(0))};
    if (fields[LEADER_DATA]) {
        msg.partition = *fields[LEADER_DATA] >> 32;
        msg.weight = *fields[LEADER_DATA] >> 24;
        msg.leader = *fields[LEADER_DATA];
        if (!msg.partition || !msg.leader || msg.leader > 3) return {};
        msg.dataVersion = *fields[LEADER_DATA] >> 16;
        msg.stableVersion = *fields[LEADER_DATA] >> 8;
    }
    if (fields[TIMESTAMP]) msg.activeTimestamp = *fields[TIMESTAMP];
    msg.networkName = std::move(networkName);
    msg.pendingTimestamp = fields[PENDING_TIMESTAMP].value_or(0);
    msg.pendingActiveTimestamp = pendingActive;
    msg.pendingDelayMs = pendingDelay;
    msg.pendingNetworkName = std::move(pendingName);
    msg.networkData = std::move(networkData);
    msg.paths = paths;
    msg.endpoint = fields[REGISTRATION].value_or(0);
    msg.timeout = fields[TIMEOUT].value_or(0);
    msg.mode = fields[MODE].value_or(0x0c);
    bool router = msg.locator > 0 && msg.locator < 0xfc00 && !(msg.locator & 0x3ff);
    switch (msg.command) {
    case LINK_REQUEST:
        if (!router || !exact({SOURCE_ADDRESS, CHALLENGE, VERSION}))
            return {};
        break;
    case LINK_ACCEPT:
        if (!router || !exact({SOURCE_ADDRESS, LEADER_DATA, RESPONSE, LINK_MARGIN, LINK_COUNTER, MLE_COUNTER, VERSION}))
            return {};
        msg.margin = *fields[LINK_MARGIN];
        break;
    case ADVERTISEMENT:
        if (!router || !(exact({SOURCE_ADDRESS, LEADER_DATA, ROUTE}) ||
                exact({SOURCE_ADDRESS, LEADER_DATA, ROUTE, NETWORK_DATA})))
            return {};
        break;
    case PARENT_REQUEST:
        if (!exact({MODE, CHALLENGE, SCAN_MASK, VERSION}) || fields[SCAN_MASK] != 0x80)
            return {};
        break;
    case PARENT_RESPONSE:
        if (!router || !exact({SOURCE_ADDRESS, LEADER_DATA, LINK_COUNTER, MLE_COUNTER, RESPONSE,
                CHALLENGE, LINK_MARGIN, CONNECTIVITY, VERSION}))
            return {};
        msg.margin = *fields[LINK_MARGIN];
        break;
    case CHILD_ID_REQUEST:
        if (!exact({RESPONSE, LINK_COUNTER, MLE_COUNTER, MODE, TIMEOUT, VERSION, REGISTRATION, REQUEST, TIMESTAMP}) ||
            fields[REQUEST] != ((ADDRESS16 << 8) | NETWORK_DATA))
            return {};
        break;
    case CHILD_ID_RESPONSE:
        if (!router || !(exact({SOURCE_ADDRESS, LEADER_DATA, TIMESTAMP, ADDRESS16, NETWORK_DATA, REGISTRATION}) ||
                exact({SOURCE_ADDRESS, LEADER_DATA, TIMESTAMP, ACTIVE_DATASET, ADDRESS16, NETWORK_DATA, REGISTRATION}) ||
                exact({SOURCE_ADDRESS, LEADER_DATA, TIMESTAMP, PENDING_TIMESTAMP, PENDING_DATASET, ADDRESS16, NETWORK_DATA, REGISTRATION}) ||
                exact({SOURCE_ADDRESS, LEADER_DATA, TIMESTAMP, ACTIVE_DATASET, PENDING_TIMESTAMP, PENDING_DATASET, ADDRESS16, NETWORK_DATA, REGISTRATION})) ||
                (fields[PENDING_TIMESTAMP] && (!*fields[PENDING_TIMESTAMP] || (*fields[PENDING_TIMESTAMP] & 0xffff))))
            return {};
        msg.assigned = *fields[ADDRESS16];
        if (msg.assigned <= msg.locator || msg.assigned > msg.locator + 511)
            return {};
        break;
    case CHILD_UPDATE_REQUEST:
    case CHILD_UPDATE_RESPONSE:
        if ((!exact({MODE, SOURCE_ADDRESS, LEADER_DATA, TIMEOUT, REGISTRATION}) &&
                !(msg.command == CHILD_UPDATE_RESPONSE && !msg.networkData.empty() &&
                  exact({MODE, SOURCE_ADDRESS, LEADER_DATA, TIMEOUT, REGISTRATION, NETWORK_DATA}))) ||
            (msg.command == CHILD_UPDATE_RESPONSE && !router))
            return {};
        break;
    }
    return msg;
}

} // namespace inet::thread
