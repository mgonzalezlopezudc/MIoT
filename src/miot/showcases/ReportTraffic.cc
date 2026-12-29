// SPDX-License-Identifier: LGPL-3.0-or-later
#include <omnetpp.h>

namespace inet {
using namespace omnetpp;

class ReportSource : public cSimpleModule
{
    cMessage *timer = nullptr;
    int sent = 0;
  protected:
    void initialize() override {
        if (par("payloadBytes").intValue() <= 0 || par("reports").intValue() <= 0 ||
            par("interval").doubleValue() <= 0 || par("startTime").doubleValue() < 0)
            throw cRuntimeError("Invalid report traffic");
        scheduleAt(par("startTime"), timer = new cMessage("sample"));
    }
    void handleMessage(cMessage *) override {
        auto packet = new cPacket("report");
        packet->setByteLength(par("payloadBytes").intValue());
        send(packet, "out");
        if (++sent < par("reports").intValue())
            scheduleAfter(par("interval"), timer);
    }
    ~ReportSource() override { cancelAndDelete(timer); }
};
Define_Module(ReportSource);

class ReportCollector : public cSimpleModule
{
    int delivered = 0;
    simsignal_t delay;
  protected:
    void initialize() override { delay = registerSignal("reportDelay"); }
    void handleMessage(cMessage *msg) override {
        ++delivered;
        emit(delay, simTime() - msg->getCreationTime());
        delete msg;
    }
    void finish() override { recordScalar("delivered", delivered); }
};
Define_Module(ReportCollector);
} // namespace inet
