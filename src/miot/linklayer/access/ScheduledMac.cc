// SPDX-License-Identifier: LGPL-3.0-or-later
#include <algorithm>
#include <map>
#include <set>
#include <numeric>
#include "inet/mobility/contract/IMobility.h"
#include "inet/common/ProtocolTag_m.h"
#include "inet/common/packet/chunk/BytesChunk.h"
#include "inet/linklayer/acking/AckingMac.h"
#include "inet/linklayer/acking/AckingMacHeader_m.h"
#include "inet/linklayer/common/MacAddressTag_m.h"
#include "inet/physicallayer/wireless/apsk/packetlevel/ApskRadio.h"
#include "inet/physicallayer/wireless/common/contract/packetlevel/SignalTag_m.h"

namespace inet {
using namespace physicallayer;

// The scalar propagation model sees complete OFDM symbols or complete
// subframes. Padding is removed by the radio before delivery to the MAC.
class AccessRadio : public ApskRadio
{
    b computePaddingLength(b length, const ConvolutionalCode *, const ApskModulationBase *) const override
    {
        int symbol = par("symbolBits");
        if (symbol) {
            auto bits = length.get() + 6; // SERVICE is the eight-bit PHY header.
            return b(6 + (symbol - bits % symbol) % symbol);
        }
        auto bitsPerGrant = getParentModule()->par("resourceBlocks").intValue() * 120;
        return b((bitsPerGrant - length.get() % bitsPerGrant) % bitsPerGrant);
    }
};
Define_Module(AccessRadio);

class ScheduledMac : public AckingMac
{
    enum Control { BEACON = 1, ASSOCIATE, ASSOCIATED, ACK, PREAMBLE, RAR, CONNECT,
                   SETUP, SCHEDULING_REQUEST, GRANT, RELEASE, HANDOVER, PAGE };
    enum State { IDLE, WAIT_RAR, WAIT_SETUP, CONNECTED, WAIT_GRANT, WAIT_ACK, PAGING, PSM };
    State state = IDLE;
    cMessage *clock = nullptr, *action = nullptr, *deadline = nullptr, *power = nullptr, *handover = nullptr;
    bool ap = false, s1g = false, nb = false, associated = false, lostAck = false;
    bool sleeping = false;
    int aid = 0, cell = 0, cycle = 0, retries = 0, sequence = 0, pendingAction = 0;
    simtime_t interval, slot, sleepStart, asleep, slotEnd, activeUntil, grantFree, uplinkEnd;
    simtime_t rawRoundTripDelay;
    struct WakeAgreement { int first, period; };
    std::map<MacAddress, WakeAgreement> agreements;
    int wakePeriod = 1;
    std::map<MacAddress, simtime_t> releasedAt;
    long pageAttempts = 0, pageResponses = 0;
    MacAddress base;
    simtime_t betterSince = -1;

    // Geometry is a proxy for received power only in this equal-power,
    // free-space example. Cell IDs are one-based indices in the base vector.
    bool targetPreferred()
    {
        auto host = getParentModule()->getParentModule();
        auto position = check_and_cast<IMobility *>(host->getSubmodule("mobility"))->getCurrentPosition();
        auto distance = [&](int id) {
            auto station = host->getParentModule()->getSubmodule("base", id - 1);
            if (!station) throw cRuntimeError("No base for measured cell %d", id);
            return position.distance(check_and_cast<IMobility *>(station->getSubmodule("mobility"))->getCurrentPosition());
        };
        if (distance(par("targetCell")) + par("distanceMargin").doubleValue() >= distance(cell))
            betterSince = -1;
        else if (betterSince < 0)
            betterSince = simTime();
        return betterSince >= 0 && simTime() - betterSince >= SimTime(par("timeToTrigger"));
    }
    std::map<MacAddress, int> members, received;
    long associations = 0, sent = 0, delivered = 0, duplicates = 0, lost = 0, retransmissions = 0;
    long wakeups = 0, grants = 0, deferrals = 0, pages = 0, psmEntries = 0, transfers = 0, resources = 0;
    long rawGroupExclusions = 0, assignedBlockMs = 0, incompatibleGrants = 0;
    static simtime_t us(int value) { return SimTime(value, SIMTIME_US); }
    MacAddress local() const { return networkInterface->getMacAddress(); }
    int segment(int id) const { return (id >> 6) % par("timSegments").intValue(); }
    bool transmitting() const { return radio->getTransmissionState() == IRadio::TRANSMISSION_STATE_TRANSMITTING; }

