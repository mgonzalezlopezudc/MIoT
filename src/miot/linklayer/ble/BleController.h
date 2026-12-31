// SPDX-License-Identifier: LGPL-3.0-or-later
#pragma once

#include <deque>
#include <optional>
#include <set>
#include "miot/linklayer/ble/BleInterface.h"
#include "miot/physicallayer/wireless/ble/BleRadio.h"

namespace inet::ble {

class BleController : public cSimpleModule
{
  private:
    using M = BleMessage;
    using Radio = physicallayer::BleRadio;
    enum State { IDLE, ADVERTISING, SCANNING, INITIATING, CENTRAL, PERIPHERAL };
    enum Timer { ADVANCE, WINDOW_END, TRANSMIT, TX_END, LISTEN, RESPONSE_END,
                 PREPARE, ANCHOR, EVENT_END, SUPERVISION, TERMINATE, TIMER_COUNT };
    struct Fragment {
        int llid;
        Bytes bytes;
        int transmissionId = 0;
    };
    Radio *radio = nullptr;
    State state = IDLE;
    cMessage *timers[TIMER_COUNT] = {};
    uint64_t address = 0, filter = 0;
    simtime_t turnaround, retune, reservedUntil;
    Bytes scheduledPacket;
    int channel = 37;
    bool active = false;
    simtime_t eventStart, windowEnd, replyAt;
    uint64_t target = 0;
    std::set<std::pair<int, uint64_t>> reported;
    int backoff = 1, upper = 1, streak = 0;
    int advertisements = 0, failures = 0;

    // Link state is per controller. The peer never sees this handle.
    int handle = 0;
    Connection link;
    std::optional<Connection> update;
    uint16_t instant = 0, event = 0;
    int unmapped = 0;
    bool established = false, inEvent = false, terminating = false;
    simtime_t anchor, synchronizedAt, lastValid;
    double clockRate = 1;
    int sn = 0, nesn = 0;
    std::deque<Fragment> queue;
    std::optional<Fragment> pending;
    int accepted = 0, repeats = 0;
    bool connected() const { return state == CENTRAL || state == PERIPHERAL; }
    void at(Timer timer, simtime_t time);
    void command(const M& command);
    void startGap(const M& command);
    void advance();
    void transmit(Bytes bytes, simtime_t start);
    void txEnd();
    void receivePacket(const Packet *packet);
    void advertisingPdu(int header, const Bytes& payload, simtime_t start);
    void scanResult(bool success);
    void create(bool central);
    void prepare();
    void dataTx(simtime_t start);
    void dataRx(int header, const Bytes& payload, simtime_t start, bool badCrc);
    bool control(const Bytes& payload);
    void eventEnd();
    void close(const char *reason);
  protected:
    void initialize() override;
    void handleMessage(cMessage *message) override;
    void finish() override;
  public:
    ~BleController() override;
};

} // namespace inet::ble
