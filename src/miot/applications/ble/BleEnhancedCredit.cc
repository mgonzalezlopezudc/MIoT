// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/applications/ble/BleHost.h"

#include <algorithm>
#include <set>

namespace inet::ble {

// Bluetooth Core 5.4, Vol 3 Part A. One bundled request is outstanding
// at a time. The response retains a slot for each rejected source CID.
void BleHost::enhancedSignal(const Bytes& pdu, bool deferred)
{
    int code = pdu[0], id = pdu[1];
    if (code == 0x17 || code == 0x18) {
        if (pdu.size() < 14 || pdu.size() > 22 || pdu.size() % 2) return;
        int count = (pdu.size() - 12) / 2;
        int offset = code == 0x17 ? 6 : 4;
        int mtu = read(pdu, offset, 2), mps = read(pdu, offset + 2, 2), credits = read(pdu, offset + 4, 2);
        bool valid = mtu >= 64 && mps >= 64 && mps <= 65533 && credits > 0;
        std::set<int> used;
        for (const auto& entry : creditChannels)
            if (entry.second.open) used.insert(entry.second.peerCid);
        if (code == 0x17) {
            int error = read(pdu, 4, 2) != unsigned(par("creditPsm").intValue()) ? 2 : valid ? 0 : 12;
            if (!error && !deferred && par("setupDecisionDelay").doubleValue() > 0) {
                if (setupDecision->isScheduled()) return;
                // All connections pending, no further information. No channel
                // is usable before the final decision is sent.
                Bytes pending(pdu.size(), 0);
                pending[0] = 0x18;
                pending[1] = id;
                pending[2] = pdu.size() - 4;
                pending[10] = 0x0d;
                sendL2cap(5, pending);
                deferredSetup = pdu;
                scheduleAfter(par("setupDecisionDelay"), setupDecision);
                return;
            }
            int result = error;
            Bytes reply{0x18, uint8_t(id), uint8_t(8 + 2 * count), 0};
            append(reply, 1280, 2);
            append(reply, par("enhancedMps").intValue(), 2);
            append(reply, 1, 2);
            append(reply, 0, 2);
            for (int i = 0; i < count; ++i) {
                int remote = read(pdu, 12 + 2 * i, 2);
                int local = 0x50;
                while (local <= 0x7f && creditChannels.count(local)) ++local;
                int failure = error;
                if (!failure && (remote < 0x40 || remote > 0x7f)) failure = 9;
                if (!failure && used.count(remote)) failure = 10;
                if (!failure && (local > 0x7f || creditChannels.size() >= size_t(par("enhancedCapacity").intValue())))
                    failure = 4;
                if (failure) {
                    if (!result) result = failure;
                    append(reply, 0, 2);
                    ++enhancedRefused;
                    continue;
                }
                auto& channel = creditChannels[local];
                channel.enhanced = true;
                channel.open = true;
                channel.localCid = local;
                channel.peerCid = remote;
                channel.peerMps = mps;
                channel.peerMtu = mtu;
                channel.receiveMps = par("enhancedMps");
                channel.txCredits = credits;
                channel.rxCredits = 1;
                used.insert(remote);
                append(reply, local, 2);
                ++enhancedOpened;
            }
            reply[10] = result;
            sendL2cap(5, reply);
            return;
        }

        if (id != pendingEnhanced || !enhancedTimer->isScheduled() ||
                count != par("creditChannels").intValue()) return;
        int result = read(pdu, 10, 2);
        if (result >= 13 && result <= 15) {
            // Core 5.4, Vol 3 Part A section 6.2. Repeating a Pending
            // response cannot extend the deadline indefinitely.
            if (!extendedWait) {
                ++pendingResponses;
                extendedWait = true;
                rescheduleAfter(60, enhancedTimer);
            }
            return;
        }
        if (result > 12 || result == 1 || result == 3) return;
        // For an all-refused result the other response fields are ignored.
        bool allRefused = result != 0 && result != 4 && result != 9 && result != 10;
        // Validate the entire ordered array before admitting any channel.
        std::vector<int> peers;
        for (int i = 0; i < count; ++i) {
            auto it = creditChannels.find(0x40 + i);
            int remote = allRefused ? 0 : read(pdu, 12 + 2 * i, 2);
            if (it == creditChannels.end() || it->second.requestId != id || it->second.open) return;
            if (remote && (!valid || remote < 0x40 || remote > 0x7f || !used.insert(remote).second)) return;
            if (!remote && result == 0) return;
            peers.push_back(remote);
        }
        cancelEvent(enhancedTimer);
        extendedWait = false;
        pendingEnhanced = 0;
        for (int i = 0; i < count; ++i) {
            int local = 0x40 + i;
            if (!peers[i]) {
                creditChannels.erase(local);
                ++enhancedRefused;
                continue;
            }
            auto& channel = creditChannels.at(local);
            channel.open = true;
            channel.requestId = 0;
            channel.peerCid = peers[i];
            channel.peerMps = mps;
            channel.peerMtu = mtu;
            channel.txCredits = credits;
            ++enhancedOpened;
        }
        if (creditChannels.empty()) return;
        if (par("reconfigureMps").intValue()) {
            // Core 5.4 Vol 3 Part A §4.27 names the endpoints on the
            // sender of the request. Ordinary LE channels can share this link.
            Bytes request{0x19, 2, 4, 0};
            append(request, 1280, 2);
            append(request, par("reconfigureMps").intValue(), 2);
            for (auto& [cid, channel] : creditChannels) {
                if (!channel.enhanced || !channel.open || channel.disconnecting) continue;
                channel.reconfiguring = true;
                append(request, cid, 2);
            }
            if (request.size() > 8) {
                request[2] = request.size() - 4;
                pendingReconfigure = request[1];
                sendL2cap(5, request, pendingReconfigure);
                return;
            }
        }
    }
    else if (code == 0x19) {
        if (pdu.size() < 10 || pdu.size() > 18 || pdu.size() % 2) return;
        int mtu = read(pdu, 4, 2), mps = read(pdu, 6, 2);
        int result = mps < 64 || mps > 65533 ? 4 : 0;
        std::set<int> targets;
        for (size_t pos = 8; pos < pdu.size() && !result; pos += 2) {
            int cid = read(pdu, pos, 2);
            auto it = std::find_if(creditChannels.begin(), creditChannels.end(), [cid](const auto& entry) {
                return entry.second.enhanced && entry.second.open && entry.second.peerCid == cid;
            });
            if (it == creditChannels.end() || it->second.disconnecting || !targets.insert(it->first).second)
                result = 3;
            else if (mtu < it->second.peerMtu) result = 1;
            else if (pdu.size() > 10 && mps < it->second.peerMps) result = 2;
        }
        if (!result) {
            for (int cid : targets) {
                auto& channel = creditChannels.at(cid);
                channel.peerMtu = mtu;
                channel.peerMps = mps;
            }
            ++reconfigured;
        }
        else ++reconfigureFailed;
        sendL2cap(5, {0x1a, uint8_t(id), 2, 0, uint8_t(result), 0});
        return;
    }
    else {
        if (id != pendingReconfigure || !enhancedTimer->isScheduled() || pdu.size() != 6) return;
        int result = read(pdu, 4, 2);
        if (result > 4) return;
        cancelEvent(enhancedTimer);
        pendingReconfigure = 0;
        for (auto& entry : creditChannels) {
            auto& channel = entry.second;
            if (!channel.reconfiguring) continue;
            channel.reconfiguring = false;
            if (result == 0) channel.receiveMps = par("reconfigureMps");
        }
        if (result == 0) ++reconfigured;
        else ++reconfigureFailed;
    }
    for (auto& entry : creditChannels) {
        auto& channel = entry.second;
        if (channel.tx.size() > size_t(channel.peerMtu)) disconnectCredit(channel);
        else creditPump(channel);
    }
}
}
