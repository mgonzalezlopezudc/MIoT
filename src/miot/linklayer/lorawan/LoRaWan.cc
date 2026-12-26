// SPDX-License-Identifier: LGPL-3.0-or-later
#include "LoRaWan.h"
#include <algorithm>
#include <charconv>

namespace inet::lorawan {
using omnetpp::cRuntimeError;

Bytes fromHex(const std::string &text)
{
    if (text.size() % 2)
        throw cRuntimeError("Expected pairs of hexadecimal digits");
    Bytes result;
    for (size_t i = 0; i < text.size(); i += 2) {
        uint8_t value;
        auto end = text.data() + i + 2;
        auto parsed = std::from_chars(end - 2, end, value, 16);
        if (parsed.ec != std::errc() || parsed.ptr != end)
            throw cRuntimeError("Invalid hex payload");
        result.push_back(value);
    }
    return result;
}

std::string hex(const Bytes &data)
{
    static const char digits[] = "0123456789abcdef";
    std::string result;
    for (auto byte : data) {
        result += digits[byte >> 4];
        result += digits[byte & 15];
    }
    return result;
}

void append(Bytes &data, uint64_t value, int width)
{
    for (int i = 0; i < width; ++i) {
        data.push_back(value & 255);
        value >>= 8;
    }
}

uint64_t readLe(const Bytes &data, size_t offset, int width)
{
    uint64_t value = 0;
    for (int i = width - 1; i >= 0; --i)
        value = (value << 8) | data.at(offset + i);
    return value;
}

// A deterministic simulation marker. Payloads remain visible. This does not
// implement AES, CMAC or key derivation and must never protect real data.
static uint32_t marker(const Bytes &data, uint32_t context, uint32_t counter = 0)
{
    uint32_t value = 2166136261u;
    auto mix = [&](uint8_t b) { value = (value ^ b) * 16777619u; };
    for (auto word : {context, counter})
        for (int i = 0; i < 32; i += 8)
            mix(word >> i);
    for (auto b : data)
        mix(b);
    return value;
}

static uint32_t integrity(const Bytes &body, Keys keys, int port, uint32_t counter)
{
    // Bind modeled application plaintext to its key context as well.
    return marker(body, port > 0 ? marker(body, keys.application) ^ keys.network : keys.network, counter);
}

Bytes Frame::encode(Keys keys, int dr) const
{
    if (options.size() > 15 || port < -1 || port > 223 || (port < 0) != payload.empty() || (port == 0 && !options.empty()) ||
        (down && adrAckReq) || (!down && pending) ||
        7 + options.size() + (port >= 0) + payload.size() > size_t(Settings::macLimit(dr)))
        throw cRuntimeError("Invalid LoRaWAN frame or regional payload limit exceeded");
    Bytes data;
    data.push_back((confirmed ? 0x80 : 0x40) | (down << 5));
    append(data, address, 4);
    data.push_back((adr << 7) | (adrAckReq << 6) | (ack << 5) | (pending << 4) | options.size());
    append(data, counter, 2);
    data.insert(data.end(), options.begin(), options.end());
    if (port >= 0) {
        data.push_back(port);
        data.insert(data.end(), payload.begin(), payload.end());
    }
    append(data, integrity(data, keys, port, counter), 4);
    return data;
}

std::optional<Frame> Frame::decode(const Bytes &data, Keys keys, int dr, bool down, uint64_t next, bool allowRepeat)
{
    if (data.size() < 12 || data.size() > size_t(Settings::macLimit(dr) + 5) ||
        (data[0] != (down ? 0x60 : 0x40) && data[0] != (down ? 0xa0 : 0x80)))
        return {};
    Frame f;
    f.down = down;
    f.confirmed = data[0] & 0x80;
    f.address = readLe(data, 1, 4);
    auto flags = data[5];
    f.adr = flags & 128;
    f.adrAckReq = !down && (flags & 64);
    f.ack = flags & 32;
    f.pending = down && (flags & 16);
    size_t pos = 8 + (flags & 15), end = data.size() - 4;
    if (pos > end || pos + 1 == end)
        return {};
    f.options.assign(data.begin() + 8, data.begin() + pos);
    if (pos < end) {
        f.port = data[pos++];
        if (f.port > 223 || (f.port == 0 && !f.options.empty()))
            return {};
        f.payload.assign(data.begin() + pos, data.begin() + end);
    }
    uint64_t low = readLe(data, 6, 2);
    uint64_t candidate = (next & ~0xffffULL) | low;
    if (candidate < next)
        candidate += 65536;
    Bytes body(data.begin(), data.begin() + end);
    auto valid = [&](uint64_t value) { return value < counterLimit && integrity(body, keys, f.port, value) == readLe(data, end, 4); };
    if (allowRepeat && !down && next && low == ((next - 1) & 65535) && valid(next - 1))
        f.counter = next - 1;
    else if (valid(candidate))
        f.counter = candidate;
    else
        return {};
    return f;
}

Bytes JoinRequest::encode(uint32_t root) const
{
    Bytes data{0};
    append(data, joinEui, 8);
    append(data, deviceEui, 8);
    append(data, nonce, 2);
    append(data, marker(data, root), 4);
    return data;
}

std::optional<JoinRequest> JoinRequest::decode(const Bytes &data, uint32_t root)
{
    if (data.size() != 23 || data[0] != 0 || marker(Bytes(data.begin(), data.end() - 4), root) != readLe(data, 19, 4))
        return {};
    return JoinRequest{readLe(data, 1, 8), readLe(data, 9, 8), uint16_t(readLe(data, 17, 2))};
}

Bytes JoinAccept::encode(uint32_t root) const
{
    if (nonce >= 1 << 24 || netId >= 1 << 24 || offset < 0 || offset > 5 || rx2Rate < 0 || rx2Rate > 5 || delay < 0 || delay > 15 ||
        (!channels.empty() && channels.size() != 16))
        throw cRuntimeError("Invalid Join Accept");
    Bytes data{0x20};
    append(data, nonce, 3);
    append(data, netId, 3);
    append(data, address, 4);
    data.push_back((offset << 4) | rx2Rate);
    data.push_back(delay);
    data.insert(data.end(), channels.begin(), channels.end());
    append(data, marker(data, root), 4);
    return data;
}

std::optional<JoinAccept> JoinAccept::decode(const Bytes &data, uint32_t root)
{
    if ((data.size() != 17 && data.size() != 33) || data[0] != 0x20 ||
        marker(Bytes(data.begin(), data.end() - 4), root) != readLe(data, data.size() - 4, 4))
        return {};
    JoinAccept a;
    a.nonce = readLe(data, 1, 3);
    a.netId = readLe(data, 4, 3);
    a.address = readLe(data, 7, 4);
    a.offset = (data[11] >> 4) & 7;
    a.rx2Rate = data[11] & 15;
    a.delay = std::max(1, data[12] & 15);
    if (a.offset > 5 || a.rx2Rate > 5)
        return {};
    a.channels.assign(data.begin() + 13, data.end() - 4);
    return a;
}

Keys JoinAccept::session(uint32_t root, uint16_t devNonce) const
{
    Bytes context;
    append(context, nonce, 3);
    append(context, netId, 3);
    append(context, devNonce, 2);
    return {marker(context, root, 1), marker(context, root, 2)};
}

Settings JoinAccept::settings(int joinRate) const
{
    Settings s;
    s.rate = joinRate;
    s.offset = offset;
    s.rx2Rate = rx2Rate;
    s.delay = std::max(1, delay);
    s.addChannels(channels);
    return s;
}
} // namespace inet::lorawan
