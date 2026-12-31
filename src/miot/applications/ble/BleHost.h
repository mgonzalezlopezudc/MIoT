// SPDX-License-Identifier: LGPL-3.0-or-later
#pragma once

#include <optional>
#include <map>
#include <deque>
#include "miot/linklayer/ble/BleInterface.h"

namespace inet::ble {

class BleHost : public omnetpp::cSimpleModule
{
  private:
    using M = BleMessage;
    enum Step { START, MTU, SERVICE, CHARACTERISTIC, DESCRIPTOR, ABSENT, READ_ONLY, VERIFY,
                SUBSCRIBE, SUBSCRIBED, DISABLE, CHECK_DISABLED, READ_CHANGED, SILENT,
                ENABLE, CHECK_ENABLED, DISCONNECTING };
    Step step = START;
    int handle = 0, connections = 0;
    int reports = 0, names = 0, samples = 0, failures = 0;
    omnetpp::simtime_t firstAddress, firstName;
    omnetpp::cMessage *requestTimer = nullptr, *indicationTimer = nullptr;
    bool sensor = false, subscriber = false, blocked = false, exchanged = false;
    int localMtu = 23, mtu = 23, outstanding = 0;
    int configuration = 0, nextSample = -1, confirm = -1, silent = -1;
    int service = 0, last = 0, characteristic = 0, descriptor = 0;
    Bytes value = {0}, partial;
    bool creditProfile = false, ipv6Profile = false, networkProfile = false;
    int ipv6Datagrams = 0, creditSdus = 0;
    int enhancedOpened = 0, enhancedRefused = 0, reconfigured = 0, reconfigureFailed = 0;
    int pendingEnhanced = 0, pendingReconfigure = 0;
    // Bundled channel setup and reconfiguration run serially.
    omnetpp::cMessage *enhancedTimer = nullptr;
    omnetpp::cMessage *setupDecision = nullptr;
    Bytes deferredSetup;
    int enhancedTimeouts = 0, pendingResponses = 0;
    bool extendedWait = false;
    bool enhanced = false;
    bool awaitingAdmission = false, queueFull = false;
    int admissionDeferrals = 0;
    struct OutgoingFragment {
        int llid;
        Bytes bytes;
        int transmissionId;
    };
    std::deque<OutgoingFragment> outgoingFragments;
    void submitFragment(int llid, const Bytes& part, int transmissionId = 0);
    void pumpFragments();
    struct CreditChannel {
        int localCid = 0, peerCid = 0, peerMps = 0, peerMtu = 0, receiveMps = 23;
        int txCredits = 0, rxCredits = 0, expectedSdu = -1;
        int requestId = 0;
        bool open = false, disconnecting = false;
        bool enhanced = false, reconfiguring = false;
        size_t txOffset = 0;
        Bytes tx, rx;
        std::deque<Bytes> queued;
    };
    std::map<int, CreditChannel> creditChannels;
    void sendL2cap(int cid, const Bytes& pdu, int transmissionId = 0);
    void enhancedSignal(const Bytes& pdu, bool deferred = false);
    void disconnectCredit(CreditChannel& channel);
    void creditSignal(const Bytes& pdu);
    void creditData(int cid, const Bytes& pdu);
    void creditPump(CreditChannel& channel);
    void networkReady();
    Bytes encodeIpv6Udp();
    void receiveIpv6Udp(const Bytes& data);
    std::optional<Bytes> queuedIndication;
    void start();
    void connected();
    void startSubscription();
    void report(const Bytes& data);
    void eventEnd(int event);
    void sendAtt(const Bytes& pdu);
    void fragment(const M& message);
    void att(const Bytes& pdu);
    void request(Step state, Bytes pdu);
    void response(const Bytes& pdu);
    void serve(const Bytes& pdu);
    void publish(int number);
    void indicate(const Bytes& pdu);
  protected:
    // Subclasses may supply live sensor data and consume decoded peer values.
    void updateMeasurement(const Bytes& data);
    virtual void measurementReceived(const Bytes& data) {}
    virtual void nameReceived(uint64_t address, const std::string& name) {}
    void initialize() override;
    void handleMessage(omnetpp::cMessage *message) override;
    void finish() override;
  public:
    ~BleHost() override;
};

} // namespace inet::ble
