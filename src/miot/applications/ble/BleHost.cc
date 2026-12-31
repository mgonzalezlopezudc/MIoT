// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/applications/ble/BleHost.h"

#include <memory>
#include <sstream>

namespace inet::ble {

using namespace omnetpp;

Define_Module(BleHost);

BleHost::~BleHost()
{
    cancelAndDelete(setupDecision);
    cancelAndDelete(enhancedTimer);
    cancelAndDelete(requestTimer);
    cancelAndDelete(indicationTimer);
}

void BleHost::initialize()
{
    setupDecision = new cMessage("Enhanced L2CAP setup decision");
    enhancedTimer = new cMessage("Enhanced L2CAP signaling timeout");
    requestTimer = new cMessage("ATT request timeout");
    indicationTimer = new cMessage("ATT indication timeout");
    localMtu = par("localMtu");
    if (localMtu < 23 || localMtu > 64 || par("sampleSize").intValue() < 1 || par("sampleSize").intValue() > 512)
        throw cRuntimeError("Unsupported ATT MTU or sample size");
    ipv6Profile = par("application").stdstringValue() == "ipv6";
    networkProfile = par("application").stdstringValue() == "network";
    creditProfile = networkProfile || ipv6Profile || par("application").stdstringValue() == "credit";
    enhanced = par("enhancedCredits");
    if (enhanced && (par("setupDecisionDelay").doubleValue() < 0 || !creditProfile || ipv6Profile || networkProfile ||
            par("enhancedMps").intValue() < 64 || par("enhancedMps").intValue() > 1280 ||
            par("enhancedCapacity").intValue() < 0 || par("enhancedCapacity").intValue() > 5 ||
            (par("reconfigureMps").intValue() && (par("reconfigureMps").intValue() < 64 ||
                    par("reconfigureMps").intValue() > 1280))))
        throw cRuntimeError("Enhanced credits need a scripted channel and valid receive limits");
    sensor = par("application").stdstringValue() == "sensor";
    subscriber = par("application").stdstringValue() == "subscriber";
    start();
}

void BleHost::start()
{
    auto role = par("role").stdstringValue();
    if (role == "off")
        return;
    auto command = role == "advertise" ? M::ADVERTISE : role == "active" ? M::ACTIVE :
            role == "passive" ? M::PASSIVE : M::INITIATE;
    send(new M(command, 0, parseHex(par("initialFragment").stdstringValue())), "controllerOut");
}

void BleHost::connected()
{
    connections++;
    blocked = exchanged = false;
    mtu = 23;
    configuration = outstanding = 0;
    service = last = characteristic = descriptor = 0;
    confirm = silent = nextSample = -1;
    step = START;
    auto update = par("update").stdstringValue();
    if (!update.empty())
        send(new M(M::UPDATE, handle, parseHex(update)), "controllerOut");
    std::istringstream input(par("fragments").stdstringValue());
    std::string token;
    while (input >> token) {
        submitFragment(std::stoi(token.substr(0, 1)), parseHex(token.substr(2)));
    }
    creditChannels.clear();
    pendingEnhanced = pendingReconfigure = 0;
    if (creditProfile && par("role").stdstringValue() == "initiate") {
        Bytes data = networkProfile ? Bytes{} : ipv6Profile ? encodeIpv6Udp() : parseHex(par("creditSdu").stdstringValue());
        if (!networkProfile && (data.empty() || data.size() > 1280))
            throw cRuntimeError("Credit example SDU must contain 1..1280 octets");
        int psm = par("creditPsm"), count = par("creditChannels");
        if ((psm != 0x80 && psm != 0x23) || count < 1 || count > (enhanced ? 5 : 4))
            throw cRuntimeError("Unsupported SPSM or channel count");
        Bytes bundle;
        if (enhanced) {
            pendingEnhanced = 1;
            bundle = {0x17, 1, uint8_t(8 + 2 * count), 0};
            append(bundle, psm, 2);
            append(bundle, 1280, 2);
            append(bundle, par("enhancedMps").intValue(), 2);
            append(bundle, 1, 2);
        }
        for (int i = 0; i < count; ++i) {
            int cid = 0x40 + i, id = i + 1;
            auto& channel = creditChannels[cid];
            channel.localCid = cid;
            channel.requestId = id;
            channel.rxCredits = 1;
            channel.tx = data;
            if (enhanced) {
                channel.enhanced = true;
                channel.requestId = pendingEnhanced;
                channel.receiveMps = par("enhancedMps");
                append(bundle, cid, 2);
                continue;
            }
            sendL2cap(5, {0x14, uint8_t(id), 10, 0, uint8_t(psm), 0,
                          uint8_t(cid), 0, uint8_t(networkProfile ? 1 : 0), 5, 23, 0, 1, 0});
        }
        if (enhanced) {
            extendedWait = false;
            sendL2cap(5, bundle, pendingEnhanced);
        }
    }
    if (subscriber) {
        if (localMtu > 23)
            request(MTU, {2, uint8_t(localMtu), 0});
        else
            startSubscription();
    }
}

void BleHost::networkReady()
{
    if (networkProfile) send(new M(M::NETWORK_READY), "networkOut");
}

void BleHost::startSubscription()
{
    if (!par("useKnownHandles").boolValue())
        request(SERVICE, {0x10, 1, 0, 255, 255, 0, 0x28});
    else {
        characteristic = 3;
        descriptor = 4;
        request(SUBSCRIBE, {0x12, 4, 0, 1, 0});
    }
}

void BleHost::report(const Bytes& data)
{
    if (!reports++)
        firstAddress = simTime();
    EV_INFO << "BLE report peer=" << read(data, 0, 6) << endl;
    for (size_t i = 6; i < data.size() && data[i] && i + data[i] < data.size(); i += data[i] + 1)
        if (data[i + 1] == 9) {
            if (!names++)
                firstName = simTime();
            std::string name(data.begin() + i + 2, data.begin() + i + 1 + data[i]);
            EV_INFO << "BLE name=" << name << endl;
            nameReceived(read(data, 0, 6), name);
        }
}

void BleHost::handleMessage(cMessage *message)
{
    if (message == setupDecision) {
        enhancedSignal(deferredSetup, true);
        deferredSetup.clear();
        return;
    }
    if (message == enhancedTimer) {
        // No signaling retransmissions in this profile. Close the channels
        // named in the unanswered request, including channels opened by the peer.
        ++enhancedTimeouts;
        EV_WARN << "Enhanced L2CAP " << (extendedWait ? "ERTX" : "RTX")
                << " expired for identifier " << (pendingEnhanced ? pendingEnhanced : pendingReconfigure) << endl;
        for (auto it = creditChannels.begin(); it != creditChannels.end();) {
            const auto& channel = it->second;
            bool timedOut = pendingEnhanced ? channel.enhanced && !channel.open && channel.requestId == pendingEnhanced
                                            : channel.reconfiguring;
            if (timedOut)
                it = creditChannels.erase(it);
            else
                ++it;
        }
        pendingEnhanced = pendingReconfigure = 0;
        return;
    }
    if (message->isSelfMessage()) {
        blocked = true;
        outstanding = 0;
        failures++;
        EV_INFO << "BLE transaction-failed handle=" << handle << endl;
        cancelEvent(requestTimer);
        cancelEvent(indicationTimer);
        return;
    }
    std::unique_ptr<M> msg(check_and_cast<M *>(message));
    if (msg->type == M::NETWORK_SEND && networkProfile) {
        if (msg->bytes.empty() || msg->bytes.size() > 1281) return;
        for (auto& entry : creditChannels) {
            auto& channel = entry.second;
            if (channel.open && !channel.disconnecting) {
                if (msg->bytes.size() > size_t(channel.peerMtu)) { EV_WARN << "BLE peer MTU exceeded" << endl; return; }
                if (channel.queued.size() >= 32) { EV_WARN << "BLE network queue full" << endl; return; }
                channel.queued.push_back(msg->bytes);
                creditPump(channel);
                return;
            }
        }
        EV_WARN << "BLE network packet dropped: channel closed" << endl;
    }
    else if (msg->type == M::COMPLETE) {
        if (enhanced && msg->handle == handle && msg->bytes.at(0) == M::SEND && awaitingAdmission) {
            awaitingAdmission = false;
            if (msg->success) {
                outgoingFragments.pop_front();
                pumpFragments();
            }
            else {
                ++admissionDeferrals;
                queueFull = true;
            }
        }
        else if (!msg->success)
            EV_WARN << "BLE rejected command=" << int(msg->bytes.at(0)) << endl;
    }
    else if (msg->type == M::REPORT)
        report(msg->bytes);
    else if (msg->type == M::CONNECTED) {
        handle = msg->handle;
        connected();
    }
    else if (msg->handle == handle && handle) {
        if (msg->type == M::RECEIVE) {
            EV_INFO << "BLE host event=" << msg->event << " llid=" << msg->llid << " bytes=" << hex(msg->bytes) << endl;
            fragment(*msg);
        }
        else if (msg->type == M::TRANSMITTED) {
            int identifier = pendingEnhanced ? pendingEnhanced : pendingReconfigure;
            if (identifier && msg->transmissionId == identifier && !enhancedTimer->isScheduled())
                scheduleAfter(1, enhancedTimer);
        }
        else if (msg->type == M::EVENT_END) {
            queueFull = false;
            pumpFragments();
            eventEnd(msg->event);
        }
        else if (msg->type == M::CLOSED) {
            cancelEvent(setupDecision);
            deferredSetup.clear();
            cancelEvent(enhancedTimer);
            cancelEvent(requestTimer);
            cancelEvent(indicationTimer);
            if (!partial.empty())
                EV_INFO << "BLE discard partial=" << partial.size() << endl;
            creditChannels.clear();
            outgoingFragments.clear();
            awaitingAdmission = queueFull = false;
            if (networkProfile) send(new M(M::NETWORK_CLOSED), "networkOut");
            configuration = 0;
            partial.clear();
            queuedIndication.reset();
            handle = 0;
            if (par("reconnect").boolValue() && connections == 1)
                start();
        }
    }
}

void BleHost::finish()
{
    recordScalar("reports", reports);
    recordScalar("names", names);
    if (reports)
        recordScalar("firstAddress", firstAddress.dbl());
    if (names)
        recordScalar("firstName", firstName.dbl());
    recordScalar("samples", samples);
    recordScalar("transactionFailures", failures);
    recordScalar("connections", connections);
    if (enhanced) {
        recordScalar("admissionDeferrals", admissionDeferrals);
        recordScalar("pendingResponses", pendingResponses);
        recordScalar("enhancedTimeouts", enhancedTimeouts);
        recordScalar("enhancedOpened", enhancedOpened);
        recordScalar("enhancedRefused", enhancedRefused);
        recordScalar("reconfigured", reconfigured);
        recordScalar("reconfigureFailed", reconfigureFailed);
    }
    if (creditProfile)
        recordScalar("creditSduReceived", creditSdus);
    if (ipv6Profile)
        recordScalar("ipv6Datagrams", ipv6Datagrams);
}

} // namespace inet::ble
