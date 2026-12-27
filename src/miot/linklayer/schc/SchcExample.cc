// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/linklayer/schc/Rule30.h"
#include "miot/linklayer/lorawan/PortData.h"
#include <memory>

namespace inet::schc {
using namespace omnetpp;
using lorawan::PortData;

// A serialized datagram source at the existing sensor boundary. No IP stack is
// implied: this module is deliberately a first single-frame experiment.
class SchcSensor : public cSimpleModule {
    cMessage *sample = nullptr;
    std::unique_ptr<Context> context;
    bool first = true;
    uint64_t nextRequestId = 0;
    void initialize() override
    {
        auto rules = par("rules").stdstringValue();
        context = std::make_unique<Context>(rules.empty() ? defaultContext() : Context::parse(rules));
        sample = new cMessage("datagram");
        scheduleAt(par("startTime"), sample);
    }
    void handleMessage(cMessage *msg) override
    {
        if (msg != sample) {
            if (auto result = dynamic_cast<lorawan::PortDataResult *>(msg))
                EV_INFO << "SCHC MAC result request=" << result->requestId << " sizeRejected=" << result->sizeRejected
                        << " budget=" << result->applicationBudget << " counter=" << result->counter << endl;
            delete msg;
            return;
        }
        auto packet = lorawan::fromHex(par(first ? "datagram" : "nextDatagram").stdstringValue());
        auto encoded = context->compress(packet, Direction::Uplink);
        if (!encoded)
            throw cRuntimeError("Invalid IPv6 UDP datagram");
        EV_INFO << "SCHC input=" << lorawan::hex(packet) << " port=" << encoded->port
                << " residue=" << lorawan::hex(encoded->bytes) << endl;
        auto request = new PortData(encoded->port, encoded->bytes);
        request->requestStatus = true;
        request->requestId = nextRequestId++;
        send(request, "out");
        if (first && !par("nextDatagram").stdstringValue().empty()) {
            first = false;
            scheduleAt(simTime() + par("interval"), sample);
        }
    }
  public:
    ~SchcSensor() override { cancelAndDelete(sample); }
};
Define_Module(SchcSensor);

class SchcSink : public cSimpleModule {
    int delivered = 0;
    std::unique_ptr<Context> context;
    void initialize() override {
        auto rules = par("rules").stdstringValue();
        context = std::make_unique<Context>(rules.empty() ? defaultContext() : Context::parse(rules));
    }
    void handleMessage(cMessage *msg) override
    {
        auto data = check_and_cast<PortData *>(msg);
        auto packet = context->decompress(data->port, data->bytes, Direction::Uplink);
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
