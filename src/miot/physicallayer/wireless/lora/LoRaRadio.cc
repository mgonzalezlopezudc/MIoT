// SPDX-License-Identifier: LGPL-3.0-or-later
#include "LoRaRadio.h"
#include "inet/common/ProtocolTag_m.h"
#include "inet/mobility/contract/IMobility.h"
#include "inet/physicallayer/wireless/common/base/packetlevel/ReceiverBase.h"
#include "inet/physicallayer/wireless/common/base/packetlevel/TransmissionBase.h"
#include "inet/physicallayer/wireless/common/base/packetlevel/TransmitterBase.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IInterference.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/IScalarSignalAnalogModel.h"
#include "inet/physicallayer/wireless/common/radio/packetlevel/ListeningDecision.h"

namespace inet::lorawan {
using namespace physicallayer;
Define_Module(LoRaRadio);

AirPacket::AirPacket(const std::vector<uint8_t> &bytes, int hz, int dr, bool down, double dbm)
    : Packet(down ? "LoRa downlink" : "LoRa uplink"), hz(hz), dr(dr), down(down), dbm(dbm)
{
    insertAtBack(makeShared<BytesChunk>(bytes));
    addTag<PacketProtocolTag>()->setProtocol(&Protocol::unknown);
}

class LoRaTransmitter : public TransmitterBase {
  public:
    std::ostream &printToStream(std::ostream &out, int, int) const override { return out << "LoRaTransmitter"; }

    const ITransmission *createTransmission(const IRadio *radio, const Packet *packet, simtime_t start) const override
    {
        auto frame = check_and_cast<const AirPacket *>(packet);
        auto mode = LoRaMode::at(frame->dr);
        auto duration = mode.airtime(frame->getByteLength(), frame->down);
        auto preamble = mode.preamble(), data = duration - preamble;
        auto mobility = radio->getAntenna()->getMobility();
        auto pos = mobility->getCurrentPosition();
        auto rotation = mobility->getCurrentAngularPosition();
        auto analog = getAnalogModel()->createAnalogModel(preamble, 0, data, Hz(frame->hz), Hz(125000), mW(math::dBmW2mW(frame->dbm)));
        return new TransmissionBase(radio, frame, start, start + duration, preamble, 0, data, pos, pos, rotation, rotation, nullptr,
                                    nullptr, nullptr, nullptr, analog);
    }
};

Define_Module(LoRaTransmitter);

static double powerDbm(const IReception *rx)
{
    auto power = check_and_cast<const IScalarSignalAnalogModel *>(rx->getAnalogModel())->getPower();
    return math::mW2dBmW(mW(power).get());
}

class LoRaReceiver : public ReceiverBase {
  public:
    const IListening *createListening(const IRadio *radio, simtime_t start, simtime_t end, const Coord &a,
                                      const Coord &b) const override
    {
        return getAnalogModel()->createListening(radio, start, end, a, b, Hz(check_and_cast<const LoRaRadio *>(radio)->frequency()),
                                                 Hz(125000));
    }

    const IListeningDecision *computeListeningDecision(const IListening *listening, const IInterference *) const override
    {
        // Class A does not perform carrier sensing.
        return new ListeningDecision(listening, false);
    }

    bool computeIsReceptionAttempted(const IListening *, const IReception *rx, IRadioSignal::SignalPart,
                                     const IInterference *) const override
    {
        auto f = dynamic_cast<const AirPacket *>(rx->getTransmission()->getPacket());
        return f && powerDbm(rx) >= LoRaMode::at(f->dr).sensitivityDbm;
    }

    bool computeIsReceptionSuccessful(const IListening *, const IReception *rx, IRadioSignal::SignalPart,
                                      const IInterference *interference, const ISnir *) const override
    {
        auto frame = check_and_cast<const AirPacket *>(rx->getTransmission()->getPacket());
        for (auto other : *interference->getInterferingReceptions()) {
            auto f = dynamic_cast<const AirPacket *>(other->getTransmission()->getPacket());
            if (f && f->hz == frame->hz && f->dr == frame->dr && powerDbm(other) >= LoRaMode::at(f->dr).sensitivityDbm &&
                other->getStartTime() < rx->getEndTime() && rx->getStartTime() < other->getEndTime())
                return false;
        }
        return true;
    }

    W computeSignalPower(const IListening *, const ISnir *snir, const IInterference *) const override
    {
        return check_and_cast<const IScalarSignalAnalogModel *>(snir->getReception()->getAnalogModel())->getPower();
    }
};

Define_Module(LoRaReceiver);

void LoRaRadio::tune(int frequency, int rate, simtime_t lastStart)
{
    Enter_Method("tune");
    hz = frequency;
    dr = rate;
    latestStart = lastStart;
    emit(listeningChangedSignal, 0L);
}

void LoRaRadio::monitor(int frequency, const std::vector<LoRaRadio *> &chains, int demodulators)
{
    hz = frequency;
    bank = chains;
    capacity = demodulators;
}

void LoRaRadio::blockUntil(simtime_t end)
{
    Enter_Method("blockUntil");
    blockedUntil = end;
    blocked += attemptedReceptionTimers.size();
    abandonAttemptedReceptions();
    updateTransceiverState();
    updateTransceiverPart();
}

void LoRaRadio::handleSignal(WirelessSignal *signal)
{
    auto f = dynamic_cast<const AirPacket *>(signal->getTransmission()->getPacket());
    if (f && f->hz == hz && (dr < 0 || f->dr == dr) && f->down == bank.empty() && isReceiverMode(radioMode)) {
        // Only actual arrivals occupy INET reception timers. Reading those timers
        // avoids a second allocation table and automatically releases on abort.
        size_t active = bank.empty() ? attemptedReceptionTimers.size() : 0;
        for (auto chain : bank)
            active += chain->attemptedReceptionTimers.size();
        if (simTime() < blockedUntil)
            ++blocked;
        else if (powerDbm(signal->getReception()) < LoRaMode::at(f->dr).sensitivityDbm)
            ++weak;
        else if (simTime() > latestStart)
            ++late;
        else if (active >= size_t(capacity))
            ++full;
        else {
            EV_INFO << "LoRa reception start=" << simTime() << " hz=" << hz << " dr=" << f->dr << endl;
            Radio::handleSignal(signal);
            return;
        }
    }
    delete signal;
}

void LoRaRadio::startTransmission(Packet *packet, IRadioSignal::SignalPart part)
{
    auto frame = check_and_cast<AirPacket *>(packet);
    auto duration = LoRaMode::at(frame->dr).airtime(frame->getByteLength(), frame->down);
    airtime += duration;
    ++transmitted;
    EV_INFO << "LoRa TX start=" << simTime() << " end=" << simTime() + duration << " hz=" << frame->hz << " dr=" << frame->dr
            << " bytes=" << frame->getByteLength() << " dBm=" << frame->dbm << endl;
    Radio::startTransmission(packet, part);
}

void LoRaRadio::sendUp(Packet *packet)
{
    if (packet->hasBitError())
        ++overlap;
    else
        ++received;
    EV_INFO << "LoRa reception end=" << simTime() << " success=" << !packet->hasBitError() << endl;
    Radio::sendUp(packet);
}

void LoRaRadio::finish()
{
    recordScalar("weak", weak);
    recordScalar("capacityLoss", full);
    recordScalar("overlap", overlap);
    recordScalar("txBlocked", blocked);
    recordScalar("latePreamble", late);
    recordScalar("receptions", received);
    recordScalar("transmissions", transmitted);
    recordScalar("airtime", airtime);
    Radio::finish();
}
} // namespace inet::lorawan
