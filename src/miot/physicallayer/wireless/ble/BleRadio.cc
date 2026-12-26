// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/physicallayer/wireless/ble/BleRadio.h"

#include "inet/mobility/contract/IMobility.h"
#include "inet/physicallayer/wireless/apsk/packetlevel/ApskReceiver.h"
#include "inet/physicallayer/wireless/apsk/packetlevel/ApskTransmission.h"
#include "inet/physicallayer/wireless/apsk/packetlevel/ApskTransmitter.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/INarrowbandSignalAnalogModel.h"
#include "miot/linklayer/ble/BlePacket.h"

namespace inet::physicallayer {

Define_Module(BleRadio);

// Use INET's band and power model without adding an APSK header or using
// modulation-specific BER curves. The packet already includes the preamble.
class BleTransmitter : public ApskTransmitter
{
    const ITransmission *createTransmission(const IRadio *radio, const Packet *packet, simtime_t start) const override
    {
        auto mobility = radio->getAntenna()->getMobility();
        auto position = mobility->getCurrentPosition();
        auto orientation = mobility->getCurrentAngularPosition();
        auto bits = packet->getDataLength();
        simtime_t duration = SimTime(bits.get(), SIMTIME_US);
        auto model = getAnalogModel()->createAnalogModel(0, 0, duration, centerFrequency, bandwidth, power);
        return new ApskTransmission(radio, packet, start, start + duration, 0, 0, duration,
                position, position, orientation, orientation, nullptr, nullptr, nullptr, nullptr,
                model, b(0), bits, modulation, bandwidth, -1, bitrate, codeRate);
    }
};
Define_Module(BleTransmitter);

class BleReceiver : public ApskReceiver
{
    bool computeIsReceptionSuccessful(const IListening *listening, const IReception *reception,
            IRadioSignal::SignalPart part, const IInterference *interference, const ISnir *snir) const override
    {
        for (auto other : *interference->getInterferingReceptions()) {
            auto band = dynamic_cast<const INarrowbandSignalAnalogModel *>(other->getAnalogModel());
            if (band && band->getCenterFrequency() == centerFrequency &&
                    other->getStartTime() < reception->getEndTime() && other->getEndTime() > reception->getStartTime()) {
                EV_INFO << "BLE overlap channelHz=" << centerFrequency.get() << endl;
                return false;
            }
        }
        return ApskReceiver::computeIsReceptionSuccessful(listening, reception, part, interference, snir);
    }
};
Define_Module(BleReceiver);

int BleRadio::frequencyMHz(int index)
{
    if (index < 0 || index >= 40)
        throw cRuntimeError("Invalid LE channel %d", index);
    return index == 37 ? 2402 : index == 38 ? 2426 : index == 39 ? 2480 :
            2404 + 2 * index + (index >= 11 ? 2 : 0);
}

void BleRadio::tune(int index)
{
    Enter_Method("tune(%d)", index);
    int mhz = frequencyMHz(index);
    if (index != channel) {
        abandonAttemptedReceptions();
        setCenterFrequency(Hz(mhz * 1e6));
        emit(listeningChangedSignal, this);
        channel = index;
    }
    EV_INFO << "BLE tune ch=" << index << " MHz=" << mhz << endl;
}

void BleRadio::setRadioMode(RadioMode mode)
{
    if (radioMode != mode) {
        if (radioMode == RADIO_MODE_RECEIVER)
            listening += simTime() - listenStart;
        if (mode == RADIO_MODE_RECEIVER)
            listenStart = simTime();
    }
    FlatRadioBase::setRadioMode(mode);
}

void BleRadio::handleSignal(WirelessSignal *signal)
{
    if (!isReceiverMode(radioMode))
        EV_INFO << "BLE missed-preamble ch=" << channel << endl;
    FlatRadioBase::handleSignal(signal);
}

void BleRadio::startTransmission(Packet *packet, IRadioSignal::SignalPart part)
{
    EV_INFO << "BLE air ch=" << channel << " bytes=" << ble::hex(packet->peekDataAsBytes()->getBytes()) << endl;
    FlatRadioBase::startTransmission(packet, part);
}

void BleRadio::endTransmission(cMessage *timer)
{
    EV_INFO << "BLE end ch=" << channel << endl;
    FlatRadioBase::endTransmission(timer);
}

void BleRadio::finish()
{
    if (radioMode == RADIO_MODE_RECEIVER)
        listening += simTime() - listenStart;
    recordScalar("receiverOnSeconds", listening.dbl());
    FlatRadioBase::finish();
}

} // namespace inet::physicallayer
