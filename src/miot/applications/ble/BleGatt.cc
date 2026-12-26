// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/applications/ble/BleHost.h"
#include <algorithm>

namespace inet::ble {

using namespace omnetpp;

// A primary service, characteristic declaration, sensor value and CCCD.
// Both custom UUIDs are transmitted least significant octet first.
static const Bytes serviceUuid = parseHex("d614c53a742046bf8c7ce510010074a1");
static const Bytes sensorUuid = parseHex("d614c53a742046bf8c7ce510020074a1");

void BleHost::serve(const Bytes& pdu)
{
    int op = pdu[0];
    int attribute = pdu.size() >= 3 ? read(pdu, 1, 2) : 0;
    auto error = [&](uint8_t code) {
        sendAtt({1, pdu[0], uint8_t(attribute), uint8_t(attribute >> 8), code});
    };
    if (op == 2 && pdu.size() == 3 && !exchanged) {
        sendAtt({3, uint8_t(localMtu), 0});
        mtu = std::clamp(int(read(pdu, 1, 2)), 23, localMtu);
        exchanged = true;
        return;
    }
    if (!attribute || attribute > 4)
        return error(1);
    Bytes declaration = {0x32, 3, 0};
    declaration.insert(declaration.end(), sensorUuid.begin(), sensorUuid.end());
    if (op == 0x10 || op == 8 || op == 4) {
        if (pdu.size() != (op == 4 ? 5 : 7))
            return error(4);
        int end = read(pdu, 3, 2);
        if (end < attribute)
            return error(1);
        Bytes reply;
        if (op == 0x10 && read(pdu, 5, 2) == 0x2800 && attribute == 1) {
            reply = {0x11, 20, 1, 0, 4, 0};
            reply.insert(reply.end(), serviceUuid.begin(), serviceUuid.end());
        }
        else if (op == 8 && read(pdu, 5, 2) == 0x2803 && attribute <= 2 && end >= 2) {
            reply = {9, 21, 2, 0};
            reply.insert(reply.end(), declaration.begin(), declaration.end());
        }
        else if (op == 4 && attribute == 4)
            reply = {5, 1, 4, 0, 2, 0x29};
        else
            return error(0x0a);
        sendAtt(reply);
    }
    else if (op == 0x0a && pdu.size() == 3) {
        Bytes data = attribute == 1 ? serviceUuid : attribute == 2 ? declaration :
                attribute == 3 ? value : Bytes{uint8_t(configuration), 0};
        data.resize(std::min(data.size(), size_t(mtu - 1)));
        data.insert(data.begin(), 0x0b);
        sendAtt(data);
    }
    else if (op == 0x12) {
        if (attribute != 4)
            return error(3);
        if (pdu.size() != 5)
            return error(0x0d);
        if (read(pdu, 3, 2) > 2)
            return error(0x13);
        configuration = pdu[3];
        sendAtt({0x13});
        EV_INFO << "BLE cccd=" << configuration << endl;
        if (par("runExampleActions").boolValue() && configuration && value.front() == 0)
            nextSample = 2; // drain the Write Response and its acknowledgment
    }
    else
        error(6);
}

void BleHost::response(const Bytes& pdu)
{
    // Discover the four entries before using any application handle.
    auto readValue = [&](Step next, int id) { request(next, {0x0a, uint8_t(id), uint8_t(id >> 8)}); };
    auto writeConfig = [&](Step next, uint8_t mode) { request(next, {0x12, uint8_t(descriptor), 0, mode, 0}); };
    switch (step) {
        case MTU:
            if (pdu.size() == 3 && pdu[0] == 3) {
                mtu = std::clamp(int(read(pdu, 1, 2)), 23, localMtu);
                startSubscription();
            }
            break;
        case SERVICE:
            if (pdu.size() == 22 && pdu[1] == 20 && std::equal(serviceUuid.begin(), serviceUuid.end(), pdu.begin() + 6)) {
                service = read(pdu, 2, 2);
                last = read(pdu, 4, 2);
                request(CHARACTERISTIC, {8, uint8_t(service), 0, uint8_t(last), 0, 3, 0x28});
            }
            break;
        case CHARACTERISTIC:
            if (pdu.size() == 23 && pdu[1] == 21 && pdu[4] == 0x32 &&
                    std::equal(sensorUuid.begin(), sensorUuid.end(), pdu.begin() + 7)) {
                characteristic = read(pdu, 5, 2);
                request(DESCRIPTOR, {4, uint8_t(characteristic + 1), 0, uint8_t(last), 0});
            }
            break;
        case DESCRIPTOR:
            if (pdu.size() == 6 && pdu[1] == 1 && read(pdu, 4, 2) == 0x2902) {
                descriptor = read(pdu, 2, 2);
                if (!par("runExampleActions").boolValue())
                    writeConfig(SUBSCRIBE, par("indications").boolValue() ? 2 : 1);
                else if (connections == 1)
                    readValue(ABSENT, 0xffff);
                else
                    readValue(CHECK_DISABLED, descriptor);
            }
            break;
        case ABSENT:
            if (pdu == Bytes{1, 0x0a, 255, 255, 1})
                request(READ_ONLY, {0x12, uint8_t(characteristic), 0, 0xff});
            break;
        case READ_ONLY:
            if (pdu == Bytes{1, 0x12, uint8_t(characteristic), 0, 3})
                readValue(VERIFY, characteristic);
            break;
        case VERIFY:
            if (pdu == Bytes{0x0b, 0})
                writeConfig(SUBSCRIBE, par("indications").boolValue() ? 2 : 1);
            break;
        case SUBSCRIBE:
            if (pdu == Bytes{0x13})
                step = SUBSCRIBED;
            break;
        case DISABLE:
            if (pdu == Bytes{0x13})
                readValue(CHECK_DISABLED, descriptor);
            break;
        case CHECK_DISABLED:
            if (pdu == Bytes{0x0b, 0, 0})
                readValue(READ_CHANGED, characteristic);
            break;
        case READ_CHANGED:
            if (pdu.size() > 1 && pdu[0] == 0x0b && pdu[1] == connections + 1) {
                silent = 10;
                step = SILENT;
            }
            break;
        case ENABLE:
            if (pdu == Bytes{0x13})
                readValue(CHECK_ENABLED, descriptor);
            break;
        case CHECK_ENABLED:
            if (pdu == Bytes{0x0b, 1, 0}) {
                step = DISCONNECTING;
                send(new M(M::DISCONNECT, handle), "controllerOut");
            }
            break;
        default: break;
    }
}

void BleHost::indicate(const Bytes& pdu)
{
    if (indicationTimer->isScheduled()) {
        queuedIndication = pdu;
        EV_INFO << "BLE queued-indication" << endl;
    }
    else {
        sendAtt(pdu);
        scheduleAfter(30, indicationTimer);
    }
}

void BleHost::publish(int number)
{
    Bytes data(par("sampleSize").intValue());
    for (size_t i = 0; i < data.size(); i++)
        data[i] = number + i;
    updateMeasurement(data);
}

void BleHost::updateMeasurement(const Bytes& data)
{
    if (data.empty() || data.size() > 512)
        throw cRuntimeError("Invalid sensor value length");
    value = data;
    EV_INFO << "BLE updated=" << hex(value) << " cccd=" << configuration << endl;
    if (configuration && !blocked) {
        Bytes pdu = {uint8_t(configuration == 1 ? 0x1b : 0x1d), 3, 0};
        pdu.insert(pdu.end(), value.begin(), value.begin() + std::min(value.size(), size_t(mtu - 3)));
        if (configuration == 1)
            sendAtt(pdu);
        else
            indicate(pdu);
    }
}

void BleHost::eventEnd(int event)
{
    if (event == par("disconnectEvent").intValue())
        send(new M(M::DISCONNECT, handle), "controllerOut");
    if (subscriber && event == par("readEvent").intValue())
        request(VERIFY, {0x0a, 3, 0});
    if (blocked)
        return;
    // A scheduled measurement changes the value even with no subscriber.
    // Descriptor reads and writes never produce a measurement themselves.
    if (sensor && event == par(connections == 1 ? "updateEvent" : "reconnectUpdateEvent").intValue())
        publish(value.front() + 1);
    if (nextSample >= 0 && nextSample-- == 0) {
        publish(1);
        if (configuration == 2)
            publish(2);
    }
    if (confirm >= 0 && confirm-- == 0)
        sendAtt({0x1e});
    if (silent >= 0 && silent-- == 0) {
        EV_INFO << "BLE silent-window-ended event=" << event << endl;
        if (connections == 1)
            request(ENABLE, {0x12, uint8_t(descriptor), 0, 1, 0});
    }
}

} // namespace inet::ble
