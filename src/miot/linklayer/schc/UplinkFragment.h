// SPDX-License-Identifier: LGPL-3.0-or-later
#pragma once
#include "miot/linklayer/schc/Rule30.h"

namespace inet::schc {

// Four windows of 63 ten-byte tiles, including the final tile in All-1.
constexpr int uplinkTileBytes = 10;
constexpr size_t maxUplinkBytes = 4 * 63 * uplinkTileBytes;

// RFC 9011 section 5.6.2. The outer RuleID is the LoRaWAN FPort.
// Each byte vector here starts immediately after that port.
struct UplinkFragment {
    enum Kind { Regular, All1, AckReq, SenderAbort };
    Kind kind;
    int window;
    int fcn;
    Bytes payload;
    uint32_t rcs = 0;
    Bytes encode() const;
    static std::optional<UplinkFragment> decode(const Bytes& wire);
};

struct UplinkAck {
    int window;
    bool complete;
    // Bit 0 describes the first tile (FCN 62). Omitted suffix bits are ones.
    std::vector<bool> received;
    bool abort = false;
    Bytes encode() const;
    static std::optional<UplinkAck> decode(const Bytes& wire);
};

// fullPacket includes the inner RuleID. The budget excludes the outer FPort.
uint32_t uplinkRcs(const Bytes& fullPacket);
std::vector<UplinkFragment> fragmentUplink(const Bytes& fullPacket, int budget);

} // namespace inet::schc