    void sleep(bool value)
    {
        if (value == sleeping) return;
        sleeping = value;
        if (value) sleepStart = simTime();
        else {
            asleep += simTime() - sleepStart;
            ++wakeups;
        }
        radio->setRadioMode(value ? IRadio::RADIO_MODE_SLEEP : IRadio::RADIO_MODE_RECEIVER);
    }

    void sendControl(Control type, MacAddress destination, int value, simtime_t delay)
    {
        static const char *names[] = {"", "S1gBeacon", "AssociationRequest", "AssociationResponse",
            "DataAck", "Preamble", "RandomAccessResponse", "RrcConnectionRequest",
            "RrcConnectionSetup", "SchedulingRequest", "UplinkGrant", "RrcRelease", "HandoverAccess", "Paging"};
        auto frame = new Packet(names[type]);
        auto h = makeShared<AckingMacHeader>();
        h->setChunkLength(B((type == ACK || type == PAGE) ? 14 : type == BEACON ? 37 : type == GRANT ? 20 : 24));
        h->setSrc(local());
        h->setDest(destination);
        // Negative protocol identifiers are private to the simulated link.
        h->setNetworkProtocol(-int(type));
        h->setSrcModuleId(value);
        frame->insertAtFront(h);
        if (type == BEACON) {
            // IEEE 802.11-2024 Fig. 9-775. The last three octets of our
            // 40-byte beacon carry Page Index, Start AID and End AID.
            int first = par("rawGroupStart"), last = par("rawGroupEnd");
            int group = (first >> 11) | ((first & 2047) << 2) | ((last & 2047) << 13);
            frame->insertAtBack(makeShared<BytesChunk>(std::vector<uint8_t>{
                    uint8_t(group), uint8_t(group >> 8), uint8_t(group >> 16)}));
        }
        else if (type == GRANT) {
            // Private four-byte grant carried inside the existing 24-byte
            // control budget. The sender of the grant owns the reservation.
            auto duration = SimTime(par("grantDuration")).inUnit(SIMTIME_MS);
            frame->insertAtBack(makeShared<BytesChunk>(std::vector<uint8_t>{
                    uint8_t(duration), uint8_t(duration >> 8),
                    uint8_t(par("resourceBlocks").intValue()), uint8_t(par("repetitions").intValue())}));
        }
        frame->addTag<PacketProtocolTag>()->setProtocol(&Protocol::ackingMac);
        controls.insert(frame);
        scheduleAfter(delay, frame);
    }

    void plan(int type, simtime_t after)
    {
        pendingAction = type;
        rescheduleAfter(after, action);
    }

    void request()
    {
        if (s1g || !currentTxFrame || action->isScheduled() || state == WAIT_ACK ||
                state == WAIT_RAR || state == WAIT_SETUP || state == WAIT_GRANT)
            return;
        if (ap) {
            auto dest = currentTxFrame->getTag<MacAddressReq>()->getDestAddress();
            if (members.count(dest)) {
                plan(0, std::max(us(1000), grantFree - simTime()));
                return;
            }
            // Outside the active timer the base buffers downlink data until
            // the device itself re-establishes the connection.
            auto last = releasedAt.find(dest);
            if (last == releasedAt.end()) return;
            simtime_t period = par("pagingCycle");
            auto at = last->second + period - us(3500);
            if (at <= simTime())
                at += period * (1 + (simTime() - at).raw() / period.raw());
            if (at + airtime(14) < last->second + SimTime(par("activeTime")))
                plan(PAGE, at - simTime());
            return;
        }
        cancelEvent(power);
        sleep(false);
        if (state == CONNECTED)
            plan(SCHEDULING_REQUEST, us(1000));
        else {
            state = IDLE;
            auto next = (simTime().raw() / interval.raw() + 1) * interval.raw();
            plan(PREAMBLE, SimTime::fromRaw(next) - simTime() + us(1000 * intuniform(0, 3)));
        }
    }

