// SPDX-License-Identifier: LGPL-3.0-or-later
#pragma once

#include "miot/linklayer/schc/DownlinkFragment.h"

namespace inet::schc {

// One assembly per downlink FPort. The caller manages the inactivity timer
// and calls reset() on expiry. Wire bytes exclude the outer FPort RuleID.
class MulticastReceiver {
    Bits assembled;

  public:
    size_t bufferedBits() const { return assembled.size(); }
    void reset() { assembled.clear(); }

    std::optional<Bytes> receive(const Bytes& wire)
    {
        if (wire.empty()) return std::nullopt;
        const bool last = (wire[0] & 0x80) != 0;
        if (wire.size() == 1) {
            // No-ACK has no W or ACK-REQ. Sender-Abort is All-1 with
            // only the profile's zero padding after the FCN.
            if (wire[0] == 0x80) reset();
            return std::nullopt;
        }
        // Every tile contains at least one L2 word. An All-1 additionally
        // carries a 32-bit RCS; shorter messages are malformed.
        if (last && wire.size() < 6)
            return std::nullopt;
        if (wire.size() > maxDownlinkBytes + 5) {
            reset();
            return std::nullopt;
        }

        uint32_t rcs = 0;
        size_t payloadStart = last ? 33 : 1;
        if (last)
            for (size_t i = 1; i < 33; ++i)
                rcs = (rcs << 1) | bool(wire[i / 8] & (0x80 >> (i % 8)));
        const size_t payloadBits = wire.size() * 8 - payloadStart;
        if (assembled.size() + payloadBits > maxDownlinkBytes * 8 + 7) {
            reset();
            return std::nullopt;
        }
        for (size_t i = payloadStart; i < wire.size() * 8; ++i)
            assembled.push_back(wire[i / 8] & (0x80 >> (i % 8)));
        if (!last) return std::nullopt;

        // The original SCHC packet is byte-aligned in this implementation.
        // CRC covers the final padding too, then zero extension to a byte.
        const size_t padding = assembled.size() % 8;
        bool valid = payloadBits >= padding + 8 &&
                     assembled.size() - padding <= maxDownlinkBytes * 8 &&
                     uplinkRcs(packBits(assembled)) == rcs;
        for (size_t i = assembled.size() - padding; valid && i < assembled.size(); ++i)
            valid = !assembled[i];
        std::optional<Bytes> packet;
        if (valid) {
            assembled.resize(assembled.size() - padding);
            packet = packBits(assembled);
        }
        reset();
        return packet;
    }
};

} // namespace inet::schc
