// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/applications/ble/BleHost.h"

namespace inet::ble {

using namespace omnetpp;

void BleHost::sendAtt(const Bytes& pdu)
{
    if (blocked)
        return;
    if (pdu.empty() || pdu.size() > size_t(mtu))
        throw cRuntimeError("ATT PDU exceeds negotiated MTU");
    EV_INFO << "BLE att-tx handle=" << handle << " bytes=" << hex(pdu) << endl;
    Bytes frame;
    append(frame, pdu.size(), 2);
    append(frame, 4, 2);
    frame.insert(frame.end(), pdu.begin(), pdu.end());
    for (size_t i = 0; i < frame.size(); i += 27) {
        Bytes part(frame.begin() + i, frame.begin() + std::min(frame.size(), i + 27));
        auto msg = new M(M::SEND, handle, part);
        msg->llid = i ? 1 : 2;
        send(msg, "controllerOut");
    }
}

void BleHost::fragment(const M& msg)
{
    if (blocked)
        return;
    if (msg.llid == 2) {
        if (!partial.empty())
            EV_INFO << "BLE truncated size=" << partial.size() << endl;
        partial.clear();
        if (msg.bytes.size() < 4 || read(msg.bytes, 2, 2) != 4 ||
                !read(msg.bytes, 0, 2) || read(msg.bytes, 0, 2) > unsigned(mtu)) {
            EV_INFO << "BLE invalid-header" << endl;
            return;
        }
    }
    else if (msg.llid != 1 || partial.empty()) {
        EV_INFO << "BLE unexpected-continuation" << endl;
        return;
    }
    partial.insert(partial.end(), msg.bytes.begin(), msg.bytes.end());
    auto expected = read(partial, 0, 2) + 4;
    if (partial.size() >= expected) {
        if (partial.size() == expected)
            att(Bytes(partial.begin() + 4, partial.end()));
        else
            EV_INFO << "BLE overflow" << endl;
        partial.clear();
    }
}

void BleHost::request(Step state, Bytes pdu)
{
    if (blocked || outstanding) {
        EV_INFO << "BLE request-refused reason=" << (blocked ? "timeout" : "pending") << endl;
        return;
    }
    step = state;
    outstanding = pdu[0];
    sendAtt(pdu);
    scheduleAfter(30, requestTimer);
}

void BleHost::att(const Bytes& pdu)
{
    EV_INFO << "BLE att-rx handle=" << handle << " bytes=" << hex(pdu) << endl;
    if (sensor && pdu == Bytes{0x1e} && indicationTimer->isScheduled()) {
        cancelEvent(indicationTimer);
        if (queuedIndication) {
            auto next = std::move(*queuedIndication);
            queuedIndication.reset();
            indicate(next);
        }
    }
    else if (sensor && !par("withholdResponse").boolValue())
        serve(pdu);
    else if (subscriber && (pdu[0] == 0x1b || pdu[0] == 0x1d)) {
        if (pdu.size() >= 3 && characteristic && int(read(pdu, 1, 2)) == characteristic) {
            samples++;
            Bytes data(pdu.begin() + 3, pdu.end());
            EV_INFO << "BLE sample=" << hex(data) << endl;
            measurementReceived(data);
            if (pdu[0] == 0x1d)
                confirm = samples == 1 ? 2 : 0;
            if (par("reconnect").boolValue() && connections == 1 && step == SUBSCRIBED)
                request(DISABLE, {0x12, uint8_t(descriptor), 0, 0, 0});
        }
    }
    else if (subscriber && outstanding && (pdu[0] == outstanding + 1 ||
            (pdu.size() == 5 && pdu[0] == 1 && pdu[1] == outstanding))) {
        cancelEvent(requestTimer);
        outstanding = 0;
        response(pdu);
    }
}

} // namespace inet::ble