    void processUpperPacket() override
    {
        if (!currentTxFrame && canDequeuePacket()) {
            currentTxFrame = dequeuePacket();
            ++sequence;
            retries = 0;
        }
        request();
    }

    void finishPacket(bool ok)
    {
        cancelEvent(deadline);
        if (ok) ++sent;
        else ++lost;
        deleteCurrentTxFrame();
        state = associated ? CONNECTED : IDLE;
        if (!s1g && !ap && associated) rescheduleAfter(par("inactivity"), power);
        processUpperPacket();
    }

    simtime_t airtime(int bytes) const
    {
        if (s1g) {
            int bits = par("mcs").intValue() == 10 ? 6 : 12;
            return us(560 + 40 * ((8 * bytes + 14 + bits - 1) / bits));
        }
        int perMs = 120 * par("resourceBlocks").intValue();
        return us(1000 * par("repetitions").intValue() * ((8 * (bytes + 1) + perMs - 1) / perMs));
    }

    void sendData()
    {
        if (!currentTxFrame || state == WAIT_ACK) return;
        auto air = airtime(currentTxFrame->getByteLength() + headerLength);
        auto ack = airtime(14) + (s1g ? us(160) : us(4000));
        if (!s1g && (ap ? air > SimTime(par("grantDuration")) : simTime() + air > uplinkEnd)) {
            ++deferrals;
            finishPacket(false);
            return;
        }
        if (s1g && (simTime() + air + ack + rawRoundTripDelay > slotEnd ||
                radio->getReceptionState() != IRadio::RECEPTION_STATE_IDLE)) {
            ++deferrals;
            return;
        }
        auto packet = currentTxFrame->dup();
        encapsulate(packet);
        auto h = packet->removeAtFront<AckingMacHeader>();
        h->setSrcModuleId(sequence);
        if (!s1g && !ap) h->setDest(base);
        packet->insertAtFront(h);
        if (!s1g) resources += par("resourceBlocks").intValue() * air.inUnit(SIMTIME_MS);
        radio->setRadioMode(IRadio::RADIO_MODE_TRANSMITTER);
        sendDown(packet);
        if (h->getDest().isMulticast()) {
            finishPacket(true);
            return;
        }
        state = WAIT_ACK;
        rescheduleAfter(air + ack + us(500), deadline);
    }

    void beacon()
    {
        int index = cycle % par("timSegments").intValue();
        int indicated = 0;
        if (currentTxFrame) {
            auto dest = currentTxFrame->getTag<MacAddressReq>()->getDestAddress();
            auto it = members.find(dest);
            if (it != members.end() && segment(it->second) == index) {
                auto agreement = agreements.at(dest);
                if ((cycle - agreement.first) % agreement.period == 0)
                    indicated = it->second;
            }
        }
        // The private control field carries a common offset proxy, not a beacon FCS.
        int offset = par("sharedRawOffset").boolValue() ? (64 | (cycle % par("rawSlots").intValue())) : 0;
        ++cycle;
        sendControl(BEACON, MacAddress::BROADCAST_ADDRESS, (offset << 20) | (index << 13) | indicated, SIMTIME_ZERO);
        if (indicated) {
            slotEnd = simTime() + us(18000);
            plan(0, us(9000));
        }
        scheduleAfter(interval, clock);
    }

