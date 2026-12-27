// SPDX-License-Identifier: LGPL-3.0-or-later
#include "Rule30.h"
#include <algorithm>
#include <cstddef>

namespace inet::schc {
namespace {
constexpr uint8_t source[] = {0x20, 1, 0x0d, 0xb8, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1};
constexpr uint8_t destination[] = {0x20, 1, 0x0d, 0xb8, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2};

unsigned word(const Bytes& p, size_t i)
{
    return (unsigned(p[i]) << 8) | p[i + 1];
}

void setWord(Bytes& p, size_t i, unsigned n)
{
    p[i] = n >> 8;
    p[i + 1] = n;
}

// IPv6 pseudo-header and UDP bytes, including the transmitted checksum.
bool valid(const Bytes& p)
{
    if (p.size() < 48 || p.size() > 65575 || (p[0] >> 4) != 6 || p[6] != 17 ||
        word(p, 4) != p.size() - 40 || word(p, 44) != p.size() - 40 || word(p, 46) == 0)
        return false;
    uint32_t sum = 17 + word(p, 44);
    for (size_t i = 8; i < 40; i += 2)
        sum += word(p, i);
    for (size_t i = 40; i + 1 < p.size(); i += 2)
        sum += word(p, i);
    if ((p.size() - 40) % 2)
        sum += unsigned(p.back()) << 8;
    while (sum >> 16)
        sum = (sum & 0xffff) + (sum >> 16);
    return sum == 0xffff;
}
} // namespace

std::optional<Encoded> compress(const Bytes& p)
{
    if (!valid(p))
        return std::nullopt;
    if (p[0] != 0x60 || p[1] || p[2] || p[3] || p[7] != 64 ||
        !std::equal(source, source + 16, p.begin() + 8) ||
        !std::equal(destination, destination + 16, p.begin() + 24) ||
        word(p, 40) != 61616 || word(p, 42) != 61617)
        return Encoded{22, p};
    return Encoded{30, Bytes(p.begin() + 46, p.end())};
}

std::optional<Bytes> decompress(int port, const Bytes& bytes)
{
    if (port == 22)
        return valid(bytes) ? std::optional<Bytes>(bytes) : std::nullopt;
    if (port != 30 || bytes.size() < 2 || bytes.size() > 65529)
        return std::nullopt;
    Bytes p(46, 0);
    p[0] = 0x60;
    p[6] = 17;
    p[7] = 64;
    std::copy(source, source + 16, p.begin() + 8);
    std::copy(destination, destination + 16, p.begin() + 24);
    setWord(p, 4, bytes.size() + 6);
    setWord(p, 44, bytes.size() + 6);
    setWord(p, 40, 61616);
    setWord(p, 42, 61617);
    p.insert(p.end(), bytes.begin(), bytes.end());
    return valid(p) ? std::optional<Bytes>(p) : std::nullopt;
}
} // namespace inet::schc
