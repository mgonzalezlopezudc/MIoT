// SPDX-License-Identifier: LGPL-3.0-or-later
#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace inet::ble {

using Bytes = std::vector<uint8_t>;
constexpr uint32_t ADV_ACCESS = 0x8e89bed6;
constexpr uint32_t ADV_INIT = 0x555555;
constexpr uint64_t ALL_CHANNELS = (1ULL << 37) - 1;
enum AdvertisingType { ADV_IND = 0, SCAN_REQ = 3, SCAN_RSP = 4, CONNECT_IND = 5 };

void append(Bytes& bytes, uint64_t value, size_t count);
uint64_t read(const Bytes& bytes, size_t offset, size_t count);
std::string hex(const Bytes& bytes);
Bytes parseHex(const std::string& text);

// Complete LE 1M capture before whitening. Bit zero of each byte goes first.
Bytes encode(uint8_t header, const Bytes& payload, uint32_t access = ADV_ACCESS, uint32_t init = ADV_INIT);
const char *validate(const Bytes& bytes, uint32_t access, uint32_t init, bool bitError);

struct Connection {
    uint32_t access = 0x9a328370;
    uint32_t init = 0x123456;
    uint64_t map = ALL_CHANNELS;
    int interval = 24; // 1.25 ms units
    int timeout = 50; // 10 ms units
    int latency = 0;
    int hop = 5;
    bool algorithm2 = true;
    bool valid() const;
    Bytes request(uint64_t initiator, uint64_t advertiser) const;
    bool accept(const Bytes& payload);
    int channel(uint16_t event, int& lastUnmapped) const;
};

} // namespace inet::ble
