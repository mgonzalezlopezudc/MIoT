// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/linklayer/ble/BleController.h"

namespace inet::ble {

static simtime_t us(int value) { return SimTime(value, SIMTIME_US); }

void BleController::create(bool central)
{
    for (auto timer : timers)
        cancelEvent(timer);
    radio->setRadioMode(Radio::RADIO_MODE_OFF);
    state = central ? CENTRAL : PERIPHERAL;
    handle = handle ? handle + 1 : (address & 0xff) + 1;
    sn = nesn = unmapped = event = 0;
    established = terminating = false;
    lastValid = synchronizedAt = simTime();
    anchor = simTime() + us(2500) / clockRate;
    at(SUPERVISION, simTime() + us(link.timeout * 10000) / clockRate);
    at(PREPARE, anchor - us(1250) - retune - us(40));
    EV_INFO << "BLE created handle=" << handle << " csa=" << (link.algorithm2 ? 2 : 1)
            << " access=" << link.access << " init=" << link.init << endl;
}

void BleController::prepare()
{
    if (update && event == instant) {
        bool timingChanged = link.timeout != update->timeout || link.interval != update->interval;
        link = *update;
        update.reset();
        EV_INFO << "BLE applied event=" << event << " map=" << link.map << " interval=" << link.interval
                << " timeout=" << link.timeout << endl;
        if (timingChanged)
            rescheduleAt(anchor + us(link.timeout * 10000) / clockRate, timers[SUPERVISION]);
    }
    inEvent = true;
    channel = link.channel(event, unmapped);
    radio->tune(channel);
    EV_INFO << "BLE event=" << event << " ch=" << channel << " unmapped=" << unmapped
            << " anchor=" << anchor << " sn=" << sn << " nesn=" << nesn << endl;
    if (state == CENTRAL)
        at(ANCHOR, anchor);
    else
        at(LISTEN, simTime() + retune);
    // One exchange per event. Leave time for the full initial transmit window.
    at(EVENT_END, anchor + us(1200) + (state == PERIPHERAL ? anchor - simTime() - retune : SIMTIME_ZERO));
}

void BleController::dataTx(simtime_t start)
{
    if (!pending) {
        if (queue.empty())
            pending = Fragment{1, {}};
        else {
            pending = std::move(queue.front());
            queue.pop_front();
        }
    }
    bool more = !queue.empty() || (state == PERIPHERAL && timers[TERMINATE]->isScheduled());
    int header = pending->llid | (nesn << 2) | (sn << 3) | (more ? 16 : 0);
    transmit(encode(header, pending->bytes, link.access, link.init), start);
}

void BleController::dataRx(int header, const Bytes& payload, simtime_t start, bool badCrc)
{
    if (state == PERIPHERAL)
        anchor = synchronizedAt = start;
    if (!established) {
        established = true;
        EV_INFO << "BLE established event=" << event << " anchor=" << anchor << " badCrc=" << badCrc << endl;
        send(new M(M::CONNECTED, handle), "hostOut");
    }
    if (!badCrc) {
        lastValid = simTime();
        EV_INFO << "BLE reset event=" << event << " lastValid=" << lastValid << endl;
        rescheduleAt(lastValid + us(link.timeout * 10000) / clockRate, timers[SUPERVISION]);
        if (pending && ((header >> 2) & 1) != sn) {
            bool done = pending->llid == 3 && pending->bytes[0] == 2;
            pending.reset();
            sn ^= 1;
            if (done) {
                close("terminated");
                return;
            }
        }
        int llid = header & 3;
        if (((header >> 3) & 1) != nesn) {
            repeats++;
            EV_INFO << "BLE duplicate event=" << event << endl;
        }
        else if (!payload.empty() && llid != 3 && event == par("fullEvent").intValue())
            EV_INFO << "BLE full event=" << event << endl;
        else {
            nesn ^= 1;
            if (llid == 3) {
                if (payload.size() == 2 && payload[0] == 2)
                    terminating = true;
                else if (state != PERIPHERAL || !control(payload)) {
                    close("invalid-control");
                    return;
                }
            }
            else if (!payload.empty()) {
                auto fragment = new M(M::RECEIVE, handle, payload);
                fragment->llid = llid;
                fragment->event = event;
                send(fragment, "hostOut");
                accepted++;
            }
        }
    }
    // A Peripheral-initiated termination requires one final Central ACK.
    // Other queued traffic waits for the next event even when MD is set.
    if (state == PERIPHERAL || terminating)
        dataTx(simTime() + us(150));
}

bool BleController::control(const Bytes& payload)
{
    if (update)
        return false;
    Connection next = link;
    if (payload.size() == 8 && payload[0] == 1)
        next.map = read(payload, 1, 5);
    else if (payload.size() == 12 && payload[0] == 0 && payload[1] == 2 && read(payload, 2, 2) == 0) {
        next.interval = read(payload, 4, 2);
        next.latency = read(payload, 6, 2);
        next.timeout = read(payload, 8, 2);
    }
    else
        return false;
    uint16_t when = read(payload, payload.size() - 2, 2);
    uint16_t ahead = when - event;
    if (!next.valid() || ahead < (state == CENTRAL ? 6 : 1) || ahead >= 32768)
        return false;
    instant = when;
    update = next;
    return true;
}

void BleController::eventEnd()
{
    inEvent = false;
    radio->setRadioMode(Radio::RADIO_MODE_OFF);
    if (!established && event == 5) {
        close("establishment-failed");
        return;
    }
    if (!timers[SUPERVISION]->isScheduled()) {
        close("supervision");
        return;
    }
    if (established) {
        auto end = new M(M::EVENT_END, handle);
        end->event = event;
        send(end, "hostOut");
    }
    event++;
    anchor += us(link.interval * 1250) / clockRate;
    // Include both sleep clocks (500 ppm SCA class 0 and the local clock)
    // and 16 us uncertainty per side. Before synchronization search the
    // entire 2.5 ms transmit window at each predicted anchor.
    simtime_t widening = 0;
    if (state == PERIPHERAL) {
        widening = (anchor - synchronizedAt) * (0.0005 + std::abs(clockRate - 1)) + us(32);
        if (!established)
            widening += us(1250);
    }
    at(PREPARE, anchor - retune - widening);
}

void BleController::close(const char *reason)
{
    EV_INFO << "BLE closed reason=" << reason << " event=" << event << " lastValid=" << lastValid << endl;
    for (auto timer : timers)
        cancelEvent(timer);
    radio->setRadioMode(Radio::RADIO_MODE_OFF);
    queue.clear();
    pending.reset();
    update.reset();
    scheduledPacket.clear();
    inEvent = false;
    state = IDLE;
    send(new M(M::CLOSED, handle), "hostOut");
}

} // namespace inet::ble
