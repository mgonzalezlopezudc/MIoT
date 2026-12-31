// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/applications/ble/BleHost.h"
#include <algorithm>

namespace inet::ble {
using namespace omnetpp;

// This example keeps one SDU per channel and uses one receive credit at a time.
void BleHost::creditSignal(const Bytes& pdu)
{
    if (pdu.size() < 4 || pdu[1] == 0 || read(pdu, 2, 2) != pdu.size() - 4)
        return;
    int code = pdu[0], id = pdu[1];
    if (enhanced && code >= 0x17 && code <= 0x1a) {
        enhancedSignal(pdu);
        return;
    }
    if (code == 0x14 && pdu.size() == 14) {
        int remote = read(pdu, 6, 2);
        bool used = false;
        for (const auto& entry : creditChannels)
            used |= entry.second.peerCid == remote;
        int local = 0x40;
        while (local <= 0x7f && creditChannels.count(local)) ++local;
        int result = read(pdu, 4, 2) != unsigned(par("creditPsm").intValue()) ? 2 :
                remote < 0x40 || remote > 0x7f ? 9 : used ? 10 :
                read(pdu, 8, 2) < 23 || read(pdu, 10, 2) < 23 ? 11 :
                local > 0x7f ? 4 : 0;
        sendL2cap(5, {0x15, uint8_t(id), 10, 0, uint8_t(result ? 0 : local), 0,
                      uint8_t(networkProfile ? 1 : 0), 5, 23, 0, 1, 0, uint8_t(result), 0});
        if (!result) {
            auto& channel = creditChannels[local];
            channel.localCid = local;
            channel.peerCid = remote;
            channel.peerMps = read(pdu, 10, 2);
            channel.peerMtu = read(pdu, 8, 2);
            channel.txCredits = read(pdu, 12, 2);
            channel.rxCredits = 1;
            channel.open = true;
            networkReady();
            EV_INFO << "BLE credit-open localCid=" << local << " peerCid=" << remote << endl;
        }
    }
    else if (code == 0x15 && pdu.size() == 14) {
        for (auto& entry : creditChannels) {
            auto& channel = entry.second;
            if (channel.enhanced || channel.requestId != id || channel.open) continue;
            channel.requestId = 0;
            if (read(pdu, 12, 2)) return;
            int remote = read(pdu, 4, 2), mps = read(pdu, 8, 2);
            bool used = false;
            for (const auto& other : creditChannels)
                used |= other.second.open && other.second.peerCid == remote;
            if (remote < 0x40 || remote > 0x7f || used ||
                    read(pdu, 6, 2) < channel.tx.size() || mps < 23) return;
            channel.peerCid = remote;
            channel.peerMps = mps;
            channel.peerMtu = read(pdu, 6, 2);
            channel.txCredits = read(pdu, 10, 2);
            channel.open = true;
            networkReady();
            EV_INFO << "BLE credit-open localCid=" << channel.localCid << " peerCid=" << remote << endl;
            creditPump(channel);
            return;
        }
    }
    else if (code == 0x16 && pdu.size() == 8) {
        int cid = read(pdu, 4, 2), grant = read(pdu, 6, 2);
        for (auto& entry : creditChannels) {
            auto& channel = entry.second;
            if (channel.open && !channel.disconnecting && channel.peerCid == cid && grant) {
                if (channel.txCredits + grant > 65535) {
                    disconnectCredit(channel);
                    return;
                }
                channel.txCredits += grant;
                EV_INFO << "BLE credit-grant count=" << grant << " cid=" << cid << endl;
                creditPump(channel);
                return;
            }
        }
    }
    else if ((code == 0x06 || code == 0x07) && pdu.size() == 8) {
        int dcid = read(pdu, 4, 2), scid = read(pdu, 6, 2);
        int local = code == 0x06 ? dcid : scid;
        auto it = creditChannels.find(local);
        if (it == creditChannels.end()) {
            // Core 5.4 Vol 3 Part A §§4.1 and 4.6. An unknown destination
            // requires Invalid CID, with the disputed endpoints in request order.
            if (code == 0x06)
                sendL2cap(5, {0x01, uint8_t(id), 6, 0, 2, 0, pdu[4], pdu[5], pdu[6], pdu[7]});
            return;
        }
        if (!it->second.open ||
                it->second.peerCid != (code == 0x06 ? scid : dcid) ||
                (code == 0x07 && (!it->second.disconnecting || it->second.requestId != id))) return;
        if (code == 0x06)
            sendL2cap(5, {0x07, uint8_t(id), 4, 0, uint8_t(dcid), uint8_t(dcid >> 8), uint8_t(scid), uint8_t(scid >> 8)});
        EV_INFO << "BLE credit-close localCid=" << local << endl;
        creditChannels.erase(it);
        if (networkProfile && creditChannels.empty()) send(new M(M::NETWORK_CLOSED), "networkOut");
    }
}

void BleHost::disconnectCredit(CreditChannel& channel)
{
    if (channel.disconnecting) return;
    channel.disconnecting = true;
    channel.requestId = channel.localCid;
    sendL2cap(5, {0x06, uint8_t(channel.requestId), 4, 0,
                  uint8_t(channel.peerCid), 0, uint8_t(channel.localCid), 0});
}

void BleHost::creditPump(CreditChannel& channel)
{
    if (!channel.open || channel.disconnecting || !channel.txCredits) return;
    if (channel.txOffset >= channel.tx.size() && !channel.queued.empty()) {
        channel.tx = std::move(channel.queued.front());
        channel.queued.pop_front();
        channel.txOffset = 0;
    }
    if (channel.txOffset >= channel.tx.size()) return;
    Bytes frame;
    if (!channel.txOffset) append(frame, channel.tx.size(), 2);
    size_t count = std::min({channel.tx.size() - channel.txOffset, size_t(channel.peerMps) - frame.size(), size_t(channel.enhanced ? 1280 : 23) - frame.size()});
    frame.insert(frame.end(), channel.tx.begin() + channel.txOffset, channel.tx.begin() + channel.txOffset + count);
    channel.txOffset += count;
    --channel.txCredits;
    sendL2cap(channel.peerCid, frame);
    EV_INFO << "BLE credit-tx octets=" << count << " remainingCredits=" << channel.txCredits << " cid=" << channel.localCid << endl;
}

void BleHost::creditData(int cid, const Bytes& pdu)
{
    auto it = creditChannels.find(cid);
    if (it == creditChannels.end()) return;
    auto& channel = it->second;
    if (!channel.open || channel.disconnecting) return;
    // Only the first K-frame carries the SDU length. Those two octets
    // are outside the information payload (Core 5.4 Vol 3 Part A §3.4.3).
    size_t offset = channel.expectedSdu < 0 ? 2 : 0;
    if (!channel.rxCredits || pdu.empty() || pdu.size() < offset || pdu.size() - offset > size_t(channel.receiveMps)) {
        disconnectCredit(channel);
        return;
    }
    --channel.rxCredits;
    if (offset) {
        channel.expectedSdu = read(pdu, 0, 2);
        if (channel.expectedSdu < 1 || channel.expectedSdu > (networkProfile ? 1281 : 1280)) { disconnectCredit(channel); return; }
    }
    channel.rx.insert(channel.rx.end(), pdu.begin() + offset, pdu.end());
    if (channel.rx.size() > size_t(channel.expectedSdu)) {
        disconnectCredit(channel); return;
    }
    if (channel.rx.size() == size_t(channel.expectedSdu)) {
        EV_INFO << "BLE credit-sdu bytes=" << hex(channel.rx) << " cid=" << cid << endl;
        if (ipv6Profile) receiveIpv6Udp(channel.rx);
        if (networkProfile) send(new M(M::NETWORK_RECEIVE, 0, channel.rx), "networkOut");
        ++creditSdus;
        channel.rx.clear(); channel.expectedSdu = -1;
        if (par("creditDisconnect").boolValue()) {
            disconnectCredit(channel);
            return;
        }
    }
    sendL2cap(5, {0x16, 2, 4, 0, uint8_t(cid), 0, 1, 0});
    ++channel.rxCredits;
}
}
