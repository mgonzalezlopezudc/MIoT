// SPDX-License-Identifier: LGPL-3.0-or-later
#pragma once

#include <omnetpp.h>
#include "miot/linklayer/ble/BlePacket.h"

namespace inet::ble {

// Local commands and events. Data crosses this boundary as start/continuation
// fragments. Neither the handle nor the event number is serialized.
struct BleMessage : omnetpp::cMessage {
    enum Type { ADVERTISE, PASSIVE, ACTIVE, INITIATE, DISCONNECT, UPDATE, SEND,
                COMPLETE, REPORT, CONNECTED, EVENT_END, RECEIVE, CLOSED,
                NETWORK_SEND, NETWORK_RECEIVE, NETWORK_READY, NETWORK_CLOSED, TRANSMITTED };
    Type type;
    int handle;
    Bytes bytes;
    int llid = 2;
    uint16_t event = 0;
    int transmissionId = 0; // local SEND correlation, zero if no TRANSMITTED event requested
    bool success = true;
    BleMessage(Type type, int handle = 0, const Bytes& bytes = {}) :
        cMessage("BLE"), type(type), handle(handle), bytes(bytes) {}
    BleMessage *dup() const override { return new BleMessage(*this); }
};

} // namespace inet::ble
