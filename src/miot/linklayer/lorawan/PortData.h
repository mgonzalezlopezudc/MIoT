// SPDX-License-Identifier: LGPL-3.0-or-later
#pragma once
#include "LoRaWan.h"

namespace inet::lorawan {

class PortData : public omnetpp::cMessage {
  public:
    int port;
    Bytes bytes;
    bool confirmed;
    uint32_t counter;

    PortData(int port, const Bytes &bytes, bool confirmed = false, uint32_t counter = 0)
        : cMessage("LoRaWAN data"), port(port), bytes(bytes), confirmed(confirmed), counter(counter)
    {
    }

    PortData *dup() const override { return new PortData(*this); }
};
} // namespace inet::lorawan
