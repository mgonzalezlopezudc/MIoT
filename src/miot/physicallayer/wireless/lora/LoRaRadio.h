// SPDX-License-Identifier: LGPL-3.0-or-later
#pragma once

#include "inet/physicallayer/wireless/common/radio/packetlevel/Radio.h"
#include "LoRaMode.h"

namespace inet::lorawan {

// Only the byte chunk goes on air. These fields describe its waveform.
class AirPacket : public Packet {
  public:
    int hz, dr;
    bool down;
    double dbm;
    AirPacket(const std::vector<uint8_t> &bytes, int hz, int dr, bool down, double dbm);

    AirPacket *dup() const override { return new AirPacket(*this); }
};

class LoRaRadio : public physicallayer::Radio {
  private:
    int hz = 868100000, dr = -1;
    simtime_t latestStart = SimTime::getMaxTime(), blockedUntil;
    std::vector<LoRaRadio *> bank;
    int capacity = 1;
    int weak = 0, full = 0, overlap = 0, blocked = 0, late = 0, received = 0, transmitted = 0;
    simtime_t airtime;

  protected:
    void handleSignal(physicallayer::WirelessSignal *signal) override;
    void sendUp(Packet *packet) override;
    void startTransmission(Packet *packet, physicallayer::IRadioSignal::SignalPart part) override;
    void finish() override;

  public:
    simtime_t wakeTime() const { return switchingTimes[RADIO_MODE_SLEEP][RADIO_MODE_RECEIVER]; }

    int frequency() const { return hz; }

    void tune(int frequency, int rate, simtime_t lastStart);
    void monitor(int frequency, const std::vector<LoRaRadio *> &chains, int demodulators);
    void blockUntil(simtime_t end);
};
} // namespace inet::lorawan
