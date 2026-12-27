// SPDX-License-Identifier: LGPL-3.0-or-later
#pragma once

#include <cstdint>
#include <optional>
#include <vector>

namespace inet::thread {

using Bytes = std::vector<uint8_t>;

// The first profile has one provisioned Leader and one always-listening child.
// The simulated integrity marker leaves the command and TLVs visible.
struct DiscoveryMessage
{
    enum Command : uint8_t { PARENT_REQUEST = 9, PARENT_RESPONSE = 10 };
    Command command;
    uint32_t counter;
    uint64_t challenge;
    uint64_t response = 0;
    uint16_t locator = 0;

    Bytes encode(uint32_t context) const;
    static std::optional<DiscoveryMessage> decode(const Bytes& wire, uint32_t context);
};

} // namespace inet::thread
