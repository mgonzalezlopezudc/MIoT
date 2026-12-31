// SPDX-License-Identifier: LGPL-3.0-or-later
#include "PortData.h"
#include <deque>
#include <array>
#include "inet/common/Simsignals.h"
#include "miot/physicallayer/wireless/lora/LoRaRadio.h"

namespace inet::lorawan {
using physicallayer::IRadio;

class ClassAMac : public cSimpleModule, public cListener {
    LoRaRadio *radio = nullptr;
    cMessage *sendTimer = nullptr, *wake = nullptr, *close = nullptr, *restart = nullptr, *rejoin = nullptr;

    struct Request {
        int port;
        Bytes bytes;
        bool confirmed;
        bool requestStatus;
        bool requestStart;
        uint64_t requestId;
    };

    std::deque<Request> queue;
    Settings settings;
    Keys keys;
    uint32_t address = 0;
    uint64_t nextUp = 0, nextDown = 0, unanswered = 0;
    int devNonce = 0, lastJoin = -1;
    bool joined = false, rejoining = false, ackPending = false, adr = false;
    Bytes persistent, answers, wire;
    Frame current;
    int attempt = 0, limit = 1, channel = -1, window = 0, txRate = 0, rxDelay = 0, currentBudget = 0;
    simtime_t txEnd, rxStart, onTime, aggregateFree, retryFree, backoffFree;
    std::array<simtime_t, 3> bandFree{};
    int attempts = 0, joins = 0, accepted = 0, rejected = 0, acks = 0, rx1 = 0, rx2 = 0, empty = 0, oversized = 0, exhausted = 0,
        restarts = 0;

    static int band(int hz) { return hz < 868000000 ? 0 : hz < 869400000 ? 1 : 2; }

    void initialize() override
    {
        radio = check_and_cast<LoRaRadio *>(getParentModule()->getSubmodule("radio"));
        radio->subscribe(transmissionEndedSignal, this);
        joined = !par("otaa").boolValue();
        // Initial OTAA queues the triggering payload before JoinAccept. A
        // session-aware compressor would have encoded it for the old IID.
        if (!joined && par("sessionNotifications").boolValue())
            throw cRuntimeError("Session notifications require a preconfigured initial session");
        // The installation event also releases applications waiting for
        // status on requests discarded while activation is in progress.
        if (par("rejoinAt").doubleValue() >= 0 && !par("sessionNotifications").boolValue())
            throw cRuntimeError("Scheduled rejoin requires sessionNotifications");
        settings.rate = par("dataRate");
        LoRaMode::at(settings.rate);
        settings.nbTrans = par("nbTrans");
        adr = par("adr");
        address = par("address").intValue();
        keys = {uint32_t(par("networkKey").intValue()), uint32_t(par("applicationKey").intValue())};
        devNonce = par("nextDevNonce");
        nextUp = par("nextUp").intValue();
        nextDown = par("nextDown").intValue();
        unanswered = par("unanswered").intValue();
        if (settings.nbTrans < 1 || settings.nbTrans > 15 || nextUp > counterLimit || nextDown > counterLimit || devNonce < 0 ||
            devNonce > 65536 || par("firstChannel").intValue() < -1 || par("firstChannel").intValue() > 2 ||
            par("detectionSymbols").intValue() < 1 || par("detectionSymbols").intValue() > 8 ||
            par("searchSymbols").intValue() < par("detectionSymbols").intValue() || par("queueCapacity").intValue() < 1 ||
            par("unanswered").intValue() < 0 || par("uncertainty").doubleValue() < 0 || par("bandDuty").doubleValue() <= 0 ||
            par("bandDuty").doubleValue() > 1)
            throw cRuntimeError("Invalid Class A configuration");
        sendTimer = new cMessage("uplink");
        wake = new cMessage("wake receiver");
        close = new cMessage("search deadline");
        close->setSchedulingPriority(1);
        restart = new cMessage("restart");
        if (par("restartAt").doubleValue() >= 0)
            scheduleAt(par("restartAt"), restart);
        if (par("rejoinAt").doubleValue() >= 0) {
            rejoin = new cMessage("rejoin");
            scheduleAt(par("rejoinAt"), rejoin);
        }
    }

    void requestSend()
    {
        if (!queue.empty() && !sendTimer->isScheduled() && !window)
            scheduleAt(std::max(simTime(), retryFree), sendTimer);
    }

