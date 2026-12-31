// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/linklayer/schc/UplinkFragment.h"
#include <algorithm>
#include <stdexcept>

namespace inet::schc {

namespace {
constexpr int TILES = 63;
constexpr int TILE_BYTES = uplinkTileBytes;
constexpr int WINDOWS = 4;
constexpr int ALL_1 = 63;

bool validWindow(int window)
{
    return window >= 0 && window < WINDOWS;
}

// This sender keeps every regular fragment inside one window. The final
// tile travels only in All-1, so all regular tiles are exactly ten bytes.
bool regularSize(int fcn, size_t size)
{
    return fcn >= 0 && fcn < ALL_1 && size > 0 && size % TILE_BYTES == 0 &&
           size / TILE_BYTES <= static_cast<size_t>(fcn + 1);
}
} // namespace

uint32_t uplinkRcs(const Bytes& fullPacket)
{
    // RFC 8724 section 8.2.3. The byte-aligned LoRaWAN profile has no
    // extra last-tile padding. Include the inner RuleID in the CRC-32.
    uint32_t crc = 0xffffffff;
    for (uint8_t octet : fullPacket) {
        crc ^= octet;
        for (int bit = 0; bit < 8; ++bit)
            crc = (crc >> 1) ^ ((crc & 1) ? 0xedb88320U : 0);
    }
    return ~crc;
}

std::vector<UplinkFragment> fragmentUplink(const Bytes& fullPacket, int budget)
{
    static_assert(maxUplinkBytes == WINDOWS * TILES * TILE_BYTES);
    if (fullPacket.empty() || fullPacket.size() > maxUplinkBytes)
        throw std::invalid_argument("SCHC uplink requires 1..2520 bytes including the inner RuleID");
    int last = (int(fullPacket.size()) - 1) / TILE_BYTES;
    int tail = int(fullPacket.size()) - last * TILE_BYTES;
    if (budget < 5 + tail || (last && budget < 1 + TILE_BYTES))
        throw std::invalid_argument("SCHC uplink budget too small for a tile");
    std::vector<UplinkFragment> result;
    for (int i = 0; i < last; ) {
        // Send the tile numbered zero separately at a window boundary.
        // Its payload distinguishes this All-0 from an empty ACK Request.
        int fcn = TILES - 1 - i % TILES;
        int count = std::min({(budget - 1) / TILE_BYTES, last - i, std::max(fcn, 1)});
        auto start = fullPacket.begin() + i * TILE_BYTES;
        result.push_back({UplinkFragment::Regular, i / TILES, fcn,
                          Bytes(start, start + count * TILE_BYTES)});
        i += count;
    }
    result.push_back({UplinkFragment::All1, last / TILES, ALL_1,
                      Bytes(fullPacket.end() - tail, fullPacket.end()), uplinkRcs(fullPacket)});
    return result;
}

Bytes UplinkFragment::encode() const
{
    if (kind == SenderAbort && payload.empty())
        return {0xff};
    if (!validWindow(window))
        throw std::invalid_argument("Invalid SCHC uplink window");
    if (kind == AckReq && payload.empty())
        return {uint8_t(window << 6)};
    Bytes wire;
    if (kind == Regular && regularSize(fcn, payload.size()))
        wire.push_back(uint8_t(window << 6 | fcn));
    else if (kind == All1 && payload.size() <= TILE_BYTES) {
        wire.push_back(uint8_t(window << 6 | ALL_1));
        for (int shift = 24; shift >= 0; shift -= 8)
            wire.push_back(uint8_t(rcs >> shift));
    }
    else
        throw std::invalid_argument("Invalid SCHC uplink fragment");
    wire.insert(wire.end(), payload.begin(), payload.end());
    return wire;
}

std::optional<UplinkFragment> UplinkFragment::decode(const Bytes& wire)
{
    if (wire.empty())
        return std::nullopt;
    int window = wire[0] >> 6, fcn = wire[0] & ALL_1;
    if (wire.size() == 1) {
        if (fcn == 0)
            return UplinkFragment{AckReq, window, fcn, {}};
        if (wire[0] == 0xff)
            return UplinkFragment{SenderAbort, window, fcn, {}};
        return std::nullopt;
    }
    if (fcn == ALL_1 && wire.size() >= 5 && wire.size() <= 5 + TILE_BYTES) {
        uint32_t rcs = 0;
        for (int i = 1; i <= 4; ++i)
            rcs = (rcs << 8) | wire[i];
        return UplinkFragment{All1, window, fcn, Bytes(wire.begin() + 5, wire.end()), rcs};
    }
    if (!regularSize(fcn, wire.size() - 1))
        return std::nullopt;
    return UplinkFragment{Regular, window, fcn, Bytes(wire.begin() + 1, wire.end())};
}

Bytes UplinkAck::encode() const
{
    if (abort)
        return {0xff, 0xff};
    if (!validWindow(window))
        throw std::invalid_argument("Invalid SCHC ACK window");
    if (complete)
        return {uint8_t(window << 6 | 0x20)};
    if (received.size() != TILES)
        throw std::invalid_argument("SCHC ACK requires a 63-bit bitmap");
    // RFC 8724 section 8.3.2.1: remove only a suffix of ones, stopping
    // on a byte boundary. An uncompressed bitmap has six zero pad bits.
    int used = TILES;
    while (used && received[used - 1])
        --used;
    Bytes wire((3 + used + 7) / 8, 0);
    wire[0] = uint8_t(window << 6);
    for (int i = 0; i < TILES && (i + 3) / 8 < int(wire.size()); ++i)
        if (received[i])
            wire[(i + 3) / 8] |= 0x80 >> ((i + 3) % 8);
    return wire;
}

std::optional<UplinkAck> UplinkAck::decode(const Bytes& wire)
{
    if (wire.empty() || wire.size() > 9)
        return std::nullopt;
    if (wire == Bytes{0xff, 0xff})
        return UplinkAck{3, false, {}, true};
    int window = wire[0] >> 6;
    if (wire[0] & 0x20) {
        if (wire.size() != 1 || (wire[0] & 0x1f))
            return std::nullopt;
        return UplinkAck{window, true, {}};
    }
    if (wire.size() == 9 && (wire.back() & 0x3f))
        return std::nullopt;
    std::vector<bool> received(TILES, true);
    for (int i = 0; i < TILES && (i + 3) / 8 < int(wire.size()); ++i)
        received[i] = wire[(i + 3) / 8] & (0x80 >> ((i + 3) % 8));
    return UplinkAck{window, false, received};
}

} // namespace inet::schc
