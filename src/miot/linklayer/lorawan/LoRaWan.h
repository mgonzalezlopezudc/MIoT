// SPDX-License-Identifier: LGPL-3.0-or-later
#pragma once

#include <bitset>
#include <optional>
#include <vector>
#include "miot/physicallayer/wireless/lora/LoRaMode.h"

namespace inet::lorawan {

using Bytes = std::vector<uint8_t>;
constexpr uint32_t defaultAddress = 0x26011bad;
constexpr uint64_t counterLimit = 1ULL << 32;

struct Keys {
    uint32_t network = 1, application = 2;
};

Bytes fromHex(const std::string &text);
std::string hex(const Bytes &data);
void append(Bytes &data, uint64_t value, int width);
uint64_t readLe(const Bytes &data, size_t offset, int width);

struct Settings {
    int rate = 5, power = 0, nbTrans = 1, dutyExponent = 0;
    int delay = 1, offset = 0, rx2Rate = 0, rx2Hz = 869525000;
    std::vector<int> channels{868100000, 868300000, 868500000};
    std::bitset<80> enabled{7};

    static int macLimit(int dr);
    static int applicationLimit(int dr, int options);
    static int rx1Rate(int dr, int offset);

    static bool validFrequency(int hz) { return hz >= 863000000 && hz <= 870000000; }

    void addChannels(const Bytes &list);
    void backoff(uint64_t unanswered);
    // Returns one-shot replies and separately retains the two sticky answers.
    Bytes commands(const Bytes &requests, bool adr, Bytes &persistent);
};

struct Frame {
    uint32_t address = defaultAddress;
    uint32_t counter = 0;
    bool down = false, confirmed = false, adr = false, ack = false, adrAckReq = false, pending = false;
    int port = -1;
    Bytes options, payload;
    Bytes encode(Keys keys, int dr) const;
    // 'next' is the persisted next unused counter, 2^32 denotes exhaustion.
    static std::optional<Frame> decode(const Bytes &data, Keys keys, int dr, bool down, uint64_t next, bool allowRepeat = false);
};

struct JoinRequest {
    uint64_t joinEui = 1, deviceEui = 2;
    uint16_t nonce = 0;
    Bytes encode(uint32_t root) const;
    static std::optional<JoinRequest> decode(const Bytes &data, uint32_t root);
};

struct JoinAccept {
    uint32_t nonce = 0, netId = 1, address = defaultAddress;
    int offset = 0, rx2Rate = 0, delay = 1;
    Bytes channels;
    Bytes encode(uint32_t root) const;
    static std::optional<JoinAccept> decode(const Bytes &data, uint32_t root);
    Keys session(uint32_t root, uint16_t devNonce) const;
    Settings settings(int joinRate) const;
};

} // namespace inet::lorawan
