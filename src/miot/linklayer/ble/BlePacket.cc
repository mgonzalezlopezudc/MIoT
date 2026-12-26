// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/linklayer/ble/BlePacket.h"

#include <algorithm>
#include <stdexcept>

namespace inet::ble {

void append(Bytes& bytes, uint64_t value, size_t count)
{
    while (count--) {
        bytes.push_back(value & 255);
        value >>= 8;
    }
}

uint64_t read(const Bytes& bytes, size_t offset, size_t count)
{
    uint64_t result = 0;
    while (count--)
        result = (result << 8) | bytes.at(offset + count);
    return result;
}

std::string hex(const Bytes& bytes)
{
    const char *digits = "0123456789abcdef";
    std::string result;
    for (auto byte : bytes) {
        result += digits[byte >> 4];
        result += digits[byte & 15];
    }
    return result;
}

Bytes parseHex(const std::string& text)
{
    if (text.size() % 2 || text.find_first_not_of("0123456789abcdefABCDEF") != std::string::npos)
        throw std::invalid_argument("Invalid BLE hex bytes");
    Bytes result;
    for (size_t i = 0; i < text.size(); i += 2)
        result.push_back(std::stoi(text.substr(i, 2), nullptr, 16));
    return result;
}

// Core 5.4 Vol 6 B 3.1.1. The CRC register is sent MSB first, unlike the PDU.
static uint32_t crc(const Bytes& bytes, size_t end, uint32_t reg)
{
    for (size_t i = 5; i < end; i++)
        for (int bit = 0; bit < 8; bit++) {
            bool feedback = ((reg >> 23) ^ (bytes[i] >> bit)) & 1;
            reg = ((reg << 1) & 0xffffff) ^ (feedback ? 0x65b : 0);
        }
    uint32_t wire = 0;
    for (int i = 0; i < 24; i++)
        wire = (wire << 1) | ((reg >> i) & 1);
    return wire;
}

Bytes encode(uint8_t header, const Bytes& payload, uint32_t access, uint32_t init)
{
    Bytes result;
    result.push_back(access & 1 ? 0x55 : 0xaa);
    append(result, access, 4);
    result.push_back(header);
    result.push_back(payload.size());
    result.insert(result.end(), payload.begin(), payload.end());
    append(result, crc(result, result.size(), init), 3);
    return result;
}

const char *validate(const Bytes& bytes, uint32_t access, uint32_t init, bool bitError)
{
    if (bytes.size() < 10 || bytes[0] != (access & 1 ? 0x55 : 0xaa))
        return "preamble";
    if (read(bytes, 1, 4) != access)
        return "access";
    if (bitError || read(bytes, bytes.size() - 3, 3) != crc(bytes, bytes.size() - 3, init))
        return "crc";
    if (bytes.size() != 10u + bytes[6])
        return "length";
    if (access == ADV_ACCESS) {
        int type = bytes[5] & 15;
        if ((type == ADV_IND || type == SCAN_RSP) && (bytes[6] < 6 || bytes[6] > 37))
            return "address-length";
        if ((type == SCAN_REQ && bytes[6] != 12) || (type == CONNECT_IND && bytes[6] != 34))
            return "length";
    }
    else if (bytes[6] > 27 || !(bytes[5] & 3))
        return "data-header";
    return nullptr;
}

bool Connection::valid() const
{
    return interval >= 6 && interval <= 3200 && latency == 0 && timeout >= 10 && timeout <= 3200
        && timeout * 8 > 2 * interval * (latency + 1) && hop >= 5 && hop <= 16
        && map <= ALL_CHANNELS && (map & (map - 1)) && access != ADV_ACCESS;
}

Bytes Connection::request(uint64_t initiator, uint64_t advertiser) const
{
    Bytes bytes;
    append(bytes, initiator, 6);
    append(bytes, advertiser, 6);
    append(bytes, access, 4);
    append(bytes, init, 3);
    append(bytes, 2, 1);
    append(bytes, 0, 2);
    append(bytes, interval, 2);
    append(bytes, latency, 2);
    append(bytes, timeout, 2);
    append(bytes, map, 5);
    append(bytes, hop, 1); // SCA class 0, up to 500 ppm
    return bytes;
}

bool Connection::accept(const Bytes& bytes)
{
    if (bytes.size() != 34 || bytes[19] != 2 || read(bytes, 20, 2) != 0)
        return false;
    access = read(bytes, 12, 4);
    init = read(bytes, 16, 3);
    interval = read(bytes, 22, 2);
    latency = read(bytes, 24, 2);
    timeout = read(bytes, 26, 2);
    map = read(bytes, 28, 5);
    hop = bytes[33] & 31;
    return valid();
}

int Connection::channel(uint16_t event, int& lastUnmapped) const
{
    // Vol 6 B 4.5.8. CSA #2 reverses bits within each byte independently.
    uint16_t id = access ^ (access >> 16);
    uint16_t prn = event ^ id;
    if (algorithm2) {
        for (int round = 0; round < 3; round++) {
            prn = ((prn & 0xaaaa) >> 1) | ((prn & 0x5555) << 1);
            prn = ((prn & 0xcccc) >> 2) | ((prn & 0x3333) << 2);
            prn = ((prn & 0xf0f0) >> 4) | ((prn & 0x0f0f) << 4);
            prn = 17 * prn + id;
        }
        prn ^= id;
        lastUnmapped = prn % 37;
    }
    else
        lastUnmapped = (lastUnmapped + hop) % 37;
    if (map & (1ULL << lastUnmapped))
        return lastUnmapped;
    int used[37], count = 0;
    for (int i = 0; i < 37; i++)
        if (map & (1ULL << i))
            used[count++] = i;
    return used[algorithm2 ? (count * prn) >> 16 : lastUnmapped % count];
}

} // namespace inet::ble