    void onBeacon(MacAddress sender, int info, int group, const Packet& packet)
    {
        if (ap || !s1g || (associated && base != sender)) return;
        base = sender;
        auto elapsed = airtime(40);
        if (!associated)
            plan(ASSOCIATE, us(500 + intuniform(0, 15) * 260));
        else {
            if ((info & 8191) == aid) ++pages;
            int page = (group & 3) << 11;
            int first = page | ((group >> 2) & 2047);
            int last = page | (group >> 13);
            bool inGroup = group == 0 || (first <= aid && aid <= last);
            if (inGroup) {
                // The AP creates and transmits this beacon at the same simulation time.
                // On the fixed link, the observed one-way delay applies to both DATA and ACK.
                rawRoundTripDelay = 2 * (packet.getTag<SignalTimeInd>()->getStartTime() - packet.getCreationTime());
                int offset = (info & (1 << 26)) ? (info >> 20) & 63 : cycle;
                int index = (aid + offset) % par("rawSlots").intValue();
                auto start = us(20000) + slot * index - elapsed;
                slotEnd = simTime() + start + slot;
                if (currentTxFrame)
                    plan(0, start + us(264 + 52 * intuniform(0, (16 << std::min(retries, 6)) - 1)));
            }
            else if (currentTxFrame)
                ++rawGroupExclusions;
            if (wakePeriod > 1) {
                rescheduleAfter(us(20000) + slot * par("rawSlots").intValue() - elapsed, power);
                rescheduleAfter(interval * wakePeriod - elapsed - us(100), clock);
            }
        }
        ++cycle;
    }

    void control(Control type, MacAddress peer, int value)
    {
        if (type == ACK) {
            if (state == WAIT_ACK && value == sequence && currentTxFrame &&
                peer == ((s1g || ap) ? currentTxFrame->getTag<MacAddressReq>()->getDestAddress() : base))
                finishPacket(true);
            return;
        }
        if (ap) {
            if (s1g && type == ASSOCIATE) {
                int id = value & 8191;
                int period = value >> 13;
                if (!id || period < 1 || period > 65535) return;
                for (auto& entry : members)
                    if (entry.second == id && entry.first != peer) return;
                // Visit every rotating TIM segment, even when the requested
                // period and segment count have a common divisor.
                while (std::gcd(period, int(par("timSegments").intValue())) != 1) --period;
                members[peer] = id;
                agreements[peer] = {cycle, period};
                sendControl(ASSOCIATED, peer, (period << 13) | id, us(160));
            }
            if (s1g || value != cell) return;
            if (type == PREAMBLE || type == HANDOVER)
                sendControl(RAR, peer, cell, us(2000));
            else if (type == CONNECT) {
                members[peer] = cell;
                releasedAt.erase(peer);
                sendControl(SETUP, peer, cell, us(2000));
                if (currentTxFrame && currentTxFrame->getTag<MacAddressReq>()->getDestAddress() == peer &&
                        state != WAIT_ACK) {
                    cancelEvent(action);
                    // Allow a mobile-originated scheduling request to arrive
                    // before sending a buffered downlink on this half-duplex link.
                    plan(0, us(4500) + 2 * airtime(24));
                }
            }
            else if (type == SCHEDULING_REQUEST && members.count(peer)) {
                auto at = std::max(simTime() + us(1000), grantFree);
                sendControl(GRANT, peer, cell, at - simTime());
                grantFree = at + airtime(24) + us(1000) + SimTime(par("grantDuration")) +
                        us(4000) + airtime(14) + us(500);
                if (action->isScheduled() && !pendingAction && action->getArrivalTime() < grantFree)
                    rescheduleAt(grantFree, action);
                ++grants;
            }
            else if (type == RELEASE) {
                members.erase(peer);
                releasedAt[peer] = simTime();
                if (currentTxFrame && currentTxFrame->getTag<MacAddressReq>()->getDestAddress() == peer &&
                        state != WAIT_ACK) {
                    cancelEvent(action);
                    request();
                }
            }
        }
        else if (s1g && type == ASSOCIATED && peer == base && (value & 8191) == aid && (value >> 13) > 0) {
            wakePeriod = value >> 13;
            if (!associated) ++associations;
            state = CONNECTED;
            associated = true;
        }
        else if (!s1g && value == cell) {
            if (type == PAGE && peer == base && state == PAGING && simTime() < activeUntil) {
                ++pageResponses;
                cancelEvent(power);
                state = IDLE;
                plan(PREAMBLE, us(1000));
            }
            else if (type == RAR && state == WAIT_RAR) {
                base = peer;
                state = WAIT_SETUP;
                sendControl(CONNECT, peer, cell, us(1000));
                rescheduleAfter(interval * 2, deadline);
            }
            else if (type == SETUP && peer == base && state == WAIT_SETUP) {
                cancelEvent(deadline);
                ++associations;
                associated = true;
                state = CONNECTED;
                if (currentTxFrame) request();
                else rescheduleAfter(par("inactivity"), power);
            }

        }
    }

