// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __MIOT_OPERATIONEPENERGYCONSUMER_H
#define __MIOT_OPERATIONEPENERGYCONSUMER_H

#include "inet/common/SimpleModule.h"
#include "inet/power/contract/IEpEnergyConsumer.h"
#include "inet/power/contract/IEpEnergySource.h"

namespace inet::power {

// One physical component: overlapping operations share its active power.
class OperationEpEnergyConsumer : public inet::SimpleModule, public inet::power::IEpEnergyConsumer, public omnetpp::cListener
{
  protected:
    inet::power::IEpEnergySource *energySource = nullptr;
    inet::units::values::W idlePower = inet::units::values::W(0), activePower = inet::units::values::W(0), consumption = inet::units::values::W(0);
    cMessage *end = nullptr;
    omnetpp::simtime_t duration;
    virtual int numInitStages() const override { return inet::NUM_INIT_STAGES; }
    virtual void initialize(int stage) override;
    virtual void handleMessage(omnetpp::cMessage *message) override;
    virtual void receiveSignal(omnetpp::cComponent *source, omnetpp::simsignal_t signal, omnetpp::cObject *value, omnetpp::cObject *details) override;
    void updatePower(bool active);
  public:
    virtual ~OperationEpEnergyConsumer();
    virtual inet::power::IEnergySource *getEnergySource() const override { return energySource; }
    virtual inet::units::values::W getPowerConsumption() const override { return consumption; }
};
}
#endif
