// SPDX-License-Identifier: LGPL-3.0-or-later
#include "Backhaul.h"
#include <deque>
#include <set>
#include <tuple>

namespace inet::lorawan {

class LoRaJoinService : public cSimpleModule {
    int lastDevNonce = -1, nextJoinNonce = 0, ignored = 0;
    JoinAccept config;

    void initialize() override
    {
        lastDevNonce = par("lastDevNonce");
        nextJoinNonce = par("nextJoinNonce");
        if (nextJoinNonce < 0 || nextJoinNonce > (1 << 24) || lastDevNonce < -1 || lastDevNonce > 65535)
            throw cRuntimeError("Invalid join service nonce state");
        config.offset = par("offset");
        config.rx2Rate = par("rx2Rate");
        config.delay = par("delay");
        config.channels = fromHex(par("channelList").stdstringValue());
        config.encode(0);
    }

    void finish() override
    {
        recordScalar("lastDevNonce", lastDevNonce);
        recordScalar("nextJoinNonce", nextJoinNonce);
        recordScalar("ignored", ignored);
    }

  public:
    std::optional<JoinAccept> authorize(const JoinRequest &j, uint32_t address)
    {
        Enter_Method("authorize");
        if (j.deviceEui != uint64_t(par("deviceEui").intValue()) || j.joinEui != uint64_t(par("joinEui").intValue()) ||
            j.nonce <= lastDevNonce || nextJoinNonce >= 1 << 24) {
            ++ignored;
            return {};
        }
        lastDevNonce = j.nonce;
        JoinAccept a = config;
        a.nonce = nextJoinNonce++;
        a.address = address;
        return a;
    }
};

Define_Module(LoRaJoinService);

struct Session {
    Keys keys;
    Settings settings;
    uint64_t nextUp = 0, nextDown = 0;
    Bytes last, requested;
    int attempts = 0, replies = 0;
    bool awaitingAck = false, commandsSent = false;
    uint64_t generation = 0;
    uint64_t deviceEui = 0;
    uint32_t joinNonce = 0;
};

struct Collection {
    simtime_t end, cutoff;
    std::vector<Report> copies;
    cMessage *timer = nullptr;
    uint64_t id = 0;
};

class LoRaNetworkServer : public Backhaul {
    // One provisioned OTAA identity and a configured range of ABP addresses.
    std::map<uint32_t, Session> sessions;
    std::optional<Session> pending;
    using GroupKey = std::tuple<int, int, Bytes>;
    static GroupKey groupKey(const Report &report) { return {report.dr, report.hz, report.wire}; }
    // IDs preserve insertion order when several groups match within the skew.
    std::map<uint64_t, Collection> groups;
    std::map<GroupKey, std::set<uint64_t>> groupIndex;
    std::multimap<simtime_t, uint64_t> completedGroups;
    uint64_t groupSequence = 0;
    struct Queued {
        int port;
        Bytes bytes;
        bool confirmed;
        simtime_t expires;
    };
    struct Opportunity { Collection collection; uint64_t generation; uint32_t counter; bool used = false; };
    std::map<uint32_t, std::deque<Queued>> applicationQueues;
    std::map<uint32_t, Opportunity> opportunities;
    uint64_t generation = 0;
    cMessage *expiryTimer = nullptr;
    int applicationExpired = 0, applicationDropped = 0, applicationScheduled = 0;

    struct Gateway {
        simtime_t offset, returnDelay, busyStart, busyEnd, free;
        double duty = 1;
    };

    std::array<Gateway, 2> gateways;
    uint32_t base = 0, root = 0;
    Bytes reply, commands;
    int reports = 0, lateCopies = 0, decisions = 0, missed = 0, rejected = 0, excess = 0, downAcks = 0, confirmedSessions = 0;
    int scheduled = 0, readings = 0, overflow = 0;

