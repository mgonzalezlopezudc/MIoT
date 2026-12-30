// SPDX-License-Identifier: LGPL-3.0-or-later
#include "inet/common/Module.h"
#include "inet/common/packet/Packet.h"
#include "miot/linklayer/lowpan/LowpanNativeBoundary.h"
#include "miot/linklayer/lowpan/LowpanTransmissionReq_m.h"

namespace inet::rpl {

// Passive observer for the four-node collection example. A numbered reading
// counts as recovered only after it has passed through B and reached the sink.
class CollectionMonitor : public Module, public cListener
{
  protected:
    struct Reading {
        simtime_t sent;
        bool atA = false, atB = false, received = false;
    };
    std::map<unsigned, Reading> readings;
    cModule *sender = nullptr, *sink = nullptr, *relayA = nullptr, *relayB = nullptr;
    lowpan::LowpanNativeBoundary *primary = nullptr;
    simtime_t fault, deadline, firstFailure = -1, recovery = -1;
    int duplicates = 0, late = 0, viaA = 0, viaB = 0;
    bool initialA = false;

    virtual int numInitStages() const override { return NUM_INIT_STAGES; }
    virtual void initialize(int stage) override {
        Module::initialize(stage);
        if (stage != INITSTAGE_LAST || !par("enabled").boolValue())
            return;
        auto network = getParentModule();
        sender = network->getModuleByPath(".node[3].app[0]");
        sink = network->getModuleByPath(".node[0].app[0]");
        relayA = network->getModuleByPath(".node[1].wlan[0].lowpan");
        relayB = network->getModuleByPath(".node[2].wlan[0].lowpan");
        primary = check_and_cast<lowpan::LowpanNativeBoundary *>(network->getModuleByPath(".node[1].wlan[0].boundary"));
        fault = network->getModuleByPath(".radioMedium.pathLoss")->par("breakAt");
        deadline = par("deadline");
        sender->subscribe("packetSent", this);
        sink->subscribe("packetReceived", this);
        relayA->subscribe("datagramAccepted", this);
        relayB->subscribe("datagramAccepted", this);
        network->getModuleByPath(".node[3].wlan[0]")->subscribe("lowpanUnicastAttempt", this);
    }

    virtual void receiveSignal(cComponent *, simsignal_t, bool success, cObject *details) override {
        if (!success && simTime() >= fault && firstFailure < SIMTIME_ZERO) {
            auto frame = check_and_cast<Packet *>(details);
            if (frame->getTag<lowpan::LowpanTransmissionReq>()->getDestAddress() == primary->getLinkAddress())
                firstFailure = simTime();
        }
    }

    virtual void receiveSignal(cComponent *source, simsignal_t, cObject *value, cObject *) override {
        auto packet = check_and_cast<Packet *>(value);
        // UdpBasicApp names contain the sequence. Reassembly may append
        // "-lowpan-<offset>" to that name but keeps the original prefix.
        unsigned sequence;
        if (sscanf(packet->getName(), "UdpBasicAppData-%u", &sequence) != 1)
            return;
        if (source == sender) {
            readings.emplace(sequence, Reading{simTime()});
            return;
        }
        auto it = readings.find(sequence);
        if (it == readings.end())
            throw cRuntimeError("Observed a reading without a corresponding application send");
        auto& reading = it->second;
        if (source == relayA)
            reading.atA = true;
        else if (source == relayB)
            reading.atB = true;
        else if (source == sink) {
            if (reading.received) {
                ++duplicates;
                return;
            }
            reading.received = true;
            viaA += reading.atA;
            viaB += reading.atB;
            late += simTime() - reading.sent > deadline;
            if (simTime() < fault && reading.atA)
                initialA = true;
            if (reading.sent >= fault && (reading.atB || (!par("requireAlternate").boolValue() && reading.atA)) &&
                    recovery < SIMTIME_ZERO)
                recovery = simTime() - fault;
            EV_INFO << "Delivered reading=" << sequence << " generated=" << reading.sent
                    << " relayA=" << reading.atA << " relayB=" << reading.atB << " delay=" << simTime() - reading.sent << endl;
        }
    }

    using cListener::finish;
    virtual void finish() override {
        if (!sender)
            return;
        int lost = 0, censored = 0;
        for (auto& [sequence, reading] : readings) {
            if (!reading.received) {
                if (simTime() - reading.sent >= deadline)
                    lost++;
                else
                    censored++;
            }
        }
        recordScalar("readings offered", readings.size());
        recordScalar("readings lost", lost);
        recordScalar("readings pending at stop", censored);
        recordScalar("duplicate deliveries", duplicates);
        recordScalar("late readings", late);
        recordScalar("through relay A", viaA);
        recordScalar("through relay B", viaB);
        recordScalar("initial delivery through A", initialA);
        if (fault < simTime()) {
            recordScalar("outage open", recovery < SIMTIME_ZERO);
            if (firstFailure >= SIMTIME_ZERO)
                recordScalar("first failed ACK after break", firstFailure.dbl(), "s");
            if (recovery >= SIMTIME_ZERO)
                recordScalar("recovery time", recovery.dbl(), "s");
        }
    }
};

Define_Module(CollectionMonitor);

} // namespace inet::rpl
