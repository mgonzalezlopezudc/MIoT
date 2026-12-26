// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/applications/ble/BleHost.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>

namespace inet::showcases {

using namespace omnetpp;
using namespace ble;

static std::string grams(double mass)
{
    std::ostringstream stream;
    stream << std::fixed << std::setprecision(1) << mass << " g";
    return stream.str();
}

// Both connected applications discover and subscribe to the MIoT characteristic.
// Only the Peripheral takes measurements. Its clock runs independently of the link.
class InstrumentHost : public BleHost
{
  private:
    cMessage *sampleTimer = nullptr;
    simtime_t period;
  protected:
    std::string display;
    virtual void sample() = 0;

    void initialize() override
    {
        BleHost::initialize();
        if (par("application").stdstringValue() == "sensor") {
            period = par("period");
            if (period <= 0)
                throw cRuntimeError("Measurement period must be positive");
            sampleTimer = new cMessage("report reading");
            scheduleAt(par("firstReport"), sampleTimer);
        }
    }

    void handleMessage(cMessage *msg) override
    {
        if (msg == sampleTimer) {
            sample();
            scheduleAfter(period, sampleTimer);
        }
        else
            BleHost::handleMessage(msg);
    }

    void refreshDisplay() const override
    {
        getParentModule()->getDisplayString().setTagArg("t", 0, display.c_str());
    }

  public:
    ~InstrumentHost() override { cancelAndDelete(sampleTimer); }
};

class CadenceHost : public InstrumentHost
{
    cMessage *pulse = nullptr;
    uint16_t turns = 0, ticks = 0;
    bool previous = false;
    cOutVector crank{"crank"}, sentCount{"sentCount"}, receivedCount{"receivedCount"};
    cOutVector eventTime{"crankTicks"}, rpm{"rpm"};

    void initialize() override
    {
        InstrumentHost::initialize();
        if (par("application").stdstringValue() == "sensor") {
            pulse = new cMessage("crank revolution");
            scheduleAt(par("firstTurn"), pulse);
        }
    }

    void handleMessage(cMessage *msg) override
    {
        if (msg != pulse)
            return InstrumentHost::handleMessage(msg);
        turns++;
        // Use the last physical turn, even when several reports carry that same turn.
        ticks = static_cast<uint16_t>(std::lround((simTime().dbl() + par("clockOffset").doubleValue()) * 1024));
        crank.record(turns);
        display = std::to_string(turns) + " revolutions";
        bool sprint = simTime() >= simtime_t(par("sprintStart")) && simTime() < simtime_t(par("sprintEnd"));
        scheduleAfter(60.0 / par(sprint ? "sprintRpm" : "cruiseRpm").doubleValue(), pulse);
    }

    void sample() override
    {
        // CSC Measurement, crank data only. Both fields wrap modulo 65536.
        Bytes data = {2};
        append(data, turns, 2);
        append(data, ticks, 2);
        sentCount.record(turns);
        updateMeasurement(data);
    }

    void measurementReceived(const Bytes& data) override
    {
        if (data.size() != 5 || data[0] != 2)
            throw cRuntimeError("Expected a crank-only measurement");
        uint16_t count = read(data, 1, 2), time = read(data, 3, 2);
        receivedCount.record(count);
        eventTime.record(time);
        auto elapsed = static_cast<uint16_t>(time - ticks);
        if (previous && elapsed) {
            double cadence = 60.0 * 1024 * static_cast<uint16_t>(count - turns) / elapsed;
            rpm.record(cadence);
            display = std::to_string(std::lround(cadence)) + " rpm";
            EV_INFO << "Bike computer: " << count << " turns, " << time << " ticks, " << display << endl;
        }
        previous = true;
        turns = count;
        ticks = time;
    }

  public:
    ~CadenceHost() override { cancelAndDelete(pulse); }
};
Define_Module(CadenceHost);

// Shared physical plant. Only the machine actuates the valve and only the
// scale samples the cup. One second of rising flow precedes constant flow.
class EspressoCup : public cSimpleModule
{
    simtime_t firstDrop, closeTime;
    double rate = 0;
    bool stopping = false;
    cOutVector stopCommand{"stopCommand"};

    void initialize() override
    {
        firstDrop = par("firstDrop");
        rate = par("gramsPerSecond");
    }

    void finish() override
    {
        recordScalar("finalGrams", mass());
        if (stopping)
            recordScalar("valveClosed", closeTime.dbl());
    }

    void refreshDisplay() const override
    {
        getDisplayString().setTagArg("t", 0, grams(mass()).c_str());
    }

  public:
    double mass() const
    {
        double seconds = std::max(0.0, ((stopping ? std::min(simTime(), closeTime) : simTime()) - firstDrop).dbl());
        return rate * (seconds < 1 ? seconds * seconds / 2 : seconds - 0.5);
    }

    void stop()
    {
        Enter_Method("stop()");
        if (!stopping) {
            stopping = true;
            closeTime = simTime() + par("valveDelay").doubleValue();
            stopCommand.record(mass());
        }
    }
};
Define_Module(EspressoCup);

class ScaleHost : public InstrumentHost
{
    EspressoCup *cup = nullptr;
    cOutVector weighed{"weighed"}, displayed{"displayed"};

    void initialize() override
    {
        InstrumentHost::initialize();
        cup = check_and_cast<EspressoCup *>(getParentModule()->getParentModule()->getSubmodule("cup"));
    }

    void sample() override
    {
        int tenths = std::lround(cup->mass() * 10);
        Bytes data;
        append(data, tenths, 2);
        weighed.record(tenths);
        display = grams(tenths / 10.0);
        updateMeasurement(data);
    }

    void measurementReceived(const Bytes& data) override
    {
        if (data.size() != 2)
            throw cRuntimeError("Expected two scale bytes");
        int tenths = read(data, 0, 2);
        displayed.record(tenths);
        display = grams(tenths / 10.0);
        if (tenths >= par("targetTenths").intValue()) {
            cup->stop();
            display += " / STOP";
        }
        EV_INFO << "Machine: scale reports " << display << endl;
    }
};
Define_Module(ScaleHost);

class BaggageReader : public BleHost
{
    cOutVector identified{"identified"};
    int count = 0;

    void nameReceived(uint64_t address, const std::string& name) override
    {
        auto id = address & 255;
        if (name != "BAG-" + std::to_string(id))
            return;
        identified.record(id);
        count++;
        EV_INFO << "Belt reader identified " << name << endl;
    }

    void refreshDisplay() const override
    {
        std::string text = std::to_string(count) + (count == 1 ? " bag identified" : " bags identified");
        getParentModule()->getDisplayString().setTagArg("t", 0, text.c_str());
    }
};
Define_Module(BaggageReader);

} // namespace inet::showcases
