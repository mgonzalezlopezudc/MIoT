// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/applications/ble/BleHost.h"

#include <memory>
#include <sstream>

namespace inet::ble {

using namespace omnetpp;

Define_Module(BleHost);

BleHost::~BleHost()
{
    cancelAndDelete(requestTimer);
    cancelAndDelete(indicationTimer);
}

void BleHost::initialize()
{
    requestTimer = new cMessage("ATT request timeout");
    indicationTimer = new cMessage("ATT indication timeout");
    localMtu = par("localMtu");
    if (localMtu < 23 || localMtu > 64 || par("sampleSize").intValue() < 1 || par("sampleSize").intValue() > 512)
        throw cRuntimeError("Unsupported ATT MTU or sample size");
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
        auto fragment = new M(M::SEND, handle, parseHex(token.substr(2)));
        fragment->llid = std::stoi(token.substr(0, 1));
        send(fragment, "controllerOut");
    }
    if (subscriber) {
        if (localMtu > 23)
            request(MTU, {2, uint8_t(localMtu), 0});
        else
            startSubscription();
    }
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
    if (msg->type == M::COMPLETE) {
        if (!msg->success)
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
        else if (msg->type == M::EVENT_END)
            eventEnd(msg->event);
        else if (msg->type == M::CLOSED) {
            cancelEvent(requestTimer);
            cancelEvent(indicationTimer);
            if (!partial.empty())
                EV_INFO << "BLE discard partial=" << partial.size() << endl;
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
}

} // namespace inet::ble
