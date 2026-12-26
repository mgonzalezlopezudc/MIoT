// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/applications/mqtt/MqttClient.h"

#include "inet/common/packet/chunk/BytesChunk.h"

#include <algorithm>
#include <charconv>

namespace inet::showcases {

namespace {
// Tint the existing bulb, retaining the host's layout and icon size.
const char *const DARK = "#506078";

void tintBulb(cModule *host, const char *color)
{
    auto& display = host->getDisplayString();
    display.setTagArg("i", 1, color);
    display.setTagArg("i", 2, *color ? 100 : 0);
}
}

class StreetlightMonitor : public mqtt::MqttClient, public cListener
{
  protected:
    struct Light {
        cModule *host;
        cDatarateChannel *uplink;
        bool alerted = false;
    };
    std::vector<Light> lights;

    void initialize(int stage) override
    {
        MqttClient::initialize(stage);
        if (stage == INITSTAGE_LOCAL && hasGUI()) {
            auto network = getParentModule()->getParentModule();
            for (int i = 0; i < network->getSubmoduleVectorSize("publisher"); i++) {
                auto host = network->getSubmodule("publisher", i);
                auto uplink = check_and_cast<cDatarateChannel *>(host->gate("ethg$o", 0)->getChannel());
                lights.push_back({host, uplink});
                host->getSubmodule("app", 0)->subscribe("connectionChanged", this);
            }
            subscribe("packetSentToUpper", this);
        }
    }

    void receiveSignal(cComponent *, simsignal_t, cObject *value, cObject *) override
    {
        // The control subscriber identifies a Will by its payload length.
        auto length = check_and_cast<Packet *>(value)->getByteLength();
        if (length > 0 && length <= static_cast<int64_t>(lights.size()))
            lights[length - 1].alerted = true;
    }

    void receiveSignal(cComponent *source, simsignal_t, intval_t connected, cObject *) override
    {
        if (connected)
            lights.at(source->getParentModule()->getIndex()).alerted = false;
    }

    void refreshDisplay() const override
    {
        MqttClient::refreshDisplay();
        for (auto& light : lights) {
            // The outage script sets BER to one in the outbound direction only.
            tintBulb(light.host, light.uplink->getBitErrorRate() == 1 ? DARK : "");
            light.host->getDisplayString().setTagArg("i2", 0, light.alerted ? "status/excl3" : "");
        }
    }
};

Define_Module(StreetlightMonitor);

class WristbandClient : public mqtt::MqttClient, public cListener
{
  protected:
    struct Cue {
        simtime_t start;
        std::string color;
    };
    std::vector<Cue> cues;

    void initialize(int stage) override
    {
        MqttClient::initialize(stage);
        if (stage == INITSTAGE_LOCAL && hasGUI())
            subscribe("packetSentToUpper", this);
    }

    void receiveSignal(cComponent *, simsignal_t, cObject *value, cObject *) override
    {
        auto payload = check_and_cast<Packet *>(value)->peekDataAsBytes();
        const auto& bytes = payload->getBytes();
        // arena/cue carries an absolute millisecond timestamp followed by #RRGGBB.
        std::string text(bytes.begin(), bytes.end());
        auto separator = text.find('#');
        if (separator == std::string::npos || text.size() - separator != 7 ||
                text.find_first_not_of("0123456789abcdefABCDEF", separator + 1) != std::string::npos)
            return;
        unsigned milliseconds;
        auto end = text.data() + separator;
        auto parsed = std::from_chars(text.data(), end, milliseconds);
        if (parsed.ec != std::errc() || parsed.ptr != end)
            return;
        auto start = simTime();
        if (par("timed").boolValue())
            start = std::max(start, SimTime(milliseconds, SIMTIME_MS) + simtime_t(par("timerError")));
        cues.push_back({start, text.substr(separator)});
    }

    void refreshDisplay() const override
    {
        MqttClient::refreshDisplay();
        // There may be no network event on the beat. Ask Qtenv to animate
        // the wait, then release the speed request as soon as the cue fires.
        if (!cues.empty() && par("timed").boolValue()) {
            auto canvas = getParentModule()->getParentModule()->getCanvas();
            double speed = cues.back().start > simTime() ? 0.1 : 0;
            if (canvas->getAnimationSpeed(this) != speed)
                canvas->setAnimationSpeed(speed, this);
        }
        for (auto cue = cues.rbegin(); cue != cues.rend(); ++cue) {
            if (cue->start <= simTime()) {
                tintBulb(getParentModule(), cue->color.c_str());
                return;
            }
        }
        tintBulb(getParentModule(), DARK);
    }
};

Define_Module(WristbandClient);

} // namespace inet::showcases
