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
    bool requestStatus = false;
    uint64_t requestId = 0;

    PortData(int port, const Bytes &bytes, bool confirmed = false, uint32_t counter = 0)
        : cMessage("LoRaWAN data"), port(port), bytes(bytes), confirmed(confirmed), counter(counter)
    {
    }

    PortData *dup() const override { return new PortData(*this); }
};
// Report size rejection or completion of attempts and receive windows.
// Completion does not imply delivery; stalled joins and exhausted counters
// do not resolve the request.
class PortDataResult : public omnetpp::cMessage {
  public:
    uint64_t requestId;
    bool sizeRejected;
    int applicationBudget;
    uint32_t counter;
    PortDataResult(uint64_t requestId, bool sizeRejected, int budget, uint32_t counter)
        : cMessage("LoRaWAN data result"), requestId(requestId), sizeRejected(sizeRejected),
          applicationBudget(budget), counter(counter) {}
    PortDataResult *dup() const override { return new PortDataResult(*this); }
};
} // namespace inet::lorawan
