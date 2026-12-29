// SPDX-License-Identifier: LGPL-3.0-or-later
#pragma once
#include "miot/linklayer/schc/UplinkFragment.h"
#include <algorithm>
#include <stdexcept>

namespace inet::schc {

// RFC 9011 §5.6.3. The outer RuleID is FPort 21. A regular tile
// ends at the L2 word boundary, so successive tiles straddle octets.
using Bits = std::vector<bool>;
constexpr int maxDownlinkRequests = 8;
constexpr size_t maxDownlinkBytes = 2520;

inline void appendBits(Bits& bits, uint32_t value, int width)
{
    for (int i = width - 1; i >= 0; --i)
        bits.push_back((value >> i) & 1);
}

inline Bytes packBits(const Bits& bits)
{
    Bytes result((bits.size() + 7) / 8, 0);
    for (size_t i = 0; i < bits.size(); ++i)
        if (bits[i])
            result[i / 8] |= 0x80 >> (i % 8);
    return result;
}

inline std::vector<Bytes> fragmentDownlink(const Bytes& packet, int budget)
{
    if (packet.empty() || packet.size() > maxDownlinkBytes || budget < 7)
        throw std::invalid_argument("Invalid SCHC downlink size or budget");
    Bits bits;
    for (auto byte : packet)
        appendBits(bits, byte, 8);
    const size_t regular = 8 * budget - 2;
    std::vector<Bytes> result;
    size_t pos = 0;
    while (bits.size() - pos > regular - 32) {
        // Leave at least one full L2 word for All-1 (RFC 8724 §8.4.2.1).
        size_t count = regular;
        while (pos + count + 8 > bits.size())
            count -= 8;
        Bits wire{bool(result.size() % 2), false};
        wire.insert(wire.end(), bits.begin() + pos, bits.begin() + pos + count);
        result.push_back(packBits(wire));
        pos += count;
    }
    // Include last-fragment padding in the CRC, then zero-extend that
    // concatenation to an octet (RFC 8724 §8.2.3).
    Bits last{bool(result.size() % 2), true};
    size_t padding = (8 - (34 + bits.size() - pos) % 8) % 8;
    bits.resize(bits.size() + padding, false);
    appendBits(last, uplinkRcs(packBits(bits)), 32);
    last.insert(last.end(), bits.begin() + pos, bits.end());
    result.push_back(packBits(last));
    return result;
}

struct DownlinkFragment {
    enum Kind { Regular, All1, AckReq, SenderAbort };
    Kind kind;
    int window;
    Bits tile;
    uint32_t rcs = 0;

    static std::optional<DownlinkFragment> decode(const Bytes& wire)
    {
        if (wire.empty()) return std::nullopt;
        int window = wire[0] >> 7;
        if (wire.size() == 1) {
            if (wire[0] == 0xc0) return DownlinkFragment{SenderAbort, 1, {}};
            if (!(wire[0] & 0x7f)) return DownlinkFragment{AckReq, window, {}};
            return std::nullopt;
        }
        bool last = wire[0] & 0x40;
        if (last && wire.size() < 6) return std::nullopt;
        DownlinkFragment f{last ? All1 : Regular, window, {}};
        for (size_t i = 2; i < wire.size() * 8; ++i) {
            bool bit = wire[i / 8] & (0x80 >> (i % 8));
            if (last && i < 34) f.rcs = (f.rcs << 1) | bit;
            else f.tile.push_back(bit);
        }
        return f;
    }
};
} // namespace inet::schc
