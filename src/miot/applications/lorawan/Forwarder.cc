// SPDX-License-Identifier: LGPL-3.0-or-later
#include "Backhaul.h"
#include "miot/physicallayer/wireless/lora/LoRaRadio.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/SignalTag_m.h"
#include <sstream>

namespace inet::lorawan {

class LoRaForwarder : public Backhaul {
    std::vector<LoRaRadio *> bank;
    std::map<cMessage *, Report> pending;
    int id = 0, reports = 0, refused = 0, commands = 0, heard = 0;
    simtime_t offset, free;
    L3Address server;

    void initialize(int stage) override
    {
        Backhaul::initialize(stage);
        if (stage == INITSTAGE_LOCAL) {
            id = par("gatewayId");
            offset = par("clockOffset");
            int count = gateSize("radioIn");
            for (int i = 0; i < count; ++i)
                bank.push_back(check_and_cast<LoRaRadio *>(getParentModule()->getSubmodule("radio", i)));
            std::istringstream channels(par("channels").stdstringValue());
            int hz;
            for (auto chain : bank) {
                if (!(channels >> hz) || !Settings::validFrequency(hz) || par("demodulators").intValue() < 1)
                    throw cRuntimeError("Invalid gateway receiver configuration");
                chain->monitor(hz, bank, par("demodulators"));
            }
        }
        if (stage == INITSTAGE_APPLICATION_LAYER)
            server = L3AddressResolver().resolve(par("serverAddress"));
    }

    void forward(AirPacket *frame)
    {
        if (!frame->hasBitError() && ++heard != par("loseReport").intValue()) {
            Report r;
            r.gateway = id;
            r.timestamp = simTime() + offset;
            r.hz = frame->hz;
            r.dr = frame->dr;
            r.wire = frame->peekDataAsBytes()->getBytes();
            auto power = frame->getTag<SignalPowerInd>()->getPower();
            r.power = std::lround(100 * math::mW2dBmW(mW(power).get()));
            r.snr = r.power - std::lround(100 * par("noiseFloor").doubleValue());
            EV_INFO << "Forward id=" << id << " localEnd=" << r.timestamp << " power=" << r.power / 100.0 << " snr=" << r.snr / 100.0
                    << " wire=" << hex(r.wire) << endl;
            socket.sendTo(r.packet(false), server, port);
            ++reports;
        }
        delete frame;
    }

    void handleMessage(cMessage *msg) override
    {
        if (msg->isSelfMessage()) {
            auto r = pending.at(msg);
            pending.erase(msg);
            delete msg;
            auto duration = LoRaMode::at(r.dr).airtime(r.wire.size(), true);
            if (par("halfDuplex").boolValue())
                for (auto radio : bank)
                    radio->blockUntil(simTime() + duration);
            ++commands;
            if (commands == par("corruptCommand").intValue())
                r.wire.back() ^= 1;
            double power = commands == par("fadeCommand").intValue() ? -160 : par("power").doubleValue();
            EV_INFO << "Gateway TX id=" << id << " localStart=" << simTime() + offset << " wire=" << hex(r.wire) << endl;
            send(new AirPacket(r.wire, r.hz, r.dr, true, power), "radioOut");
        } else if (msg->arrivedOn("socketIn")) {
            auto r = Report::parse(check_and_cast<Packet *>(msg), true);
            auto at = r.timestamp - offset;
            EV_INFO << "Command id=" << id << " received=" << simTime() << " requested=" << at << endl;
            if (id != r.gateway || at < simTime() + simtime_t(par("preparation")) || at < free) {
                ++refused;
                return;
            }
            free = at + LoRaMode::at(r.dr).airtime(r.wire.size(), true);
            auto timer = new cMessage("reserved downlink");
            pending[timer] = r;
            scheduleAt(at, timer);
        } else
            forward(check_and_cast<AirPacket *>(msg));
    }

    void finish() override
    {
        recordScalar("reports", reports);
        recordScalar("refusals", refused);
        recordScalar("downlinks", commands);
    }

  public:
    ~LoRaForwarder() override
    {
        for (auto &entry : pending)
            cancelAndDelete(entry.first);
    }
};

Define_Module(LoRaForwarder);
} // namespace inet::lorawan
