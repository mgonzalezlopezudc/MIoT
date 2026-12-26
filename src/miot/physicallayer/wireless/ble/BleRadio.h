// SPDX-License-Identifier: LGPL-3.0-or-later
#pragma once

#include "inet/physicallayer/wireless/common/base/packetlevel/FlatRadioBase.h"

namespace inet::physicallayer {

class BleRadio : public FlatRadioBase
{
  private:
    int channel = 37;
    simtime_t listenStart;
    simtime_t listening;
  protected:
    void handleSignal(WirelessSignal *signal) override;
    void startTransmission(Packet *packet, IRadioSignal::SignalPart part) override;
    void endTransmission(cMessage *timer) override;
    void finish() override;
  public:
    static int frequencyMHz(int index);
    void tune(int index);
    void setRadioMode(RadioMode mode) override;
};

} // namespace inet::physicallayer
