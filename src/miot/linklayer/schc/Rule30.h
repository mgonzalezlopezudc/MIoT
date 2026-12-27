// SPDX-License-Identifier: LGPL-3.0-or-later
#pragma once
#include <cstdint>
#include <optional>
#include <vector>

namespace inet::schc {
using Bytes = std::vector<uint8_t>;
struct Encoded { int port; Bytes bytes; };
// Only complete, checksum-valid IPv6/UDP datagrams are accepted. RuleID is
// carried by the LoRaWAN port, not repeated in bytes.
std::optional<Encoded> compress(const Bytes& packet);
std::optional<Bytes> decompress(int port, const Bytes& bytes);
} // namespace inet::schc