    void transmit()
    {
        auto &request = queue.front();
        // Preview ADR changes while access is deferred. Apply them only
        // once, when a new frame actually leaves the queue.
        auto proposed = settings;
        if (!attempt && joined && adr)
            proposed.backoff(unanswered);
        std::vector<int> available;
        auto earliest = SimTime::getMaxTime();
        for (size_t i = 0; i < settings.channels.size(); ++i) {
            if (!proposed.enabled[i] || (!joined && i >= 3))
                continue;
            auto at = std::max({simTime(), bandFree[band(settings.channels[i])], aggregateFree, retryFree});
            if (!joined || request.confirmed)
                at = std::max(at, backoffFree);
            if (at < earliest) {
                earliest = at;
                available.clear();
            }
            if (at == earliest)
                available.push_back(i);
        }
        if (earliest > simTime()) {
            scheduleAt(earliest, sendTimer);
            return;
        }
        if (available.size() > 1)
            available.erase(std::remove(available.begin(), available.end(), channel), available.end());
        int first = par("firstChannel");
        channel = channel < 0 && first >= 0 ? first : available[intuniform(0, available.size() - 1)];
        int hz = settings.channels[channel];
        if (!joined) {
            if (devNonce >= 65536) {
                ++exhausted;
                return;
            }
            JoinRequest join{uint64_t(par("joinEui").intValue()), uint64_t(par("deviceEui").intValue()), uint16_t(devNonce++)};
            wire = join.encode(par("rootKey").intValue());
            txRate = settings.rate;
            ++joins;
            EV_INFO << "Join request devNonce=" << join.nonce << endl;
        } else if (!attempt) {
            if (nextUp >= counterLimit) {
                ++exhausted;
                return;
            }
            current = Frame{};
            current.options = persistent;
            current.options.insert(current.options.end(), answers.begin(), answers.end());
            // ADR and pending MAC answers may change while this request waits.
            // Compute the budget for this transmission, not at enqueue time.
            int budget = current.options.size() <= 15 ? Settings::applicationLimit(proposed.rate, current.options.size()) : -1;
            EV_INFO << "Uplink application budget=" << budget << " rate=" << proposed.rate
                    << " optionBytes=" << current.options.size() << " requested=" << request.bytes.size() << endl;
            if (budget < 0 || request.bytes.size() > size_t(budget)) {
                EV_WARN << "Uplink application payload exceeds current MAC budget" << endl;
                ++oversized;
                if (request.requestStatus)
                    send(new PortDataResult(request.requestId, true, budget, 0), "appOut");
                queue.pop_front();
                requestSend();
                return;
            }
            currentBudget = budget;
            settings = proposed;
            current.address = address;
            current.counter = nextUp++;
            current.port = request.port;
            current.payload = request.bytes;
            current.confirmed = request.confirmed;
            current.ack = ackPending;
            current.adr = adr;
            current.adrAckReq = adr && unanswered >= 64;
            txRate = settings.rate;
            limit = settings.nbTrans;
            wire = current.encode(keys, txRate);
            ackPending = false;
            answers.clear();
            ++unanswered;
        }
        if (joined) {
            ++attempt;
            ++attempts;
            if (attempt == 1 && request.requestStart)
                send(new PortDataStarted(request.requestId), "appOut");
            EV_INFO << "Uplink counter=" << current.counter << " attempt=" << attempt << " ack=" << current.ack
                    << " options=" << hex(current.options) << endl;
        }
        window = -1;
        rxDelay = joined ? settings.delay : 5;
        auto duration = LoRaMode::at(txRate).airtime(wire.size(), false);
        auto &free = bandFree[band(hz)];
        free = simTime() + duration / par("bandDuty").doubleValue();
        aggregateFree = simTime() + duration * (1 << settings.dutyExponent);
        if (!joined || (current.confirmed && par("synchronizedRetries").boolValue())) {
            int factor = simTime() < 3600 ? 100 : simTime() < 39600 ? 1000 : 10000;
            backoffFree = simTime() + duration * factor;
        }
        EV_INFO << "Access band=" << band(hz) << " bandFree=" << free << " aggregateFree=" << aggregateFree
                << " backoffFree=" << backoffFree << " wire=" << hex(wire) << endl;
        radio->setRadioMode(IRadio::RADIO_MODE_TRANSMITTER);
        send(new AirPacket(wire, hz, txRate, false, 16 - 2 * settings.power), "radioOut");
    }

