// SPDX-License-Identifier: LGPL-3.0-or-later
#include <deque>
#include <map>
#include <vector>
#include <omnetpp.h>

namespace inet {
using namespace omnetpp;

class CellularAccess : public cSimpleModule
{
    enum State { IDLE, PREAMBLE, RESPONSE, MSG3, CONNECTED };
    struct Device {
        State state = IDLE;
        std::deque<cPacket *> reports;
        int attempts = 0;
        int64_t remaining = 0;
        simtime_t eligible;
        bool collision = false;
        cMessage *step = nullptr;
    };
    std::vector<Device> devices;
    cMessage *occasion = nullptr, *grant = nullptr;
    int serving = -1;
    simtime_t preamble;
    long requests = 0, collisions = 0, established = 0, accessDrops = 0, overflow = 0, grants = 0;

    void randomAccess() {
        // Equal initial NPRACH subcarriers (or PRACH preambles) share
        // a response and a Msg3 grant. Assume no capture at the receiver.
        std::map<int, std::vector<int>> groups;
        for (int i = 0; i < gateSize("in"); ++i) {
            auto& ue = devices[i];
            if (ue.state == IDLE && !ue.reports.empty() && ue.eligible <= simTime())
                groups[intuniform(0, par("signatures").intValue() - 1)].push_back(i);
        }
        for (auto& [signature, members] : groups) {
            EV_INFO << "Random access signature=" << signature << " devices=" << members.size() << endl;
            for (int i : members) {
                auto& ue = devices[i];
                ++requests;
                ++ue.attempts;
                ue.collision = members.size() > 1;
                ue.state = PREAMBLE;
                scheduleAfter(preamble, ue.step);
            }
        }
        scheduleAfter(par("opportunityPeriod"), occasion);
    }

    void advance(Device& ue) {
        switch (ue.state) {
            case PREAMBLE:
                ue.state = RESPONSE;
                scheduleAfter(par("responseDelay"), ue.step);
                break;
            case RESPONSE:
                ue.state = MSG3;
                scheduleAfter(SimTime(par("msg3Duration")) + SimTime(par("resolutionDelay")), ue.step);
                break;
            case MSG3:
                if (ue.collision) {
                    ++collisions;
                    ue.state = IDLE;
                    if (ue.attempts >= par("maxAttempts").intValue()) {
                        ++accessDrops;
                        delete ue.reports.front();
                        ue.reports.pop_front();
                        ue.attempts = 0;
                    }
                    ue.eligible = simTime() + uniform(0, par("backoff").doubleValue());
                }
                else {
                    ++established;
                    ue.state = CONNECTED;
                    ue.attempts = 0;
                    scheduleGrant();
                }
                break;
            case CONNECTED:
                ue.state = IDLE;
                break;
            default:
                throw cRuntimeError("Unexpected random access event");
        }
    }

    void scheduleGrant() {
        if (grant->isScheduled()) return;
        for (int n = 1; n <= gateSize("in"); ++n) {
            int i = (serving + n) % gateSize("in");
            auto& ue = devices[i];
            if (ue.state != CONNECTED || ue.reports.empty()) continue;
            serving = i;
            if (!ue.remaining) ue.remaining = ue.reports.front()->getByteLength();
            scheduleAfter(SimTime(par("grantDuration")) * par("repetitions").intValue(), grant);
            break;
        }
    }

    void finishGrant() {
        auto& ue = devices[serving];
        ++grants;
        ue.remaining -= par("bytesPerGrant").intValue();
        if (ue.remaining <= 0) {
            ue.remaining = 0;
            send(ue.reports.front(), "out");
            ue.reports.pop_front();
            if (ue.reports.empty()) scheduleAfter(par("inactivityTimer"), ue.step);
        }
        scheduleGrant();
    }

  protected:
    void initialize() override {
        bool nb = par("narrowband");
        int signatures = par("signatures");
        int repeats = par("preambleRepetitions");
        if (signatures < 1 || signatures > (nb ? 48 : 64) || repeats < 1 || repeats > 128 ||
            (repeats & (repeats - 1)) || par("maxAttempts").intValue() < 1 ||
            par("bytesPerGrant").intValue() < 1 || par("repetitions").intValue() < 1 ||
            par("queueCapacity").intValue() < 1 || par("grantDuration").doubleValue() <= 0 ||
            par("msg3Duration").doubleValue() <= 0 || par("responseDelay").doubleValue() < 0 ||
            par("resolutionDelay").doubleValue() < 0 || par("backoff").doubleValue() < 0 ||
            par("inactivityTimer").doubleValue() < 0)
            throw cRuntimeError("Invalid cellular access configuration");
        // NPRACH format 0 uses four 1.4 ms symbol groups. LTE-M
        // reserves one subframe per PRACH repetition in this profile.
        preamble = SimTime((nb ? 5600 : 1000) * repeats, SIMTIME_US);
        if (preamble > SimTime(par("opportunityPeriod")))
            throw cRuntimeError("Random access repetitions overlap the next opportunity");
        devices.resize(gateSize("in"));
        for (auto& ue : devices) {
            ue.step = new cMessage("accessState");
            ue.step->setContextPointer(&ue);
        }
        grant = new cMessage("uplinkGrantEnd");
        occasion = new cMessage(nb ? "NPRACH" : "PRACH");
        occasion->setSchedulingPriority(1);
        scheduleAt(SIMTIME_ZERO, occasion);
    }

    void handleMessage(cMessage *msg) override {
        if (msg == occasion) randomAccess();
        else if (msg == grant) finishGrant();
        else if (msg->isSelfMessage()) advance(*static_cast<Device *>(msg->getContextPointer()));
        else {
            auto& ue = devices[msg->getArrivalGate()->getIndex()];
            auto packet = check_and_cast<cPacket *>(msg);
            if (packet->getByteLength() <= 0) throw cRuntimeError("Empty cellular report");
            if (ue.reports.size() >= size_t(par("queueCapacity").intValue())) {
                delete packet;
                ++overflow;
                return;
            }
            ue.reports.push_back(packet);
            if (ue.state == CONNECTED) {
                cancelEvent(ue.step);
                scheduleGrant();
            }
        }
    }
    void finish() override {
        long queued = 0;
        for (auto& ue : devices) queued += ue.reports.size();
        recordScalar("accessAttempts", requests);
        recordScalar("collidingAttempts", collisions);
        recordScalar("connections", established);
        recordScalar("accessDrops", accessDrops);
        recordScalar("queueDrops", overflow);
        recordScalar("uplinkGrants", grants);
        recordScalar("queued", queued);
    }
    ~CellularAccess() override {
        cancelAndDelete(occasion);
        cancelAndDelete(grant);
        for (auto& ue : devices) {
            cancelAndDelete(ue.step);
            for (auto packet : ue.reports) delete packet;
        }
    }
};
Define_Module(CellularAccess);
} // namespace inet
