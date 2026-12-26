// SPDX-License-Identifier: LGPL-3.0-or-later
#pragma once

#include <optional>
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
