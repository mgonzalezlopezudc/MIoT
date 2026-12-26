// SPDX-License-Identifier: LGPL-3.0-or-later
#pragma once

#include <omnetpp.h>

namespace inet::lorawan {

struct LoRaMode {
    int sf;
    int sensitivityDbm;

    static LoRaMode at(int dr)
    {
        // Illustrative 125 kHz thresholds, no capture or inter-SF penalty.
        static constexpr LoRaMode modes[] = {{12, -137}, {11, -134}, {10, -132}, {9, -129}, {8, -126}, {7, -123}};
        if (dr < 0 || dr > 5)
            throw omnetpp::cRuntimeError("Unsupported LoRa data rate DR%d", dr);
        return modes[dr];
    }

    omnetpp::simtime_t symbol() const { return omnetpp::SimTime(8 << sf, omnetpp::SIMTIME_US); }

    omnetpp::simtime_t preamble() const { return symbol() * 49 / 4; }

    omnetpp::simtime_t airtime(int bytes, bool downlink) const
    {
        if (bytes < 1 || bytes > 255)
            throw omnetpp::cRuntimeError("Invalid LoRa payload length %d", bytes);
        // SX1276 explicit header, CR 4/5. Optimize long symbols at SF11 and SF12.
        int bits = 8 * bytes - 4 * sf + 28 + (downlink ? 0 : 16);
        int block = 4 * (sf - (sf >= 11 ? 2 : 0));
        int groups = bits > 0 ? (bits + block - 1) / block : 0;
        return preamble() + symbol() * (8 + 5 * groups);
    }
};
} // namespace inet::lorawan
