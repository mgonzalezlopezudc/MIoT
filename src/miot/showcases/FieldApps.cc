// SPDX-License-Identifier: LGPL-3.0-or-later
#include "inet/common/INETDefs.h"
#include "miot/linklayer/lorawan/PortData.h"
#include <map>
#include <sstream>

namespace inet::lorawan {

namespace {
enum Service { WATER = 10, FRIDGE = 11, WASTE = 12 };

std::string valueLabel(int port, int value)
{
    std::ostringstream out;
    if (port == WATER)
        out << value << " L";
    else if (port == FRIDGE)
        out << value / 10.0 << " °C";
    else
        out << value << "% full";
    return out.str();
}
}

class FieldSensor : public cSimpleModule
{
    cMessage *timer = nullptr;
    std::istringstream input;
    cOutVector measurement{"measurement"}, alarm{"alarm"};
    int site = 0, port = 0, count = 0, consecutive = 0, value = 0, sent = 0;
    bool active = false;

    int numInitStages() const override { return NUM_INIT_STAGES; }

    void initialize(int stage) override
    {
        // NetworkBase places gate-less hosts in a column at the last stage.
        // Set the sensor grid after that pass, independently of radio coordinates.
        if (stage != INITSTAGE_LAST)
            return;
        site = getParentModule()->getIndex();
        std::string app = par("application").stdstringValue();
        port = app == "water" ? WATER : app == "fridge" ? FRIDGE : app == "waste" ? WASTE : 0;
        value = par("initialLitres");
        input.str(par("samples").stdstringValue());
        if (!port || site < 0 || site > 255 || par("reportEvery").intValue() < 1 || par("samplePeriod").doubleValue() <= 0 ||
            par("spread").doubleValue() < 0 || par("binDepthCm").intValue() <= 0 || value < 0)
            throw cRuntimeError("Invalid field sensor configuration");
        timer = new cMessage("take local sample");
        scheduleAt(par("startTime"), timer);
        if (hasGUI()) {
            auto& display = getParentModule()->getDisplayString();
            display.setTagArg("i", 0, port == WATER ? "miot/valve" : port == FRIDGE ? "miot/temperature" : "miot/radio");
            display.updateWith("p=205,65,matrix,3,100,108;is=s");
        }
    }

    void handleMessage(cMessage *msg) override
    {
        if (msg != timer)
            throw cRuntimeError("These applications expect MAC acknowledgements only");
        int sample;
        if (!(input >> sample))
            throw cRuntimeError("Expected an integer sample");
        bool previous = active;
        if (port == WATER) {
            if (sample < 0 || sample > INT_MAX - value)
                throw cRuntimeError("Invalid water consumption");
            value += sample;
            consecutive = sample > 0 ? consecutive + 1 : 0;
            active = active || consecutive >= 24; // Latched, even if flow subsequently stops.
        }
        else if (port == FRIDGE) {
            value = sample;
            consecutive = value > 80 ? consecutive + 1 : 0;
            active = consecutive >= 3;
        }
        else {
            int depth = par("binDepthCm");
            if (sample < 0 || sample > depth)
                throw cRuntimeError("Headspace outside the bin");
            value = (depth - sample) * 100LL / depth;
        }
        measurement.record(value);
        alarm.record(active);
        // Meter intervals end at the sample. The logger also sends a startup reading.
        int phase = port == WATER ? count + 1 : count;
        bool periodic = phase % par("reportEvery").intValue() == 0;
        bool transition = par("alarmOnChange").boolValue() && active != previous;
        if (periodic || transition) {
            Bytes bytes{uint8_t(site)};
            append(bytes, simTime().inUnit(SIMTIME_S), 4);
            append(bytes, uint32_t(value), 4);
            bytes.push_back(active);
            auto delay = port == WASTE && count == 1 ? simtime_t(par("spread")) : SIMTIME_ZERO;
            sendDelayed(new PortData(port, bytes, transition && active), delay, "out");
            ++sent;
        }
        ++count;
        if (!(input >> std::ws).eof())
            scheduleAfter(par("samplePeriod"), timer);
    }

    void refreshDisplay() const override
    {
        auto& display = getParentModule()->getDisplayString();
        display.setTagArg("t", 0, count ? valueLabel(port, value).c_str() : "Waiting");
        display.setTagArg("i2", 0, active ? "status/excl3" : "");
    }

    void finish() override { recordScalar("uploads", sent); }

  public:
    ~FieldSensor() override { cancelAndDelete(timer); }
};

Define_Module(FieldSensor);

// Only delivered port data can update the desk. No access to local sensor state.
class OperationsDesk : public cSimpleModule
{
    struct Site {
        cOutVector received, attention;
        bool needsAction = false, fresh = false;
        int samples = 0;
    };
    std::map<int, Site> sites;
    int deliveries = 0;

    void handleMessage(cMessage *msg) override
    {
        auto data = check_and_cast<PortData *>(msg);
        auto& bytes = data->bytes;
        if (bytes.size() != 10 || data->port < WATER || data->port > WASTE)
            throw cRuntimeError("Unexpected field report");
        int id = bytes[0];
        auto measured = SimTime(readLe(bytes, 1, 4), SIMTIME_S);
        int value = static_cast<int32_t>(readLe(bytes, 5, 4));
        auto& site = sites[id];
        if (site.samples == 0) {
            site.received.setName(("received" + std::to_string(id)).c_str());
            site.attention.setName(("attention" + std::to_string(id)).c_str());
        }
        ++site.samples;
        site.fresh = measured >= simtime_t(par("freshSince"));
        site.needsAction = site.fresh && (data->port == WASTE ? value >= par("pickupPercent").intValue() : bytes[9] != 0);
        site.received.record(value);
        site.attention.record(site.needsAction);
        ++deliveries;
        EV_INFO << "Site " << id << " sampled=" << measured << " received=" << simTime()
                << " value=" << valueLabel(data->port, value) << " action=" << site.needsAction << endl;
        delete data;
    }

    int total(bool Site::*field) const
    {
        int count = 0;
        for (auto& [id, site] : sites)
            count += site.*field;
        return count;
    }

    void refreshDisplay() const override
    {
        auto label = std::to_string(deliveries) + " readings\n" + std::to_string(total(&Site::fresh)) + " fresh\n"
                   + std::to_string(total(&Site::needsAction)) + " active";
        getParentModule()->getDisplayString().setTagArg("t", 0, label.c_str());
    }

    void finish() override
    {
        recordScalar("deliveries", deliveries);
        recordScalar("freshSites", total(&Site::fresh));
        recordScalar("actionSites", total(&Site::needsAction));
    }
};

Define_Module(OperationsDesk);

} // namespace inet::lorawan