    void initialize(int stage) override
    {
        Backhaul::initialize(stage);
        if (stage != INITSTAGE_LOCAL)
            return;
        base = par("address").intValue();
        root = par("rootKey").intValue();
        reply = fromHex(par("reply").stdstringValue());
        commands = fromHex(par("commands").stdstringValue());
        if (par("devices").intValue() < 0 || par("replyCount").intValue() < 0 || commands.size() > 15 ||
            par("nextUp").intValue() < 0 || uint64_t(par("nextUp").intValue()) > counterLimit || par("nextDown").intValue() < 0 ||
            uint64_t(par("nextDown").intValue()) > counterLimit || par("collection").doubleValue() < 0 ||
            par("decision").doubleValue() < 0 || par("preparation").doubleValue() < 0 || par("linkRate").doubleValue() <= 0 ||
            par("skew").doubleValue() < 0 || par("skew").doubleValue() >= 1 ||
            par("collection").doubleValue() + par("decision").doubleValue() >= par("retention").doubleValue() ||
            par("groupLimit").intValue() < 1 || par("nbTrans").intValue() < 1 || par("nbTrans").intValue() > 15)
            throw cRuntimeError("Invalid collection or repetition parameters");
        for (int i = 0; i < 2; ++i) {
            auto &g = gateways[i];
            g.offset = par(i ? "offsetB" : "offsetA");
            g.returnDelay = par(i ? "returnB" : "returnA");
            g.busyStart = par(i ? "busyStartB" : "busyStartA");
            g.busyEnd = par(i ? "busyEndB" : "busyEndA");
            g.duty = par(i ? "dutyB" : "dutyA");
            if (g.duty < 0 || g.duty > 1 || g.returnDelay < 0 || g.busyEnd < g.busyStart)
                throw cRuntimeError("Invalid gateway budget or timing");
        }
        if (par("applicationDownlink").boolValue()) {
            if (par("applicationQueueLifetime").doubleValue() <= 0 || par("applicationQueueLimit").intValue() < 1)
                throw cRuntimeError("Invalid application queue configuration");
            expiryTimer = new cMessage("application queue expiry");
        }
        for (int i = 0; i < par("devices").intValue(); ++i) {
            Session &s = sessions[base + i];
            s.generation = ++generation;
            s.keys = {uint32_t(par("networkKey").intValue()), uint32_t(par("applicationKey").intValue())};
            s.nextUp = par("nextUp").intValue();
            s.nextDown = par("nextDown").intValue();
            s.settings.nbTrans = par("nbTrans");
            s.replies = par("replyCount");
        }
    }

    void collect(Report r)
    {
        ++reports;
        if (r.gateway >= int(gateways.size()))
            return;
        auto end = r.timestamp - gateways[r.gateway].offset;
        EV_INFO << "Report id=" << r.gateway << " end=" << end << " arrival=" << simTime() << " wire=" << hex(r.wire) << endl;
        auto age = simtime_t(par("retention"));
        if (end > simTime() || simTime() - end >= age) {
            ++lateCopies;
            return;
        }
        // Expire only completed groups, at the same point as the original scan.
        while (!completedGroups.empty() && simTime() - completedGroups.begin()->first >= age) {
            auto completed = completedGroups.begin();
            auto group = groups.find(completed->second);
            auto key = groupIndex.find(groupKey(group->second.copies.front()));
            key->second.erase(group->first);
            if (key->second.empty())
                groupIndex.erase(key);
            groups.erase(group);
            completedGroups.erase(completed);
        }
        auto key = groupKey(r);
        auto matching = groupIndex.find(key);
        if (matching != groupIndex.end()) {
            auto skew = simtime_t(par("skew"));
            for (auto id : matching->second) {
                auto &c = groups.at(id);
                if (fabs(c.end - end) > skew)
                    continue;
                if (!c.timer || simTime() >= c.cutoff)
                    ++lateCopies;
                else if (std::none_of(c.copies.begin(), c.copies.end(), [&](auto &copy) { return copy.gateway == r.gateway; }))
                    c.copies.push_back(r);
                return;
            }
        }
        if (groups.size() >= size_t(par("groupLimit").intValue())) {
            ++overflow;
            return;
        }
        auto timer = new cMessage("select gateway");
        auto id = ++groupSequence;
        auto &group = groups.emplace(id, Collection{end, simTime() + simtime_t(par("collection")), {r}, timer, id}).first->second;
        groupIndex[std::move(key)].insert(id);
        timer->setContextPointer(&group);
        scheduleAt(group.cutoff + simtime_t(par("decision")), timer);
    }

