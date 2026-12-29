// SPDX-License-Identifier: LGPL-3.0-or-later

#pragma once

#include <cstdint>
#include <optional>
#include <vector>

namespace inet::matter {

enum class Op : uint8_t { Read = 2, Report = 5, Invoke = 8, Response = 9 };

struct Interaction {
    Op op;
    uint16_t endpoint = 1;
    uint8_t command = 0;
    bool on = false;
    uint32_t dataVersion = 0;
};

// Encodes one concrete OnOff path. Invalid endpoints, commands, or opcodes
// throw std::invalid_argument.
std::vector<uint8_t> encode(const Interaction& interaction);

// Accepts the documented single-path subset, including any 32-bit report
// data version. Unsupported fields, ordering, and encodings are rejected.
std::optional<Interaction> decode(Op op, const std::vector<uint8_t>& payload);

} // namespace inet::matter
