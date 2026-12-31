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
    // Server-side identity is explicit; counters and ports are not identities.
    uint32_t deviceAddress = 0;
    uint64_t sessionGeneration = 0;
    bool requestStatus = false;
    bool requestStart = false;
    uint64_t requestId = 0;

    PortData(int port, const Bytes &bytes, bool confirmed = false, uint32_t counter = 0)
        : cMessage("LoRaWAN data"), port(port), bytes(bytes), confirmed(confirmed), counter(counter)
    {
    }

    PortData *dup() const override { return new PortData(*this); }
};
// Only this request may open Class A windows without application data.
class OpportunityUplink : public PortData {
  public:
    OpportunityUplink() : PortData(-1, {}) {}
    OpportunityUplink *dup() const override { return new OpportunityUplink(*this); }
};
// Sent only to applications that opt into session notifications. The server
// assigns its generation after accepting the first uplink with the new keys.
class PortSessionEstablished : public omnetpp::cMessage {
  public:
    uint32_t address;
    uint64_t deviceEui;
    uint32_t joinNonce;
    uint64_t generation;
    PortSessionEstablished(uint32_t address, uint64_t deviceEui, uint32_t joinNonce, uint64_t generation)
        : cMessage("LoRaWAN session established"), address(address), deviceEui(deviceEui),
          joinNonce(joinNonce), generation(generation) {}
    PortSessionEstablished *dup() const override { return new PortSessionEstablished(*this); }
};
// Optional notification when the first actual attempt begins.
class PortDataStarted : public omnetpp::cMessage {
  public:
    uint64_t requestId;
    explicit PortDataStarted(uint64_t requestId) : cMessage("LoRaWAN data started"), requestId(requestId) {}
    PortDataStarted *dup() const override { return new PortDataStarted(*this); }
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
