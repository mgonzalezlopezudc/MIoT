// SPDX-License-Identifier: LGPL-3.0-or-later
#pragma once

#include <array>
#include <cstdint>
#include <optional>
#include <vector>

namespace inet::thread {

using Bytes = std::vector<uint8_t>;

// A bounded MLE profile with one mesh-local registration per child.
// The simulated integrity marker leaves the command and TLVs visible.
struct DiscoveryMessage
{
    enum Command : uint8_t {
        LINK_REQUEST = 0, LINK_ACCEPT = 1, ADVERTISEMENT = 4,
        PARENT_REQUEST = 9, PARENT_RESPONSE = 10, CHILD_ID_REQUEST = 11,
        CHILD_ID_RESPONSE = 12, CHILD_UPDATE_REQUEST = 13, CHILD_UPDATE_RESPONSE = 14
    };
    Command command;
    uint32_t counter;
    uint64_t challenge;
    uint64_t response = 0;
    uint16_t locator = 0; // Source Address TLV
    uint8_t margin = 40;
    uint16_t assigned = 0;
    uint64_t endpoint = 0; // Context 0, mesh-local IID
    uint32_t timeout = 0; // Seconds
    uint8_t mode = 0x0c; // Local profile default. Sleepy children clear the receiver-on-when-idle bit (0x08).

    // Route64 entries for configured router IDs 1, 2 and 3.
    std::array<uint8_t, 3> paths{};
    uint8_t dataVersion = 1, stableVersion = 1;
    Bytes networkData{};
    uint64_t activeTimestamp = 0x10000;
    Bytes networkName{}; // MeshCoP Network Name inside the Active Operational Dataset
    uint64_t pendingTimestamp = 0, pendingActiveTimestamp = 0;
    uint32_t pendingDelayMs = 0;
    Bytes pendingNetworkName{};
    uint32_t partition = 1;
    uint8_t weight = 64, leader = 1;

    Bytes encode(uint32_t context) const;
    static std::optional<DiscoveryMessage> decode(const Bytes& wire, uint32_t context, bool dynamicLeader = false);
};

} // namespace inet::thread