    simtime_t nominal(int n) const { return txEnd + rxDelay + n - 1; }

    void receiveSignal(cComponent *, simsignal_t, cObject *, cObject *) override
    {
        Enter_Method_Silent();
        txEnd = simTime();
        radio->setRadioMode(IRadio::RADIO_MODE_SLEEP);
        planWindow(1);
    }

    void planWindow(int n)
    {
        window = n;
        auto at = nominal(n) + simtime_t(par("clockError")) - simtime_t(par("uncertainty")) - radio->wakeTime();
        if (at < simTime()) {
            if (n == 1)
                throw cRuntimeError("Receiver cannot switch in time for RX1");
            complete(false, false);
            return;
        }
        scheduleAt(at, wake);
    }

    void openWindow()
    {
        int rate = window == 1 ? Settings::rx1Rate(txRate, joined ? settings.offset : 0) : joined ? settings.rx2Rate : 0;
        int hz = window == 1 ? settings.channels[channel] : joined ? settings.rx2Hz : 869525000;
        auto symbol = LoRaMode::at(rate).symbol();
        rxStart = simTime() + radio->wakeTime();
        auto deadline =
            nominal(window) + simtime_t(par("clockError")) + simtime_t(par("uncertainty")) + symbol * par("searchSymbols").intValue();
        auto latest = deadline - symbol * par("detectionSymbols").intValue();
        radio->tune(hz, rate, latest);
        radio->setRadioMode(IRadio::RADIO_MODE_RECEIVER);
        scheduleAt(deadline, close);
        (window == 1 ? rx1 : rx2)++;
        EV_INFO << "RX" << window << " ready=" << rxStart << " latest=" << latest << " deadline=" << deadline << " hz=" << hz
                << " dr=" << rate << endl;
    }

    void complete(bool valid, bool ack)
    {
        window = 0;
        if (!joined || (attempt && current.confirmed && !ack)) {
            // Even when duty limits dominate, avoid synchronizing devices
            // on the first permitted instant (TS001 section 7).
            retryFree = nominal(2) + uniform(1, 3);
            auto firstFree = SimTime::getMaxTime();
            for (size_t i = 0; i < settings.channels.size(); ++i)
                if (settings.enabled[i])
                    firstFree = std::min(firstFree, bandFree[band(settings.channels[i])]);
            auto access = std::max({backoffFree, aggregateFree, firstFree});
            if (retryFree <= access)
                retryFree = access + uniform(0, 1);
            EV_INFO << "Retry earliest=" << retryFree << endl;
        }
        if (attempt && (attempt >= limit || (current.confirmed ? ack : valid))) {
            if (queue.front().requestStatus)
                send(new PortDataResult(queue.front().requestId, false, currentBudget, current.counter), "appOut");
            queue.pop_front();
            attempt = 0;
        }
        requestSend();
    }

    void endWindow(bool valid, bool ack)
    {
        cancelEvent(close);
        radio->setRadioMode(IRadio::RADIO_MODE_SLEEP);
        onTime += simTime() - rxStart;
        if (!valid && window == 1)
            planWindow(2);
        else
            complete(valid, ack);
    }

    void processDownlink(AirPacket *packet)
    {
        bool valid = false, ack = false;
        auto bytes = packet->peekDataAsBytes()->getBytes();
        if (!packet->hasBitError() && !joined) {
            auto a = JoinAccept::decode(bytes, par("rootKey").intValue());
            if (a && int(a->nonce) > lastJoin) {
                settings = a->settings(txRate);
                address = a->address;
                keys = a->session(par("rootKey").intValue(), devNonce - 1);
                lastJoin = a->nonce;
                nextUp = nextDown = unanswered = 0;
                persistent.clear();
                answers.clear();
                ackPending = false;
                joined = valid = true;
                rejoining = false;
                if (par("sessionNotifications").boolValue())
                    send(new PortSessionEstablished(address, uint64_t(par("deviceEui").intValue()), a->nonce, 0), "appOut");
                EV_INFO << "Session installed joinNonce=" << lastJoin << " time=" << simTime() << endl;
            }
        } else if (!packet->hasBitError()) {
            auto f = Frame::decode(bytes, keys, packet->dr, true, nextDown);
            if (f && f->address == address) {
                valid = true;
                nextDown = uint64_t(f->counter) + 1;
                ack = current.confirmed && f->ack;
                ackPending = f->confirmed;
                ++accepted;
                acks += ack;
                unanswered = 0;
                answers = settings.commands(f->port == 0 ? f->payload : f->options, adr, persistent);
                EV_INFO << "Downlink counter=" << f->counter << " RX" << window << " ack=" << ack << " end=" << simTime() << endl;
                if (f->port > 0)
                    send(new PortData(f->port, f->payload, f->confirmed, f->counter), "appOut");
            }
        }
        if (!valid)
            ++rejected;
        delete packet;
        endWindow(valid, ack);
    }

