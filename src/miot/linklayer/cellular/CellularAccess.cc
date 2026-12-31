// SPDX-License-Identifier: LGPL-3.0-or-later
#include <deque>
#include <map>
#include <set>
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
    // Ordered indices preserve random draw order and round-robin grant order.
    // Waiting devices are idle with reports. Ready devices are connected with reports.
    std::set<int> waiting, ready;
    cMessage *occasion = nullptr, *grant = nullptr;
    int serving = -1;
    simtime_t preamble, opportunityPeriod;
    bool skipIdlePeriods = false;
    long requests = 0, collisions = 0, established = 0, accessDrops = 0, overflow = 0, grants = 0;

    void waitForAccess(int i) {
        waiting.insert(i);
        // Keep the grid anchored at t=0. Priority 1 lets all reports at the
        // exact boundary join the same draw, even when the timer was idle.
        if (!occasion->isScheduled())
            scheduleAt(ceil(simTime(), opportunityPeriod), occasion);
    }

    void randomAccess() {
        // Equal initial NPRACH subcarriers (or PRACH preambles) share
        // a response and a Msg3 grant. Assume no capture at the receiver.
        std::map<int, std::vector<int>> groups;
        for (int i : waiting) {
            auto& ue = devices[i];
            if (ue.eligible <= simTime())
                groups[intuniform(0, par("signatures").intValue() - 1)].push_back(i);
        }
        for (auto& [signature, members] : groups) {
            EV_INFO << "Random access signature=" << signature << " devices=" << members.size() << endl;
            for (int i : members) {
                auto& ue = devices[i];
                waiting.erase(i);
                ++requests;
                ++ue.attempts;
                ue.collision = members.size() > 1;
                ue.state = PREAMBLE;
                scheduleAfter(preamble, ue.step);
            }
        }
        if (!skipIdlePeriods || !waiting.empty())
            scheduleAfter(opportunityPeriod, occasion);
    }

    void advance(Device& ue) {
        int i = &ue - devices.data();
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
                    if (!ue.reports.empty()) waitForAccess(i);
                }
                else {
                    ++established;
                    ue.state = CONNECTED;
                    ready.insert(i);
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
        if (grant->isScheduled() || ready.empty()) return;
        auto it = ready.upper_bound(serving);
        serving = *(it == ready.end() ? ready.begin() : it);
        auto& ue = devices[serving];
        if (!ue.remaining) ue.remaining = ue.reports.front()->getByteLength();
        scheduleAfter(SimTime(par("grantDuration")) * par("repetitions").intValue(), grant);
    }

    void finishGrant() {
        auto& ue = devices[serving];
        ++grants;
        ue.remaining -= par("bytesPerGrant").intValue();
        if (ue.remaining <= 0) {
            ue.remaining = 0;
            send(ue.reports.front(), "out");
            ue.reports.pop_front();
            if (ue.reports.empty()) {
                ready.erase(serving);
                scheduleAfter(par("inactivityTimer"), ue.step);
            }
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
        opportunityPeriod = par("opportunityPeriod");
        skipIdlePeriods = par("skipIdlePeriods");
        if (preamble > opportunityPeriod)
            throw cRuntimeError("Random access repetitions overlap the next opportunity");
        devices.resize(gateSize("in"));
        for (auto& ue : devices) {
            ue.step = new cMessage("accessState");
            ue.step->setContextPointer(&ue);
        }
        grant = new cMessage("uplinkGrantEnd");
        occasion = new cMessage(nb ? "NPRACH" : "PRACH");
        occasion->setSchedulingPriority(1);
        if (!skipIdlePeriods) scheduleAt(SIMTIME_ZERO, occasion);
    }

    void handleMessage(cMessage *msg) override {
        if (msg == occasion) randomAccess();
        else if (msg == grant) finishGrant();
        else if (msg->isSelfMessage()) advance(*static_cast<Device *>(msg->getContextPointer()));
        else {
            int i = msg->getArrivalGate()->getIndex();
            auto& ue = devices[i];
            auto packet = check_and_cast<cPacket *>(msg);
            if (packet->getByteLength() <= 0) throw cRuntimeError("Empty cellular report");
            if (ue.reports.size() >= size_t(par("queueCapacity").intValue())) {
                delete packet;
                ++overflow;
                return;
            }
            ue.reports.push_back(packet);
            if (ue.state == IDLE) waitForAccess(i);
            if (ue.state == CONNECTED) {
                ready.insert(i);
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