    bool reserve(Collection &c, const Settings &settings, const Bytes &wire, bool join)
    {
        std::sort(c.copies.begin(), c.copies.end(),
                  [](auto &a, auto &b) { return a.snr != b.snr ? a.snr > b.snr : a.gateway < b.gateway; });
        for (int window = 1; window <= 2; ++window) {
            for (auto &copy : c.copies) {
                auto &g = gateways[copy.gateway];
                int dr = window == 1 ? Settings::rx1Rate(copy.dr, settings.offset) : settings.rx2Rate;
                if (wire.size() > size_t(Settings::macLimit(dr) + 5))
                    continue;
                auto duration = LoRaMode::at(dr).airtime(wire.size(), true);
                auto at = copy.timestamp - g.offset + (join ? 5 : settings.delay) + window - 1;
                // Configured total delay is for a 14-byte PHYPayload. Charge
                // the difference at the configured PPP serialization rate.
                auto delay = g.returnDelay + SimTime(8.0 * (int(wire.size()) - 14) / par("linkRate").doubleValue());
                auto deadline = at - simtime_t(par("preparation")) - delay;
                EV_INFO << "RX" << window << " gateway=" << copy.gateway << " deadline=" << deadline << " decision=" << simTime()
                        << " target=" << at << endl;
                if (simTime() > deadline || !g.duty || at < g.free || (at < g.busyEnd && at + duration > g.busyStart))
                    continue;
                g.free = at + duration / g.duty;
                Report command = copy;
                command.timestamp = at + g.offset;
                command.hz = window == 1 ? copy.hz : settings.rx2Hz;
                command.dr = dr;
                command.wire = wire;
                EV_INFO << "Reserved RX" << window << " id=" << copy.gateway << " localStart=" << command.timestamp
                        << " free=" << g.free << endl;
                socket.sendTo(command.packet(true), copy.source, port);
                ++scheduled;
                return true;
            }
        }
        ++missed;
        return false;
    }

    void join(Collection &c, const JoinRequest &j)
    {
        auto service = check_and_cast<LoRaJoinService *>(getParentModule()->getSubmodule("joinService"));
        auto accept = service->authorize(j, base);
        if (!accept)
            return;
        auto bytes = accept->encode(root);
        if (reserve(c, Settings{}, bytes, true)) {
            pending.emplace();
            pending->keys = accept->session(root, j.nonce);
            pending->settings = accept->settings(c.copies.front().dr);
            pending->replies = par("replyCount");
            pending->deviceEui = j.deviceEui;
            pending->joinNonce = accept->nonce;
        }
    }