    void handleLowerPacket(Packet *packet) override
    {
        if (packet->hasBitError()) { delete packet; return; }
        auto h = packet->peekAtFront<AckingMacHeader>();
        if (h->getDest() != local() && !h->getDest().isMulticast()) { delete packet; return; }
        auto peer = h->getSrc();
        int serial = h->getSrcModuleId();
        if (h->getNetworkProtocol() < 0) {
            if (h->getNetworkProtocol() == -BEACON) {
                if (packet->getDataLength() == h->getChunkLength() + B(3)) {
                    const auto group = packet->peekAtBack<BytesChunk>(B(3));
                    const auto& bytes = group->getBytes();
                    onBeacon(peer, serial, bytes[0] | (bytes[1] << 8) | (bytes[2] << 16), *packet);
                }
            }
            else if (h->getNetworkProtocol() == -GRANT) {
                if (!ap && !s1g && peer == base && serial == cell && state == WAIT_GRANT &&
                        packet->getDataLength() == h->getChunkLength() + B(4)) {
                    const auto grant = packet->peekAtBack<BytesChunk>(B(4));
                    const auto& bytes = grant->getBytes();
                    int duration = bytes[0] | (bytes[1] << 8);
                    if (duration && bytes[2] == par("resourceBlocks").intValue() &&
                            bytes[3] == par("repetitions").intValue()) {
                        cancelEvent(deadline);
                        ++grants;
                        assignedBlockMs += duration * bytes[2];
                        state = CONNECTED;
                        uplinkEnd = simTime() + us(1000) + SimTime(duration, SIMTIME_MS);
                        plan(0, us(1000));
                    }
                    else
                        ++incompatibleGrants;
                }
            }
            else
                control(Control(-h->getNetworkProtocol()), peer, serial);
            delete packet;
            return;
        }
        if ((ap && !members.count(peer)) || (!ap && (!associated || peer != base))) {
            delete packet;
            return;
        }
        if (!h->getDest().isMulticast()) {
            if (!lostAck && par("loseFirstAck").boolValue()) lostAck = true;
            else sendControl(ACK, peer, serial, us(s1g ? 160 : 4000));
        }
        if (received[peer] >= serial) {
            ++duplicates;
            delete packet;
            return;
        }
        received[peer] = serial;
        if (!ap && !s1g && state == CONNECTED && !currentTxFrame)
            rescheduleAfter(par("inactivity"), power);
        ++delivered;
        decapsulate(packet);
        sendUp(packet);
    }

    void powerEvent()
    {
        if (s1g) {
            if (!transmitting() && state != WAIT_ACK) sleep(true);
        }
        else if (state == CONNECTED && !currentTxFrame) {
            sendControl(RELEASE, base, cell, SIMTIME_ZERO);
            associated = false;
            state = PAGING;
            activeUntil = simTime() + SimTime(par("activeTime"));
            scheduleAfter(airtime(24) + us(100), power);
        }
        else if (state == PAGING) {
            if (simTime() >= activeUntil) {
                ++psmEntries;
                state = PSM;
                sleep(true);
                scheduleAfter(par("psmDuration"), power);
            }
            else {
                sleep(!sleeping);
                scheduleAfter(sleeping ? SimTime(par("pagingCycle")) - us(4000) : us(4000), power);
            }
        }
        else if (state == PSM) {
            sleep(false);
            state = IDLE;
        }
    }

