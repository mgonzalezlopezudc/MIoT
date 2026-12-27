// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/linklayer/schc/Rule30.h"
#include "miot/linklayer/lorawan/PortData.h"

namespace inet::schc {
using namespace omnetpp;
using lorawan::PortData;

// A serialized datagram source at the existing sensor boundary. No IP stack is
// implied: this module is deliberately a first single-frame experiment.
class SchcSensor : public cSimpleModule {
    cMessage *sample = nullptr;
    void initialize() override
    {
        sample = new cMessage("datagram");
        scheduleAt(par("startTime"), sample);
    }
    void handleMessage(cMessage *msg) override
    {
        if (msg != sample) {
            delete msg;
            return;
        }
        auto packet = lorawan::fromHex(par("datagram").stdstringValue());
        auto encoded = compress(packet);
        if (!encoded)
            throw cRuntimeError("Invalid IPv6 UDP datagram");
        EV_INFO << "SCHC input=" << lorawan::hex(packet) << " port=" << encoded->port
                << " residue=" << lorawan::hex(encoded->bytes) << endl;
        send(new PortData(encoded->port, encoded->bytes), "out");
    }
  public:
    ~SchcSensor() override { cancelAndDelete(sample); }
};
Define_Module(SchcSensor);

class SchcSink : public cSimpleModule {
    int delivered = 0;
    void handleMessage(cMessage *msg) override
    {
        auto data = check_and_cast<PortData *>(msg);
        auto packet = decompress(data->port, data->bytes);
        delete data;
        if (!packet)
            throw cRuntimeError("Invalid or unknown SCHC datagram");
        auto expected = lorawan::fromHex(par("expected").stdstringValue());
        if (*packet != expected)
            throw cRuntimeError("Reconstructed IPv6 UDP datagram differs from expected bytes");
        ++delivered;
        EV_INFO << "Verified IPv6 UDP delivery=" << lorawan::hex(*packet) << endl;
    }
    void finish() override { recordScalar("verifiedDatagrams", delivered); }
};
Define_Module(SchcSink);
} // namespace inet::schc