    void decide(Collection &c)
    {
        ++decisions;
        auto &copy = c.copies.front();
        auto &wire = copy.wire;
        if (auto request = JoinRequest::decode(wire, root)) {
            join(c, *request);
            return;
        }
        if (wire.size() < 12) {
            ++rejected;
            return;
        }
        uint32_t address = readLe(wire, 1, 4);
        std::optional<Frame> f;
        if (address == base && pending) {
            f = Frame::decode(wire, pending->keys, copy.dr, false, 0);
            if (f) {
                auto &installed = sessions[base];
                installed = *pending;
                installed.generation = ++generation;
                if (par("applicationDownlink").boolValue()) {
                    opportunities.erase(base);
                    EV_INFO << "Session replacement address=" << base << " generation=" << installed.generation
                            << " discarded=" << applicationQueues[base].size() << endl;
                    applicationDropped += applicationQueues[base].size();
                    applicationQueues.erase(base);
                }
                pending.reset();
                ++confirmedSessions;
                if (par("sessionNotifications").boolValue())
                    send(new PortSessionEstablished(base, installed.deviceEui, installed.joinNonce, installed.generation),
                         "applicationOut");
            }
        }
        auto it = sessions.find(address);
        if (it == sessions.end()) {
            ++rejected;
            return;
        }
        Session &s = it->second;
        if (!f)
            f = Frame::decode(wire, s.keys, copy.dr, false, s.nextUp, true);
        if (!f) {
            ++rejected;
            return;
        }
        if (f->counter < s.nextUp) {
            if (s.last != wire || (f->adr && s.attempts >= s.settings.nbTrans)) {
                ++excess;
                return;
            }
        } else {
            s.last = wire;
            s.attempts = 0;
            s.nextUp = uint64_t(f->counter) + 1;
            if (s.awaitingAck && f->ack)
                ++downAcks;
            s.awaitingAck = false;
            if (f->port > 0) {
                ++readings;
                auto data = new PortData(f->port, f->payload, f->confirmed, f->counter);
                data->deviceAddress = address;
                data->sessionGeneration = s.generation;
                send(data, "applicationOut");
            }
            if (!s.requested.empty()) {
                // Commit only settings for which the expected answers arrived.
                auto candidate = s.settings;
                Bytes sticky;
                auto expected = candidate.commands(s.requested, f->adr, sticky);
                sticky.insert(sticky.end(), expected.begin(), expected.end());
                if (sticky == (f->port == 0 ? f->payload : f->options)) {
                    s.settings = candidate;
                    s.requested.clear();
                }
            }
        }
        ++s.attempts;
        EV_INFO << "Validated up=" << f->counter << " attempt=" << s.attempts << " copies=" << c.copies.size()
                << " options=" << hex(f->options) << " ack=" << f->ack << endl;
        if (par("applicationDownlink").boolValue()) {
            Collection snapshot = c;
            snapshot.timer = nullptr;
            opportunities.insert_or_assign(address, Opportunity{snapshot, s.generation, f->counter, false});
        }
        bool respond = s.replies > 0;
        bool ack = f->confirmed && par("acknowledge").boolValue();
        if ((!respond && !ack && !f->adrAckReq) || s.nextDown >= counterLimit) {
            tryApplication(address);
            return;
        }
        Frame down;
        down.down = true;
        down.address = address;
        down.ack = ack;
        down.adr = par("adaptive");
        down.counter = s.nextDown;
        if (respond) {
            down.confirmed = par("confirmed");
            if (!s.commandsSent)
                down.options = commands;
            if (down.adr && f->adr) {
                auto best = std::max_element(c.copies.begin(), c.copies.end(), [](auto &a, auto &b) { return a.snr < b.snr; });
                int dr = best->snr >= 0 ? 5 : std::max(0, copy.dr - 1);
                down.options.insert(down.options.end(), {3, uint8_t((dr << 4) | 15), 7, 0, uint8_t(s.settings.nbTrans)});
            }
            if (par("portZero").boolValue() && !down.options.empty()) {
                down.port = 0;
                down.payload.swap(down.options);
            } else if (!reply.empty()) {
                down.port = par("replyPort");
                down.payload = reply;
            }
        }
        // Build once at the largest profile limit. Each candidate slot is
        // checked again at its own rate before a counter is consumed.
        if (reserve(c, s.settings, down.encode(s.keys, 5), false)) {
            if (par("applicationDownlink").boolValue()) opportunities.at(address).used = true;
            ++s.nextDown;
            s.awaitingAck = down.confirmed;
            if (respond) {
                --s.replies;
                s.commandsSent = true;
                const auto &sent = down.port == 0 ? down.payload : down.options;
                if (!sent.empty())
                    s.requested = sent;
            }
        }
        tryApplication(address);
    }

    void expireApplications()
    {
        simtime_t earliest = SIMTIME_MAX;
        for (auto &entry : applicationQueues) {
            auto &q = entry.second;
            while (!q.empty() && q.front().expires <= simTime()) {
                EV_INFO << "Application expired address=" << entry.first << " at=" << simTime() << endl;
                q.pop_front(); ++applicationExpired;
            }
            if (!q.empty()) earliest = std::min(earliest, q.front().expires);
        }
        if (expiryTimer->isScheduled()) cancelEvent(expiryTimer);
        if (earliest != SIMTIME_MAX) scheduleAt(earliest, expiryTimer);
    }

