// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/linklayer/ble/BleController.h"

#include "inet/common/ProtocolTag_m.h"
#include "inet/common/packet/chunk/BytesChunk.h"

namespace inet::ble {

Define_Module(BleController);

extern const Protocol bleProtocol("miotBle", "Bluetooth LE");
static simtime_t us(int value) { return SimTime(value, SIMTIME_US); }
static simtime_t airtime(const Bytes& bytes) { return us(8 * bytes.size()); }

BleController::~BleController()
{
    for (auto timer : timers)
        cancelAndDelete(timer);
}

void BleController::initialize()
{
    radio = check_and_cast<Radio *>(getParentModule()->getSubmodule("radio"));
    for (int i = 0; i < TIMER_COUNT; i++)
        timers[i] = new cMessage("BLE calendar", i);
    // INET finishes its packet first at equal timestamps.
    timers[TX_END]->setSchedulingPriority(1);
    timers[EVENT_END]->setSchedulingPriority(2);
    timers[WINDOW_END]->setSchedulingPriority(2);
    address = par("address").intValue();
    filter = par("filterAddress").intValue();
    turnaround = par("turnaround");
    retune = par("retuneTime");
    clockRate = 1 + par("clockPpm").doubleValue() * 1e-6;
    if (!address || address >= (1ULL << 48) || filter >= (1ULL << 48) ||
            turnaround < 0 || turnaround > us(150) || retune < 0 || retune > us(500) ||
            std::abs(par("clockPpm").doubleValue()) > 500 || par("queueCapacity").intValue() < 1 ||
            par("packetErrorRate").doubleValue() < 0 || par("packetErrorRate").doubleValue() > 1)
        throw cRuntimeError("Invalid BLE address, radio timing, queue or clock");
}

void BleController::at(Timer timer, simtime_t time)
{
    if (timers[timer]->isScheduled() || time < simTime())
        throw cRuntimeError("Conflicting BLE reservation %d", timer);
    scheduleAt(time, timers[timer]);
}

void BleController::handleMessage(cMessage *message)
{
    if (!message->isSelfMessage()) {
        std::unique_ptr<cMessage> owner(message);
        if (message->arrivedOn("hostIn"))
            command(*check_and_cast<M *>(message));
        else
            receivePacket(check_and_cast<Packet *>(message));
        return;
    }
    switch (message->getKind()) {
        case ADVANCE: advance(); break;
        case WINDOW_END: radio->setRadioMode(Radio::RADIO_MODE_OFF); break;
        case TRANSMIT: {
            radio->setRadioMode(Radio::RADIO_MODE_TRANSMITTER);
            auto packet = new Packet("LE 1M", makeShared<BytesChunk>(scheduledPacket));
            packet->addTag<PacketProtocolTag>()->setProtocol(&bleProtocol);
            send(packet, "radioOut");
            if (connected() && pending && pending->transmissionId) {
                auto notification = new M(M::TRANSMITTED, handle);
                notification->transmissionId = pending->transmissionId;
                pending->transmissionId = 0; // Report the first send, even if the Link Layer retries.
                send(notification, "hostOut");
            }
            at(TX_END, simTime() + airtime(scheduledPacket));
            break;
        }
        case TX_END: txEnd(); break;
        case LISTEN: radio->setRadioMode(Radio::RADIO_MODE_RECEIVER); break;
        case RESPONSE_END: scanResult(false); break;
        case PREPARE: prepare(); break;
        case ANCHOR: dataTx(simTime()); break;
        case EVENT_END: eventEnd(); break;
        case TERMINATE: close("termination-timeout"); break;
        case SUPERVISION:
            if (!inEvent)
                close("supervision");
            break;
    }
}

void BleController::command(const M& cmd)
{
    bool ok = true;
    if (state == IDLE && cmd.type <= M::INITIATE) {
        if (!cmd.bytes.empty() && (cmd.type != M::INITIATE || cmd.bytes.size() > 27))
            ok = false;
        else {
            if (!cmd.bytes.empty())
                queue.push_back({2, cmd.bytes});
            startGap(cmd);
        }
    }
    else if (!connected() || cmd.handle != handle || queue.size() >= size_t(par("queueCapacity").intValue()))
        ok = false;
    else if (cmd.type == M::SEND && (cmd.llid == 1 || cmd.llid == 2) && !cmd.bytes.empty() && cmd.bytes.size() <= 27)
        queue.push_back({cmd.llid, cmd.bytes, cmd.transmissionId});
    else if (cmd.type == M::DISCONNECT && !timers[TERMINATE]->isScheduled()) {
        queue.push_front({3, {2, 0x13}});
        at(TERMINATE, simTime() + us(link.timeout * 10000) / clockRate);
    }
    else if (cmd.type == M::UPDATE && state == CENTRAL && control(cmd.bytes))
        queue.push_front({3, cmd.bytes});
    else
        ok = false;
    auto complete = new M(M::COMPLETE, cmd.handle, {uint8_t(cmd.type)});
    complete->success = ok;
    send(complete, "hostOut");
}

void BleController::startGap(const M& cmd)
{
    link = Connection();
    link.algorithm2 = par("chSel");
    link.map = par("channelMap").intValue();
    link.interval = par("intervalUnits");
    link.timeout = par("timeoutUnits");
    link.latency = par("latency");
    if (!link.valid())
        throw cRuntimeError("Invalid LE connection parameters");
    reported.clear();
    backoff = upper = 1;
    streak = 0;
    reservedUntil = simTime();
    if (cmd.type == M::ADVERTISE) {
        state = ADVERTISING;
        simtime_t first = par("firstAdvertisement"), interval = par("advertisingInterval");
        if (interval < us(20000) || interval > SimTime(10.24) || par("fixedDelay").doubleValue() > 0.01 ||
                par("localName").stdstringValue().size() > 29)
            throw cRuntimeError("Invalid legacy advertising parameters");
        channel = 37;
        eventStart = simTime() + (first < 0 ? SimTime(uniform(0, interval.dbl(), 0)) : first);
        at(ADVANCE, eventStart);
    }
    else {
        state = cmd.type == M::INITIATE ? INITIATING : SCANNING;
        active = cmd.type == M::ACTIVE;
        channel = par("scanChannel");
        simtime_t window = par("scanWindow"), interval = par("scanInterval");
        if (channel < 37 || channel > 39 || window <= 0 || window + retune > interval)
            throw cRuntimeError("Invalid BLE scan schedule");
        at(ADVANCE, simTime() + par("scanStart").doubleValue());
    }
    EV_INFO << "BLE gap state=" << state << endl;
}

void BleController::advance()
{
    if (simTime() < reservedUntil || (state == ADVERTISING && timers[WINDOW_END]->isScheduled()))
        throw cRuntimeError("Overlapping BLE radio opportunities");
    radio->tune(channel);
    if (state == ADVERTISING) {
        Bytes payload;
        append(payload, address, 6);
        payload.insert(payload.end(), {2, 1, 6});
        auto raw = par("rawAdvertisement").stdstringValue();
        transmit(raw.empty() ? encode(link.algorithm2 ? 32 : 0, payload) : parseHex(raw), simTime());
        advertisements++;
        // The idle gap before each subsequent slot must cover the retune.
        // Tuning completes at ADVANCE, after the previous reservation.
        if (par("threeChannels").boolValue() && channel < 39) {
            channel++;
            at(ADVANCE, simTime() + us(2000));
        }
        else {
            channel = 37;
            simtime_t delay = par("fixedDelay");
            if (delay < 0)
                delay = uniform(0, 0.01, 0);
            eventStart += simtime_t(par("advertisingInterval")) + delay;
            at(ADVANCE, eventStart);
        }
    }
    else {
        radio->setRadioMode(Radio::RADIO_MODE_RECEIVER);
        windowEnd = simTime() + par("scanWindow").doubleValue();
        at(WINDOW_END, windowEnd);
        at(ADVANCE, simTime() + par("scanInterval").doubleValue());
        channel = 37 + (channel - 36) % 3;
    }
}

void BleController::transmit(Bytes bytes, simtime_t start)
{
    if (simTime() < reservedUntil || timers[TRANSMIT]->isScheduled())
        throw cRuntimeError("Overlapping BLE transmission");
    radio->setRadioMode(Radio::RADIO_MODE_OFF);
    scheduledPacket = std::move(bytes);
    reservedUntil = start + airtime(scheduledPacket) + turnaround;
    at(TRANSMIT, start);
}

void BleController::txEnd()
{
    radio->setRadioMode(Radio::RADIO_MODE_OFF);
    replyAt = simTime() + us(150);
    if (state == INITIATING) {
        create(true);
        return;
    }
    if (state == ADVERTISING) {
        reservedUntil = simTime() + retune;
        if (scheduledPacket.size() >= 6 && (scheduledPacket[5] & 15) == ADV_IND) {
            reservedUntil = simTime() + turnaround;
            at(LISTEN, simTime() + turnaround);
            at(WINDOW_END, replyAt + us(352));
        }
        return;
    }
    if (state == SCANNING)
        at(RESPONSE_END, replyAt + us(377));
    if (connected() && terminating) {
        close("terminated");
        return;
    }
    at(LISTEN, simTime() + turnaround);
}

void BleController::scanResult(bool success)
{
    cancelEvent(timers[RESPONSE_END]);
    if (!success)
        failures++;
    streak = success ? std::max(streak, 0) + 1 : std::min(streak, 0) - 1;
    if (std::abs(streak) == 2) {
        upper = streak > 0 ? std::max(1, upper / 2) : std::min(256, upper * 2);
        streak = 0;
    }
    backoff = intuniform(1, upper, 1);
    EV_INFO << "BLE scan success=" << success << " upper=" << upper << " count=" << backoff << endl;
}

void BleController::receivePacket(const Packet *packet)
{
    auto chunk = packet->peekDataAsBytes();
    const auto& bytes = chunk->getBytes();
    simtime_t start = simTime() - airtime(bytes);
    if (connected()) {
        int blackout = par("blackoutFrom");
        if (!inEvent || event == par("dropEvent").intValue() ||
                (blackout >= 0 && event >= blackout && event != par("restoreEvent").intValue())) {
            EV_INFO << "BLE drop event=" << event << endl;
            return;
        }
    }
    bool error = packet->hasBitError() || (connected() && event == par("crcEvent").intValue()) ||
            (par("packetErrorRate").doubleValue() > 0 && uniform(0, 1, 2) < par("packetErrorRate").doubleValue());
    auto reason = validate(bytes, connected() ? link.access : ADV_ACCESS, connected() ? link.init : ADV_INIT, error);
    EV_INFO << "BLE rx event=" << event << " result=" << (reason ? reason : "valid") << " bytes=" << hex(bytes) << endl;
    if (reason && !(connected() && !strcmp(reason, "crc")))
        return;
    Bytes payload(bytes.begin() + 7, bytes.end() - 3);
    if (connected())
        dataRx(bytes[5], payload, start, reason != nullptr);
    else
        advertisingPdu(bytes[5], payload, start);
}

void BleController::advertisingPdu(int header, const Bytes& payload, simtime_t start)
{
    int type = header & 15;
    if ((header & 0x40) || payload.size() < 6)
        return; // public addresses only
    uint64_t peer = read(payload, 0, 6);
    if (filter && filter != peer)
        return;
    if (state == ADVERTISING && (type == SCAN_REQ || type == CONNECT_IND) && start == replyAt) {
        if ((header & 128) || read(payload, 6, 6) != address) {
            EV_INFO << "BLE address-mismatch" << endl;
            return;
        }
        if (type == CONNECT_IND) {
            if (!par("dropConnect").boolValue() && link.accept(payload)) {
                link.algorithm2 &= (header & 32) != 0;
                create(false);
            }
            return;
        }
        cancelEvent(timers[WINDOW_END]);
        Bytes response;
        append(response, address, 6);
        auto name = par("localName").stdstringValue();
        response.push_back(name.size() + 1);
        response.push_back(9);
        response.insert(response.end(), name.begin(), name.end());
        transmit(encode(SCAN_RSP, response), simTime() + us(150));
        return;
    }
    if (state == INITIATING && type == ADV_IND && simTime() + us(502) <= windowEnd) {
        cancelEvent(timers[WINDOW_END]);
        cancelEvent(timers[ADVANCE]);
        link.algorithm2 &= (header & 32) != 0;
        transmit(encode(CONNECT_IND | (link.algorithm2 ? 32 : 0), link.request(address, peer)), simTime() + us(150));
    }
    if (state != SCANNING || (type != ADV_IND && type != SCAN_RSP))
        return;
    if (type == SCAN_RSP) {
        if (!timers[RESPONSE_END]->isScheduled() || target != peer || start != replyAt)
            return;
        scanResult(true);
    }
    if (!par("filterDuplicates").boolValue() || reported.emplace(type, peer).second)
        send(new M(M::REPORT, 0, payload), "hostOut");
    if (type == ADV_IND && active && !reported.count({SCAN_RSP, peer}) &&
            !timers[RESPONSE_END]->isScheduled() && simTime() + us(853) <= windowEnd && --backoff == 0) {
        target = peer;
        Bytes request;
        append(request, address, 6);
        uint64_t overrideAddress = par("requestAddress").intValue();
        append(request, overrideAddress ? overrideAddress : target, 6);
        transmit(encode(SCAN_REQ, request), simTime() + us(150));
    }
}

void BleController::finish()
{
    recordScalar("advertisements", advertisements);
    recordScalar("scanFailures", failures);
    recordScalar("acceptedFragments", accepted);
    recordScalar("duplicatePDUs", repeats);
}

} // namespace inet::ble