    void handleSelfMessage(cMessage *msg) override
    {
        if (msg == clock) {
            if (ap) beacon(); else sleep(false);
        }
        else if (msg == power) powerEvent();
        else if (msg == handover) {
            if (par("measurementInterval").doubleValue() > 0 && !targetPreferred()) {
                scheduleAfter(par("measurementInterval"), handover);
                return;
            }
            if (transmitting() || state == WAIT_ACK) {
                scheduleAfter(us(1000), handover);
                return;
            }
            cancelEvent(action);
            cancelEvent(deadline);
            cancelEvent(power);
            sleep(false);
            associated = false;
            state = IDLE;
            ++transfers;
            cell = par("targetCell").intValue();
            plan(HANDOVER, us(1000));
        }
        else if (msg == deadline) {
            if (!currentTxFrame) {
                // A failed paging response or handover has no uplink SDU to retry.
                associated = false;
                state = IDLE;
                return;
            }
            if (++retries > par("maxRetries").intValue()) finishPacket(false);
            else {
                ++retransmissions;
                state = associated ? CONNECTED : IDLE;
                request();
            }
        }
        else if (msg == action) {
            if (transmitting()) { scheduleAfter(us(1000), action); return; }
            if (!pendingAction) sendData();
            else if (ap && pendingAction == PAGE) {
                auto peer = currentTxFrame->getTag<MacAddressReq>()->getDestAddress();
                if (!members.count(peer)) {
                    ++pageAttempts;
                    sendControl(PAGE, peer, cell, SIMTIME_ZERO);
                }
                request();
            }
            else if (s1g) sendControl(ASSOCIATE, base, (int(par("twtPeriod").intValue()) << 13) | aid, SIMTIME_ZERO);
            else {
                bool sr = pendingAction == SCHEDULING_REQUEST;
                state = sr ? WAIT_GRANT : WAIT_RAR;
                sendControl(Control(pendingAction), sr ? base : MacAddress::BROADCAST_ADDRESS, cell, SIMTIME_ZERO);
                scheduleAfter(2 * interval, deadline);
            }
        }
        else if (auto packet = dynamic_cast<Packet *>(msg)) {
            controls.erase(packet);
            if (transmitting() || sleeping) { delete packet; return; }
            radio->setRadioMode(IRadio::RADIO_MODE_TRANSMITTER);
            sendDown(packet);
        }
        else AckingMac::handleSelfMessage(msg);
    }

    std::set<Packet *> controls;
    void receiveSignal(cComponent *, simsignal_t id, intval_t value, cObject *) override
    {
        Enter_Method_Silent();
        if (id != IRadio::transmissionStateChangedSignal) return;
        auto previous = transmissionState;
        transmissionState = IRadio::TransmissionState(value);
        if (previous == IRadio::TRANSMISSION_STATE_TRANSMITTING && transmissionState == IRadio::TRANSMISSION_STATE_IDLE) {
            radio->setRadioMode(IRadio::RADIO_MODE_RECEIVER);
            if (!currentTxFrame) processUpperPacket();
        }
    }

    void initialize(int stage) override
    {
        AckingMac::initialize(stage);
        if (stage != INITSTAGE_LOCAL) return;
        ap = par("coordinator");
        s1g = par("technology").stdstringValue() == "S1G";
        nb = par("technology").stdstringValue() == "NB-IoT";
        aid = par("stationId");
        cell = par("cellId");
        interval = par("beaconInterval");
        slot = par("slotDuration");
        int slots = par("rawSlots"), periods = par("twtPeriod"), mcs = par("mcs");
        int first = par("rawGroupStart"), last = par("rawGroupEnd");
        if (aid < 1 || aid > 8191 || slots < 1 || slots > 63 || periods < 1 || periods > 65535 ||
            par("timSegments").intValue() < 1 || par("timSegments").intValue() > 128 ||
            par("maxRetries").intValue() < 0 || slot <= 0 || interval <= 0 ||
            (s1g && (us(20000) + slots * slot >= interval || (mcs != 0 && mcs != 10) ||
                !((first == 0 && last == 0) ||
                  (first >= 1 && first <= last && last <= 8191 && (first >> 11) == (last >> 11))))) ||
            par("resourceBlocks").intValue() < 1 || par("resourceBlocks").intValue() > (nb ? 1 : 6) ||
            par("repetitions").intValue() < 1 || par("repetitions").intValue() > 128 ||
            par("pagingCycle").doubleValue() <= 0.004 || par("psmDuration").doubleValue() <= 0 ||
            par("activeTime").doubleValue() < 0 || par("inactivity").doubleValue() <= 0 ||
            par("grantDuration").doubleValue() <= 0 || cell < 1 ||
            par("measurementInterval").doubleValue() < 0 || par("distanceMargin").doubleValue() < 0 ||
            par("timeToTrigger").doubleValue() < 0 ||
            ((par("measurementInterval").doubleValue() > 0 || par("handoverAt").doubleValue() >= 0) &&
             (nb || s1g || ap || par("targetCell").intValue() < 1 || par("targetCell").intValue() == cell ||
              (par("measurementInterval").doubleValue() > 0 && par("handoverAt").doubleValue() >= 0))))
            throw cRuntimeError("Invalid packet radio configuration");
        if (!s1g && ap) {
            simtime_t duration = par("grantDuration");
            auto ms = duration.inUnit(SIMTIME_MS);
            if (ms < 1 || ms > 65535 || duration != SimTime(ms, SIMTIME_MS))
                throw cRuntimeError("A cellular grant must occupy 1..65535 whole subframes");
        }
        clock = new cMessage("beaconOrWake");
        deadline = new cMessage("responseDeadline");
        power = new cMessage("powerState");
        action = new cMessage("channelAccess");
        handover = new cMessage("handover");
    }

