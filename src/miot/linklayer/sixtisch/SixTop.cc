// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/linklayer/sixtisch/SixTop.h"
#include <sstream>

namespace inet::sixtisch {

namespace {
void append(std::vector<uint8_t>& bytes, int value)
{
    bytes.push_back(value);
    bytes.push_back(value >> 8);
}

int word(const std::vector<uint8_t>& bytes, size_t index)
{
    return bytes.at(index) | bytes.at(index + 1) << 8;
}

// RFC 9033 Appendix A. Hash individual EUI octets in canonical order.
unsigned sax(uint64_t eui, unsigned size)
{
    unsigned h = 0;
    for (int i = 7; i >= 0; --i)
        h = (h ^ (h + (h >> 1) + uint8_t(eui >> (8 * i)))) % size;
    return h;
}
}

SixTop::SixTop(Schedule& schedule, const Address& local, int sampleSize, int maxTx, simtime_t checkInterval,
        int retries, const std::string& commands) :
        schedule(schedule), local(local), sampleSize(sampleSize), maxTx(maxTx), checkInterval(checkInterval)
{
    if (!schedule.getSlotframes().count(0) || schedule.getSlotframes().size() != 1 ||
            schedule.getLinks().size() != 1 || !schedule.getLinks().front().shared ||
            schedule.getLinks().front().offset != 0 || !schedule.getLinks().front().peer.isNone() ||
            schedule.getSlotframes().at(0) < 8 || sampleSize < 4)
        throw cRuntimeError("MSF requires a shared bootstrap slot at offset 0, length >= 8 and at least four samples");
    length = schedule.getSlotframes().at(0);
    channels = schedule.getChannels().size();
    if (maxTx < 2 || maxTx > 65536 || (maxTx & (maxTx - 1)) || checkInterval <= SIMTIME_ZERO)
        throw cRuntimeError("Invalid MSF delivery sampling settings");
    nextCheck = simTime() + checkInterval;
    // RFC 9033 section 9, with macTschMaxBE=7. Allow at least one opportunity.
    timeout = SimTime(int64_t(127) * std::max(1,retries) * length * 10,SIMTIME_MS);
    if (!commands.empty()) {
        sfid = 128; // Local experiment, distinct from the MSF scheduling function.
        static const std::map<std::string,Command> names{{"ADD",ADD},{"DELETE",DELETE},{"RELOCATE",RELOCATE},
                {"COUNT",COUNT},{"LIST",LIST},{"SIGNAL",SIGNAL},{"CLEAR",CLEAR}};
        std::istringstream input(commands);
        std::string name;
        while (input >> name) {
            if (name == "listen")
                continue;
            bool three = name == "ADD3" || name == "RELOCATE3";
            if (three) name.pop_back();
            if (!names.count(name))
                throw cRuntimeError("Unknown 6P command %s",name.c_str());
            script.emplace_back(names.at(name),three);
        }
    }
    schedule.setSlotframe(1,length);
    schedule.setSlotframe(2,length);
    auto [slot,channel] = autonomous(local);
    schedule.addLink({1,slot,channel,false,true,false,{}});
}

SixTop::Cell SixTop::autonomous(const Address& peer) const
{
    return {1 + sax(peer.getExtended(),length - 1),sax(peer.getExtended(),channels)};
}

bool SixTop::available(int offset) const
{
    if (offset <= 0 || offset >= length)
        return false;
    for (auto& link : schedule.getLinks())
        if (link.offset == offset)
            return false;
    for (auto& [peer,t] : pending) {
        if (t.chosen && t.chosen->first == offset)
            return false;
        for (auto& cell : t.offered)
            if (cell.first == offset)
                return false;
    }
    return true;
}

std::vector<SixTop::Cell> SixTop::cells(const Address& peer, bool transmit) const
{
    std::vector<Cell> result;
    for (auto& link : schedule.getLinks())
        if (link.negotiated && link.peer == peer && link.tx == transmit)
            result.emplace_back(link.offset,link.channel);
    std::sort(result.begin(),result.end());
    return result;
}

std::vector<SixTop::Cell> SixTop::candidates(uint8_t seq) const
{
    std::vector<Cell> result;
    auto start = sax(local.getExtended() ^ seq,length - 1);
    auto autonomousTx = parent.isNone() ? 0 : autonomous(parent).first;
    for (int i = 0; i < length - 1 && result.size() < 5; i++) {
        int offset = 1 + (start + i) % (length - 1);
        if (offset != autonomousTx && available(offset))
            result.emplace_back(offset,(offset + seq) % channels);
    }
    return result;
}

void SixTop::initiate(Command command, const Address& peer, bool transmit, bool threeStep, std::optional<Cell> old)
{
    if (peer.isNone() || pending.count(peer))
        return;
    Transaction t{command,sequence[peer],true};
    t.transmit = transmit;
    t.threeStep = threeStep;
    // RFC 8137 subtype 1, RFC 8480 version 0, request, unused metadata.
    Bytes content{1,0,command,sfid,t.seq,0,0};
    if (command == SIGNAL)
        content.insert(content.end(),{0x4d,0x49});
    else if (command != CLEAR) {
        content.push_back(transmit ? 1 : 2);
        if (command == LIST)
            content.insert(content.end(),{0,0,0,20,0});
        else if (command != COUNT) {
            content.push_back(1);
            if (command != ADD) {
                auto current = cells(peer,transmit);
                if (current.empty())
                    return;
                t.old = old.value_or(current.back());
                append(content,t.old->first);
                append(content,t.old->second);
            }
            if (command != DELETE && !threeStep) {
                t.offered = candidates(t.seq);
                if (t.offered.size() < 5)
                    return;
                for (auto& cell : t.offered) {
                    append(content,cell.first);
                    append(content,cell.second);
                }
            }
        }
    }
    pending[peer] = t;
    queue.push_back({peer,content,true});
    EV_INFO << "6P request command=" << int(command) << " peer=" << peer.str() << " seq=" << int(t.seq) << endl;
}

void SixTop::clear(const Address& peer)
{
    for (auto link : std::vector<Schedule::Link>(schedule.getLinks()))
        if (link.negotiated && link.peer == peer)
            schedule.removeLink(2,link.offset,peer);
    sequence[peer] = 0;
}

void SixTop::finish(const Address& peer, bool apply, bool advance)
{
    auto t = pending.at(peer);
    pending.erase(peer);
    EV_INFO << "6P end command=" << int(t.command) << " seq=" << int(t.seq) << " initiator=" << t.initiator
            << " apply=" << apply << " advance=" << advance << endl;
    if (advance)
        sequence[peer] = t.seq == 255 ? 1 : t.seq + 1;
    // A disconnected former parent cannot acknowledge CLEAR. Exhaust the
    // MAC retry budget once, then release our own cells without retrying
    // forever or claiming that the peer's copy has also been removed.
    if (t.command == CLEAR && (apply || retire.count(peer))) {
        clear(peer);
        retire.erase(peer);
    }
    else if (apply && t.chosen) {
        if (t.old) {
            schedule.removeLink(2,t.old->first,peer);
            delivery.erase(t.old->first);
        }
        if (t.command != DELETE)
            schedule.addLink({2,t.chosen->first,t.chosen->second,t.transmit,!t.transmit,false,peer,true});
        EV_INFO << "6P committed command=" << int(t.command) << " peer=" << peer.str()
                << " slot=" << t.chosen->first << " channel=" << t.chosen->second << " tx=" << t.transmit
                << " nextSeq=" << int(sequence[peer]) << endl;
    }
}

void SixTop::request(const Address& peer, const Bytes& content)
{
    uint8_t code = content[2], seq = content[4];
    auto error = [&](uint8_t result) {
        queue.push_back({peer,{1,0x10,result,content[3],seq},false});
    };
    if ((content[1] & 15) != 0) return error(4);
    if (content[3] != sfid) return error(5);
    if (auto it = pending.find(peer); it != pending.end()) {
        // RFC 8480 §3.4.3. A second request before our first response
        // requires RC_RESET. Leave the first transaction and its SeqNum intact.
        const auto& active = it->second;
        return error(!active.initiator && !active.acknowledged ? 3 : 8);
    }
    if (code != CLEAR && seq != sequence[peer]) {
        // RFC 8480 figures 31 and 32. Both forms of reset are signaled
        // with zero, including a nonzero request to a freshly reset peer.
        if (sequence[peer] == 0)
            seq = 0;
        return error(6);
    }
    if (code < ADD || code > CLEAR || content.size() < 7)
        return error(2);
    Transaction t{Command(code),seq,false};
    Bytes reply{1,0x10,0,sfid,seq};
    if (code == CLEAR) {
        if (content.size() != 7) return error(2);
    }
    else if (code == SIGNAL)
        EV_INFO << "6P SIGNAL bytes=" << content.size() - 7 << endl;
    else {
        if (content.size() < 8 || (content[7] != 1 && content[7] != 2)) return error(2);
        t.transmit = content[7] == 2;
        auto existing = cells(peer,t.transmit);
        if (code == COUNT) {
            if (content.size() != 8) return error(2);
            append(reply,existing.size());
        }
        else if (code == LIST) {
            if (content.size() != 13) return error(2);
            auto first = word(content,9);
            auto count = std::min(20,word(content,11));
            int end = std::min(int(existing.size()),first + count);
            for (int i = first; i < end; i++) {
                append(reply,existing[i].first);
                append(reply,existing[i].second);
            }
            if (end == int(existing.size())) reply[2] = 1;
        }
        else {
            if (content.size() < 9 || (content.size() - 9) % 4 || content[8] != 1)
                return error(7);
            size_t index = 9;
            if (code != ADD) {
                if (content.size() == 9) {
                    if (code != DELETE || existing.empty())
                        return error(7);
                    t.old = existing.front();
                }
                else
                    t.old = Cell{word(content,index),word(content,index + 2)};
                if (std::find(existing.begin(),existing.end(),*t.old) == existing.end())
                    return error(7);
                index += 4;
                if (code == DELETE)
                    t.chosen = t.old;
            }
            if (code != DELETE && index == content.size()) {
                if (!sfid)
                    return error(7);
                t.threeStep = true;
                t.offered = candidates(t.seq);
                for (auto& cell : t.offered) {
                    append(reply,cell.first);
                    append(reply,cell.second);
                }
            }
            else if (code != DELETE)
                for (; index < content.size(); index += 4) {
                    int slot = word(content,index), channel = word(content,index + 2);
                    if (available(slot) && channel < channels) {
                        t.chosen = Cell{slot,channel};
                        break;
                    }
                }
            if (t.chosen) {
                append(reply,t.chosen->first);
                append(reply,t.chosen->second);
            }
        }
    }
    pending[peer] = t;
    queue.push_back({peer,reply,true});
}

void SixTop::response(const Address& peer, const Bytes& content)
{
    auto it = pending.find(peer);
    if (it == pending.end() || !it->second.initiator || !it->second.acknowledged ||
            (it->second.seq != content[4] && !(content[2] == 6 && content[4] == 0)) ||
            content[3] != sfid || it->second.confirmation || (content[1] & 15))
        return;
    auto& t = it->second;
    if (content[2] != 0 && !(content[2] == 1 && t.command == LIST)) {
        bool recover = t.command != CLEAR && (content[2] == 6 || content[2] == 7);
        if (t.threeStep && content[2] > 9)
            queue.push_back({peer,{1,0x20,2,sfid,t.seq},false});
        finish(peer,false,true);
        if (recover) {
            clear(peer);
            initiate(CLEAR,peer);
        }
        return;
    }
    if (t.threeStep) {
        if ((content.size() - 5) % 4)
            return;
        Bytes result{1,0x20,0,sfid,t.seq};
        for (size_t i = 5; i < content.size(); i += 4) {
            int offset = word(content,i), channel = word(content,i + 2);
            if (available(offset) && channel < channels) {
                t.chosen = Cell{offset,channel};
                append(result,offset);
                append(result,channel);
                break;
            }
        }
        t.confirmation = true;
        queue.push_back({peer,result,true});
        return;
    }
    if (t.command == COUNT || t.command == LIST) {
        if (t.command == COUNT ? content.size() != 7 : (content.size() - 5) % 4 != 0)
            return;
        auto count = t.command == COUNT ? word(content,5) : (content.size() - 5) / 4;
        EV_INFO << "6P query command=" << int(t.command) << " cells=" << count << endl;
    }
    else if (t.command != CLEAR && t.command != SIGNAL && content.size() == 9) {
        Cell chosen{word(content,5),word(content,7)};
        if (t.command == DELETE ? t.old != chosen : std::find(t.offered.begin(),t.offered.end(),chosen) == t.offered.end())
            return;
        t.chosen = chosen;
    }
    else if (content.size() != 5)
        return;
    finish(peer,true,true);
}

void SixTop::confirmation(const Address& peer, const Bytes& content, bool ackSent)
{
    auto it = pending.find(peer);
    if (it == pending.end() || it->second.initiator || !it->second.threeStep || !it->second.acknowledged ||
            it->second.seq != content[4] || content[3] != sfid || (content[1] & 15))
        return;
    auto& t = it->second;
    if (content.size() == 9) {
        Cell chosen{word(content,5),word(content,7)};
        if (std::find(t.offered.begin(),t.offered.end(),chosen) == t.offered.end())
            return;
        t.chosen = chosen;
    }
    else if (content.size() != 5)
        return;
    finish(peer,ackSent && content[2] == 0,ackSent);
}

void SixTop::receive(const Address& peer, const Bytes& content, bool ackSent)
{
    if (content.size() < 5 || content[0] != 1 || !peer.isExtended() || peer.isExtendedGroup())
        return;
    lastActivity[peer] = simTime();
    auto type = (content[1] >> 4) & 3;
    if (type == 0)
        request(peer,content);
    else if (type == 1)
        response(peer,content);
    else if (type == 2)
        confirmation(peer,content,ackSent);
}

void SixTop::update(const Address& next, const std::vector<Address>& destinations)
{
    std::vector<Address> expired;
    for (auto& [peer,t] : pending)
        if (t.acknowledged && !t.confirmation && simTime() >= t.deadline)
            expired.push_back(peer);
    for (auto& peer : expired)
        finish(peer,false,pending.at(peer).initiator);
    if (next != parent) {
        if (!parent.isNone()) {
            targetTx = std::max(1,int(cells(parent,true).size()));
            targetRx = cells(parent,false).size();
            retire.insert(parent);
            // Retire outstanding policy decisions. Late replies to the old
            // parent must not install cells after a migration.
            auto previous = pending.find(parent);
            if (previous != pending.end() && previous->second.initiator) {
                if (sending && sending->peer == parent)
                    sending->tracked = false;
                queue.erase(std::remove_if(queue.begin(),queue.end(),[&](const auto& packet) {
                    return packet.peer == parent && packet.tracked;
                }),queue.end());
                finish(parent,false,previous->second.acknowledged);
            }
        }
        parent = next;
        retire.erase(parent);
        tx = rx = {};
        delivery.clear();
    }
    if (sfid) {
        if (!script.empty() && !parent.isNone() && !pending.count(parent)) {
            auto [command,threeStep] = script.front();
            script.pop_front();
            initiate(command,parent,true,threeStep);
        }
    }
    else if (!parent.isNone()) {
        if (int(cells(parent,true).size()) < targetTx)
            initiate(ADD,parent);
        else if (int(cells(parent,false).size()) < targetRx)
            initiate(ADD,parent,false);
        else {
            targetTx = 1;
            targetRx = 0;
            for (auto& peer : retire)
                initiate(CLEAR,peer);
        }
    }
    if (!sfid && simTime() >= nextCheck) {
        checkCollisions();
        nextCheck = simTime() + checkInterval;
    }

    std::set<Address> demand;
    for (auto& peer : destinations)
        if (peer.isExtended() && cells(peer,true).empty())
            demand.insert(peer);
    for (auto& packet : queue)
        if (cells(packet.peer,true).empty())
            demand.insert(packet.peer);
    for (auto link : std::vector<Schedule::Link>(schedule.getLinks()))
        if (link.handle == 1 && link.tx && !demand.erase(link.peer))
            schedule.removeLink(1,link.offset,link.peer);
    for (auto& peer : demand) {
        auto [slot,channel] = autonomous(peer);
        schedule.addLink({1,slot,channel,true,false,true,peer});
    }
}

void SixTop::account(bool transmit, bool used)
{
    auto& counter = transmit ? tx : rx;
    counter.used += used;
    if (++counter.elapsed == sampleSize) {
        auto capacity = cells(parent,transmit).size();
        if (int64_t(counter.used) * 4 > int64_t(3) * sampleSize)
            initiate(ADD,parent,transmit);
        else if (int64_t(counter.used) * 4 < sampleSize && capacity > (transmit ? 1u : 0u))
            initiate(DELETE,parent,transmit);
        counter = {};
    }
}

void SixTop::observe(uint64_t asn, const std::optional<Schedule::Selection>& cell,
        bool sent, bool acknowledged, const Address& source)
{
    if (!source.isNone())
        lastActivity[source] = simTime();
    if (cell && acknowledged)
        lastActivity[cell->link.peer] = simTime();
    if (sfid || parent.isNone())
        return;
    // Count elapsed opportunities even if there was no packet to transmit.
    int offset = asn % length;
    for (auto& link : schedule.getLinks()) {
        if (link.offset != offset)
            continue;
        if (link.handle == 1 && link.rx && cells(parent,false).empty())
            account(false,source == parent);
        else if (link.negotiated && link.peer == parent) {
            bool used = cell && cell->link.negotiated && (link.tx ? sent : source == parent);
            account(link.tx,used);
            if (link.tx && used) {
                auto& stats = delivery[link.offset];
                stats.acknowledged += acknowledged;
                if (++stats.sent == unsigned(maxTx)) {
                    stats.sent /= 2;
                    stats.acknowledged /= 2;
                    stats.sampled = true;
                }
            }
        }
    }
}

void SixTop::checkCollisions()
{
    double best = 0, worst = 1;
    std::optional<Cell> impaired;
    for (auto& cell : cells(parent,true)) {
        auto& stats = delivery[cell.first];
        if (!stats.sampled)
            continue;
        double pdr = double(stats.acknowledged) / stats.sent;
        best = std::max(best,pdr);
        if (pdr < worst) {
            worst = pdr;
            impaired = cell;
        }
    }
    if (impaired && best - worst > 0.5)
        initiate(RELOCATE,parent,true,false,impaired);
    // Idle child policy. CLEAR probes stale state over the radio, with local
    // release on persistent silence so vanished children cannot pin cells.
    std::set<Address> stale;
    for (auto& link : schedule.getLinks())
        if (link.negotiated && link.peer != parent && !pending.count(link.peer) &&
                simTime() - lastActivity[link.peer] > 3 * checkInterval)
            stale.insert(link.peer);
    for (auto& peer : stale) {
        retire.insert(peer);
        initiate(CLEAR,peer);
    }
}

SixTop::Address SixTop::nextDestination() const
{
    return queue.empty() ? Address() : queue.front().peer;
}

SixTop::Bytes SixTop::takeMessage()
{
    sending = queue.front();
    queue.pop_front();
    return sending->content;
}

void SixTop::sent(bool success)
{
    auto packet = std::move(*sending);
    sending.reset();
    if (!packet.tracked || !pending.count(packet.peer) || pending.at(packet.peer).seq != packet.content[4])
        return;
    auto& t = pending.at(packet.peer);
    if (t.confirmation)
        finish(packet.peer,success,t.acknowledged);
    else if (success && (t.initiator || t.threeStep)) {
        t.acknowledged = true;
        t.deadline = simTime() + timeout;
    }
    else {
        // Exhausting the final-response ACK budget can leave the initiator
        // with a cell we never installed. Recover over the autonomous link.
        bool inconsistent = !success && !t.initiator && !t.threeStep && t.chosen.has_value();
        finish(packet.peer,success,success);
        if (inconsistent)
            initiate(CLEAR,packet.peer);
    }
}

} // namespace inet::sixtisch