    void handleMessage(cMessage *msg) override
    {
        if (msg == sendTimer)
            transmit();
        else if (msg == wake)
            openWindow();
        else if (msg == close) {
            if (radio->getReceptionsInProgress().empty()) {
                ++empty;
                endWindow(false, false);
            }
        } else if (msg == restart) {
            if (window)
                throw cRuntimeError("Warm restart requires an idle device");
            cancelEvent(sendTimer);
            ++restarts;
            attempt = 0;
            wire.clear();
            channel = -1;
            EV_INFO << "Restart nextUp=" << nextUp << " nextDown=" << nextDown << " devNonce=" << devNonce << endl;
            requestSend();
        } else if (msg == rejoin) {
            if (!joined || window || !queue.empty())
                throw cRuntimeError("Rejoin requires an idle device with an active session");
            if (devNonce >= 65536)
                throw cRuntimeError("Rejoin requires an available DevNonce");
            settings = Settings{};
            settings.rate = par("dataRate");
            joined = false;
            rejoining = true;
            // An empty uplink drives activation and confirms the new session at the server.
            queue.push_back({-1, {}, false, false, false, 0});
            requestSend();
        } else if (msg->arrivedOn("appIn")) {
            auto request = check_and_cast<PortData *>(msg);
            if (rejoining) {
                EV_WARN << "Discarded uplink request during rejoin" << endl;
                delete request;
                return;
            }
            bool opportunity = dynamic_cast<OpportunityUplink *>(request) != nullptr;
            if ((opportunity ? request->port != -1 || !request->bytes.empty() || request->confirmed
                             : request->port < 1 || request->port > 223 || request->bytes.empty()) ||
                queue.size() >= size_t(par("queueCapacity").intValue()))
                throw cRuntimeError("Invalid LoRaWAN request or queue full");
            queue.push_back({request->port, request->bytes, request->confirmed, request->requestStatus, request->requestStart, request->requestId});
            delete request;
            requestSend();
        } else
            processDownlink(check_and_cast<AirPacket *>(msg));
    }

    using cListener::finish;

    void finish() override
    {
        recordScalar("attempts", attempts);
        recordScalar("nextUp", nextUp);
        recordScalar("nextDown", nextDown);
        recordScalar("accepted", accepted);
        recordScalar("acknowledged", acks);
        recordScalar("rejected", rejected);
        recordScalar("rx1", rx1);
        recordScalar("rx2", rx2);
        recordScalar("emptyWindows", empty);
        recordScalar("receiverOn",
                     onTime + (window > 0 && !wake->isScheduled() && simTime() > rxStart ? simTime() - rxStart : SIMTIME_ZERO));
        recordScalar("oversized", oversized);
        recordScalar("exhausted", exhausted);
        recordScalar("rate", settings.rate);
        recordScalar("delay", settings.delay);
        recordScalar("offset", settings.offset);
        recordScalar("rx2Rate", settings.rx2Rate);
        recordScalar("channels", settings.channels.size());
        recordScalar("joins", joins);
        recordScalar("nextDevNonce", devNonce);
        recordScalar("joined", joined);
        recordScalar("restarts", restarts);
    }

  public:
    ~ClassAMac() override
    {
        cancelAndDelete(sendTimer);
        cancelAndDelete(wake);
        cancelAndDelete(close);
        cancelAndDelete(restart);
        cancelAndDelete(rejoin);
    }
};

Define_Module(ClassAMac);
} // namespace inet::lorawan