    void handleStartOperation(LifecycleOperation *operation) override
    {
        if (ap && s1g) scheduleAfter(us(1000), clock);
        if (par("handoverAt").doubleValue() >= 0) scheduleAfter(par("handoverAt"), handover);
        if (par("measurementInterval").doubleValue() > 0 && cell != par("targetCell").intValue())
            scheduleAfter(par("measurementInterval"), handover);
        AckingMac::handleStartOperation(operation);
    }

    void resetAccess()
    {
        for (auto t : {clock, deadline, power, action, handover}) cancelEvent(t);
        for (auto frame : controls) cancelAndDelete(frame);
        controls.clear();
        if (sleeping) asleep += simTime() - sleepStart;
        sleeping = associated = false;
        state = IDLE;
        members.clear();
        agreements.clear();
        releasedAt.clear();
        betterSince = -1;
        wakePeriod = 1;
        grantFree = uplinkEnd = SIMTIME_ZERO;
    }
    void handleStopOperation(LifecycleOperation *op) override { resetAccess(); AckingMac::handleStopOperation(op); }
    void handleCrashOperation(LifecycleOperation *op) override { resetAccess(); AckingMac::handleCrashOperation(op); }

    using cListener::finish;
    void finish() override
    {
        recordScalar("associations", associations);
        if (s1g && !ap) recordScalar("wakePeriodBeacons", wakePeriod);
        recordScalar("acknowledged", sent);
        recordScalar("uniqueDeliveries", delivered);
        recordScalar("duplicates", duplicates);
        recordScalar("retryDrops", lost);
        recordScalar("retries", retransmissions);
        recordScalar("slotDeferrals", deferrals);
        if (s1g && !ap) recordScalar("rawGroupExclusions", rawGroupExclusions);
        recordScalar("timIndications", pages);
        recordScalar("grants", grants);
        recordScalar("resourceBlockMs", resources);
        if (!ap && !s1g) {
            recordScalar("assignedResourceBlockMs", assignedBlockMs);
            recordScalar("incompatibleGrants", incompatibleGrants);
        }
        recordScalar("psmEntries", psmEntries);
        recordScalar("pagingAttempts", pageAttempts);
        recordScalar("pagingResponses", pageResponses);
        recordScalar("cellChanges", transfers);
        recordScalar("wakeups", wakeups);
        recordScalar("sleepSeconds", (asleep + (sleeping ? simTime() - sleepStart : SIMTIME_ZERO)).dbl());
    }
  public:
    ~ScheduledMac() override {
        for (auto t : {clock, deadline, power, action, handover}) cancelAndDelete(t);
        for (auto frame : controls) cancelAndDelete(frame);
    }
};
Define_Module(ScheduledMac);
} // namespace inet
