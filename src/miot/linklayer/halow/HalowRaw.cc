// SPDX-License-Identifier: LGPL-3.0-or-later
#include <algorithm>
#include <deque>
#include <set>
#include <vector>
#include <omnetpp.h>

namespace inet {
using namespace omnetpp;

// A shared collision domain. Only the AP's successful receptions leave this module.
class HalowRaw : public cSimpleModule
{
    struct Station {
        std::deque<cPacket *> queue;
        int backoff = -1;
        int retries = 0;
    };
    std::vector<Station> stations;
    // Live nonempty queues, ordered so the slot snapshot preserves draw order.
    std::vector<std::set<int>> occupied;
    cMessage *open = nullptr, *complete = nullptr;
    std::vector<int> contenders, transmitting;
    simtime_t duration, boundary, rawStart, beaconInterval;
    bool skipIdlePeriods = false;
    int slot = 0, slots = 0, offset = 0;
    long collisions = 0, attempts = 0, expired = 0, overflow = 0, deferred = 0;

    int slotFor(int i) const { return (i + 1 + offset) % slots; }

    void resumeSlots() {
        // The first window starts at rawStart. After the last opening in
        // each window there may be a gap before the next beacon.
        auto first = floor(simTime(), beaconInterval, rawStart);
        slot = 0;
        while (slot < slots && first + slot * duration < simTime()) ++slot;
        if (slot == slots) {
            first += beaconInterval;
            slot = 0;
        }
        scheduleAt(first + slot * duration, open);
    }

    // 1 MHz BCC, one stream, long GI. Eight SERVICE bits and six tail bits.
    simtime_t ppdu(int bytes) const {
        int bitsPerSymbol = par("mcs").intValue() == 10 ? 6 : 12;
        int symbols = (8 + 8 * bytes + 6 + bitsPerSymbol - 1) / bitsPerSymbol;
        return SimTime(560 + 40 * symbols, SIMTIME_US);
    }

    void contend() {
        if (contenders.empty()) return;
        int minimum = 1024;
        for (int i : contenders) {
            auto& s = stations[i];
            if (s.backoff < 0)
                s.backoff = intuniform(0, (16 << std::min(s.retries, 6)) - 1);
            minimum = std::min(minimum, s.backoff);
        }
        auto start = simTime() + SimTime(264 + minimum * 52, SIMTIME_US);
        simtime_t end = start;
        transmitting.clear();
        for (int i : contenders) {
            auto& s = stations[i];
            if (s.backoff != minimum) continue;
            // Do not start a DATA/SIFS/ACK exchange that would cross the slot boundary.
            auto finish = start + ppdu(30 + s.queue.front()->getByteLength()) + SimTime(160, SIMTIME_US) + ppdu(14);
            if (finish <= boundary) {
                transmitting.push_back(i);
                end = std::max(end, finish);
            }
            else ++deferred;
        }
        if (transmitting.empty()) return;
        for (int i : contenders) stations[i].backoff -= minimum;
        scheduleAt(end, complete);
    }

    void finishExchange() {
        bool collision = transmitting.size() > 1;
        if (collision) ++collisions;
        for (int i : transmitting) {
            auto& s = stations[i];
            ++attempts;
            s.backoff = -1;
            if (collision && ++s.retries <= par("retryLimit").intValue()) continue;
            if (!collision) send(s.queue.front(), "out");
            else {
                delete s.queue.front();
                ++expired;
            }
            s.queue.pop_front();
            s.retries = 0;
            if (s.queue.empty()) {
                occupied[slotFor(i)].erase(i);
                contenders.erase(std::find(contenders.begin(), contenders.end(), i));
            }
        }
        contend();
    }

  protected:
    void initialize() override {
        slots = par("slotCount");
        offset = par("beaconOffset");
        int count = par("durationCount"), mcs = par("mcs");
        if (slots < 1 || slots > 63 || count < 0 || count > (slots > 7 ? 255 : 2047) ||
            offset < 0 || offset > 65535 || (mcs != 0 && mcs != 10) ||
            par("queueCapacity").intValue() <= 0 || par("retryLimit").intValue() < 0 ||
            gateSize("in") > 8191 || par("rawStart").doubleValue() < 0)
            throw cRuntimeError("Invalid S1G RAW profile");
        duration = SimTime(500 + 120 * count, SIMTIME_US);
        rawStart = par("rawStart");
        beaconInterval = par("beaconInterval");
        skipIdlePeriods = par("skipIdlePeriods");
        if (rawStart + slots * duration > beaconInterval)
            throw cRuntimeError("RAW extends beyond the beacon interval");
        stations.resize(gateSize("in"));
        occupied.resize(slots);
        complete = new cMessage("ackOrTimeout");
        open = new cMessage("rawSlot");
        open->setSchedulingPriority(1); // Finish exchanges at an exact slot boundary first.
        scheduleAt(rawStart, open);
    }
    void handleMessage(cMessage *msg) override {
        if (msg == complete) finishExchange();
        else if (msg == open) {
            if (skipIdlePeriods && std::all_of(occupied.begin(), occupied.end(),
                    [](const auto& group) { return group.empty(); }))
                return;
            boundary = simTime() + duration;
            // Later arrivals wait for the next opening, as in the full scan.
            contenders.assign(occupied[slot].begin(), occupied[slot].end());
            contend();
            slot = (slot + 1) % slots;
            scheduleAt(slot ? boundary : boundary + beaconInterval - slots * duration, open);
        }
        else {
            auto packet = check_and_cast<cPacket *>(msg);
            if (packet->getByteLength() > 2274) throw cRuntimeError("Report exceeds S1G profile");
            int i = msg->getArrivalGate()->getIndex();
            auto& queue = stations[i].queue;
            if (queue.size() >= size_t(par("queueCapacity").intValue())) {
                delete packet;
                ++overflow;
            }
            else {
                if (queue.empty()) occupied[slotFor(i)].insert(i);
                queue.push_back(packet);
                if (!open->isScheduled()) resumeSlots();
            }
        }
    }
    void finish() override {
        long queued = 0;
        for (auto& s : stations) queued += s.queue.size();
        recordScalar("attempts", attempts);
        recordScalar("collisions", collisions);
        recordScalar("retryDrops", expired);
        recordScalar("queueDrops", overflow);
        recordScalar("slotDeferrals", deferred);
        recordScalar("queued", queued);
    }
    ~HalowRaw() override {
        cancelAndDelete(open);
        cancelAndDelete(complete);
        for (auto& s : stations) for (auto packet : s.queue) delete packet;
    }
};
Define_Module(HalowRaw);
} // namespace inet
