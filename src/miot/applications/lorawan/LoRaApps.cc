// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/linklayer/lorawan/PortData.h"
#include "miot/physicallayer/wireless/lora/LoRaRadio.h"
#include <sstream>

namespace inet::lorawan {

class LoRaApplication : public cSimpleModule {
    int delivered = 0;

  protected:
    void handleMessage(cMessage *msg) override
    {
        auto data = check_and_cast<PortData *>(msg);
        ++delivered;
        EV_INFO << "Delivery port=" << data->port << " bytes=" << hex(data->bytes) << " counter=" << data->counter
                << " time=" << simTime() << endl;
        delete data;
    }

    void finish() override { recordScalar("deliveries", delivered); }
};

Define_Module(LoRaApplication);

class LoRaSensor : public LoRaApplication {
    cMessage *sample = nullptr;
    int sent = 0;

    void initialize() override
    {
        sample = new cMessage("reading");
        if (par("count").intValue() > 0)
            scheduleAt(par("startTime"), sample);
    }

    void handleMessage(cMessage *msg) override
    {
        if (msg != sample)
            LoRaApplication::handleMessage(msg);
        else {
            send(new PortData(par("port"), fromHex(par("payload").stdstringValue()), par("confirmed")), "out");
            if (++sent < par("count").intValue())
                scheduleAfter(par("interval"), sample);
        }
    }

  public:
    ~LoRaSensor() override { cancelAndDelete(sample); }
};

Define_Module(LoRaSensor);

// An independent on-air peer. Each entry supplies the complete physical
// payload, including the marker. It never consults a session or MAC timer.
class LoRaSource : public cSimpleModule {
    std::istringstream input;
    cMessage *timer = nullptr;

    void next()
    {
        std::string time;
        if (input >> time)
            scheduleAt(SimTime::parse(time.c_str()), timer);
    }

    void initialize() override
    {
        timer = new cMessage("scripted transmission");
        input.str(par("script").stdstringValue());
        next();
    }

    void handleMessage(cMessage *msg) override
    {
        int hz, dr;
        std::string data;
        if (!(input >> hz >> dr >> data))
            throw cRuntimeError("Expected time frequencyHz DR hexBytes");
        send(new AirPacket(fromHex(data), hz, dr, par("downlink"), par("power")), "out");
        next();
    }

  public:
    ~LoRaSource() override { cancelAndDelete(timer); }
};

Define_Module(LoRaSource);
} // namespace inet::lorawan
