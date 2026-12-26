// SPDX-License-Identifier: LGPL-3.0-or-later
#pragma once
#include "miot/linklayer/lorawan/PortData.h"
#include "inet/common/InitStages.h"
#include "inet/transportlayer/contract/udp/UdpSocket.h"
#include "inet/networklayer/common/L3AddressResolver.h"
#include "inet/networklayer/common/L3AddressTag_m.h"

namespace inet::lorawan {

// Simulation envelope, little endian. Local timestamps are signed simulation
// ticks, metrics are signed hundredths of dBm and dB. No simulator identifiers.
struct Report {
    int gateway = 0, dr = 0, hz = 0;
    simtime_t timestamp;
    int power = 0, snr = 0;
    Bytes wire;
    L3Address source;

    Packet *packet(bool command) const
    {
        Bytes bytes{uint8_t(command ? 2 : 1), uint8_t(gateway), uint8_t(dr), uint8_t(wire.size())};
        append(bytes, hz, 4);
        append(bytes, timestamp.raw(), 8);
        append(bytes, power, 2);
        append(bytes, snr, 2);
        bytes.insert(bytes.end(), wire.begin(), wire.end());
        return new Packet(command ? "LoRa command" : "LoRa report", makeShared<BytesChunk>(bytes));
    }

    static Report parse(Packet *packet, bool command)
    {
        auto bytes = packet->peekDataAsBytes()->getBytes();
        Report r;
        r.source = packet->getTag<L3AddressInd>()->getSrcAddress();
        delete packet;
        if (bytes.size() <= 20 || bytes[0] != (command ? 2 : 1) || bytes.size() != 20u + bytes[3] || bytes[2] > 5)
            throw cRuntimeError("Malformed LoRa backhaul datagram");
        r.gateway = bytes[1];
        r.dr = bytes[2];
        r.hz = readLe(bytes, 4, 4);
        r.timestamp = SimTime::fromRaw(readLe(bytes, 8, 8));
        r.power = int16_t(readLe(bytes, 16, 2));
        r.snr = int16_t(readLe(bytes, 18, 2));
        r.wire.assign(bytes.begin() + 20, bytes.end());
        return r;
    }
};

class Backhaul : public cSimpleModule {
  protected:
    UdpSocket socket;
    static constexpr int port = 1700;

    int numInitStages() const override { return NUM_INIT_STAGES; }

    void initialize(int stage) override
    {
        if (stage == INITSTAGE_APPLICATION_LAYER) {
            socket.setOutputGate(gate("socketOut"));
            socket.bind(port);
        }
    }
};
} // namespace inet::lorawan