    void tryApplication(uint32_t address)
    {
        if (!par("applicationDownlink").boolValue()) return;
        expireApplications();
        auto o = opportunities.find(address);
        auto s = sessions.find(address);
        auto &q = applicationQueues[address];
        if (o == opportunities.end() || s == sessions.end() || q.empty() || o->second.used ||
            o->second.generation != s->second.generation || s->second.nextDown >= counterLimit) return;
        const auto &data = q.front();
        Frame down;
        down.down = true; down.address = address; down.counter = s->second.nextDown;
        down.port = data.port; down.payload = data.bytes; down.confirmed = data.confirmed;
        if (reserve(o->second.collection, s->second.settings, down.encode(s->second.keys, 5), false)) {
            EV_INFO << "Application downlink address=" << address << " session=" << s->second.generation
                    << " uplink=" << o->second.counter << " downlink=" << down.counter << endl;
            o->second.used = true;
            ++s->second.nextDown;
            s->second.awaitingAck = down.confirmed;
            q.pop_front(); ++applicationScheduled;
            expireApplications();
        }
    }

    void handleMessage(cMessage *msg) override
    {
        if (msg == expiryTimer) { expireApplications(); }
        else if (msg->arrivedOn("applicationIn")) {
            auto data = check_and_cast<PortData *>(msg);
            // Expiry at this instant frees capacity even if the arrival
            // precedes the queue timer in the event queue.
            if (expiryTimer)
                expireApplications();
            auto s = sessions.find(data->deviceAddress);
            if (!par("applicationDownlink").boolValue() || s == sessions.end() ||
                s->second.generation != data->sessionGeneration || data->port <= 0 || data->port > 223 || data->bytes.empty() ||
                8 + data->bytes.size() > size_t(Settings::macLimit(5)))
                ++applicationDropped;
            else if (applicationQueues[data->deviceAddress].size() >= size_t(par("applicationQueueLimit").intValue()))
                ++applicationDropped;
            else {
                auto &q = applicationQueues[data->deviceAddress];
                q.push_back({data->port, std::move(data->bytes), data->confirmed,
                             simTime() + simtime_t(par("applicationQueueLifetime"))});
                tryApplication(data->deviceAddress);
            }
            delete data;
        }
        else if (msg->isSelfMessage()) {
            auto &c = *static_cast<Collection *>(msg->getContextPointer());
            c.timer = nullptr;
            completedGroups.emplace(c.end, c.id);
            delete msg;
            decide(c);
        } else
            collect(Report::parse(check_and_cast<Packet *>(msg), false));
    }

    void finish() override
    {
        if (par("applicationDownlink").boolValue()) {
            recordScalar("applicationScheduled", applicationScheduled);
            recordScalar("applicationExpired", applicationExpired);
            recordScalar("applicationDropped", applicationDropped);
        }
        recordScalar("reports", reports);
        recordScalar("decisions", decisions);
        recordScalar("lateCopies", lateCopies);
        recordScalar("overflow", overflow);
        recordScalar("scheduled", scheduled);
        recordScalar("missed", missed);
        recordScalar("uniqueReadings", readings);
        recordScalar("rejected", rejected);
        recordScalar("excess", excess);
        recordScalar("downlinkAcks", downAcks);
        recordScalar("pendingSession", pending.has_value());
        recordScalar("confirmedSessions", confirmedSessions);
        if (sessions.count(base)) {
            auto &s = sessions.at(base);
            recordScalar("nextDown", s.nextDown);
            recordScalar("nextUp", s.nextUp);
            recordScalar("queued", s.replies);
        }
    }

  public:
    ~LoRaNetworkServer() override
    {
        cancelAndDelete(expiryTimer);
        for (auto &entry : groups)
            cancelAndDelete(entry.second.timer);
    }
};

Define_Module(LoRaNetworkServer);
} // namespace inet::lorawan
