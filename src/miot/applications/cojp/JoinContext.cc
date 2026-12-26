// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/applications/cojp/JoinContext.h"
#include <algorithm>
#include <stdexcept>

namespace inet::cojp {

namespace {
void append(Bytes& bytes, uint64_t value, int octets)
{
    while (octets--)
        bytes.push_back(value >> (octets * 8));
}

Bytes optionFor(uint64_t identity, uint64_t sequence)
{
    int length = 1;
    while ((sequence >> (8 * length)) != 0)
        ++length;
    // RFC 8613 section 6.1. Empty kid, EUI-64 kid context, minimal Partial IV.
    Bytes option{uint8_t(0x18 | length)};
    append(option, sequence, length);
    option.push_back(8);
    append(option, identity, 8);
    return option;
}

void appendKey(Bytes& inner, uint8_t index, uint8_t usage)
{
    if (index >= 24)
        inner.push_back(0x18);
    inner.insert(inner.end(), {index, usage, 0x50});
    // RFC 9031 Table 6. Represent the 16-byte key by its modeled index.
    inner.insert(inner.end(), 16, index);
}

bool readKey(const Bytes& inner, size_t& pos, uint8_t usage, uint8_t& index)
{
    if (pos >= inner.size())
        return false;
    bool extended = inner[pos] == 0x18;
    pos += extended;
    if (inner.size() - pos < 19)
        return false;
    index = inner[pos++];
    if (!index || extended != (index >= 24) || inner[pos++] != usage || inner[pos++] != 0x50)
        return false;
    for (int i = 0; i < 16; ++i)
        if (inner[pos++] != index)
            return false;
    return true;
}
}

uint64_t simulationMarker(const Bytes& bytes, uint64_t seed)
{
    for (uint8_t octet : bytes)
        seed = (seed ^ octet) * UINT64_C(1099511628211);
    return seed;
}

void JoinContext::provision(uint64_t eui, uint32_t contextGeneration, uint16_t pan)
{
    identity = eui;
    generation = contextGeneration;
    panId = pan;
}

Bytes JoinContext::protect(Bytes inner, uint64_t sequence, bool response) const
{
    Bytes binding = optionFor(identity, sequence);
    if (response)
        binding.insert(binding.end(), {'J', 'R', 'C'});
    append(inner, simulationMarker(inner, simulationMarker(binding, generation)), 8);
    return inner;
}

Bytes JoinContext::request() const
{
    // Inner POST, Uri-Path "j", payload marker, CBOR {5: h'PAN'}.
    return {2, 0xb1, 'j', 0xff, 0xa1, 5, 0x42, uint8_t(panId >> 8), uint8_t(panId)};
}

JoinContext::Request JoinContext::start()
{
    if (sender == (UINT64_C(1) << 40) - 1)
        throw std::overflow_error("CoJP sender sequence exhausted");
    pending = ++sender;
    return {optionFor(identity, sender), protect(request(), sender, false)};
}

JoinContext::Result JoinContext::accept(const Bytes& option, const Bytes& payload)
{
    if (option.empty())
        return Result::INVALID;
    size_t length = option[0] & 7;
    if (!length || length > 5 || option.size() != length + 10)
        return Result::INVALID;
    uint64_t sequence = 0;
    for (size_t i = 1; i <= length; ++i)
        sequence = (sequence << 8) | option[i];
    if (option != optionFor(identity, sequence) || payload != protect(request(), sequence, false))
        return Result::INVALID;
    // Single outstanding exchange per pledge. The replay window is one request.
    if (sequence <= highestReceived)
        return Result::REPLAY;
    highestReceived = sequence;
    return Result::ACCEPTED;
}

Bytes JoinContext::response(Keys keys, const Bytes& registrarAddress) const
{
    // Inner 2.04 and CBOR Configuration {2: [K1, K2], 4: JRC IPv6}.
    // The key descriptions are groups in a flat array (RFC 9031 section 8.4.3).
    Bytes inner{68, 0xff, 0xa2, 2, 0x86};
    appendKey(inner, keys.beacon, 6);
    appendKey(inner, keys.data, 12);
    inner.insert(inner.end(), {4, 0x50});
    inner.insert(inner.end(), registrarAddress.begin(), registrarAddress.end());
    return protect(inner, highestReceived, true);
}

std::optional<JoinContext::Configuration> JoinContext::verify(const Bytes& payload)
{
    if (!pending || payload.size() < 8)
        return {};
    Bytes inner(payload.begin(), payload.end() - 8);
    if (payload != protect(inner, *pending, true))
        return {};
    pending.reset(); // Empty response option binds this single use to the request.
    const Bytes prefix{68, 0xff, 0xa2, 2, 0x86};
    if (inner.size() < prefix.size() || !std::equal(prefix.begin(), prefix.end(), inner.begin()))
        return {};
    size_t pos = prefix.size();
    Keys keys;
    if (!readKey(inner, pos, 6, keys.beacon) || !readKey(inner, pos, 12, keys.data) ||
            keys.beacon == keys.data || inner.size() - pos != 18 || inner[pos] != 4 || inner[pos + 1] != 0x50)
        return {};
    return Configuration{keys, Bytes(inner.begin() + pos + 2, inner.end())};
}

} // namespace inet::cojp
