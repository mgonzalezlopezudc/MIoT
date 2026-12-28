// SPDX-License-Identifier: LGPL-3.0-or-later
#include "miot/power/OperationEpEnergyConsumer.h"
#include <cmath>

namespace inet::power {
using inet::units::values::W;
Define_Module(OperationEpEnergyConsumer);

OperationEpEnergyConsumer::~OperationEpEnergyConsumer()
{
    unsubscribeAll();
    cancelAndDelete(end);
}

void OperationEpEnergyConsumer::initialize(int stage)
{
    if (stage == INITSTAGE_LOCAL) {
        energySource = dynamic_cast<power::IEpEnergySource *>(getModuleByPath(par("energySourceModule")));
        auto observed = getModuleByPath(par("observedModule"));
        if (!energySource || !observed)
            throw cRuntimeError("Energy source or observed module not found");
        idlePower = W(par("idlePower").doubleValue());
        activePower = W(par("activePower").doubleValue());
        duration = par("operationDuration");
        if (!std::isfinite(idlePower.get()) || !std::isfinite(activePower.get()) || idlePower.get() < 0 || activePower.get() < idlePower.get() || duration <= SIMTIME_ZERO)
            throw cRuntimeError("Expected finite 0 <= idlePower <= activePower and positive operationDuration");
        end = new cMessage("operationEnd");
        observed->subscribe(par("observedSignal").stringValue(), this);
        updatePower(false);
    }
    else if (stage == INITSTAGE_POWER)
        energySource->addEnergyConsumer(this);
}

void OperationEpEnergyConsumer::updatePower(bool active)
{
    consumption = active ? activePower : idlePower;
    emit(power::IEpEnergyConsumer::powerConsumptionChangedSignal, consumption.get());
}

void OperationEpEnergyConsumer::receiveSignal(cComponent *, simsignal_t, cObject *, cObject *)
{
    Enter_Method_Silent();
    // All operations on this consumer last the same duration. The latest
    // start therefore determines the end of their union.
    if (!end->isScheduled())
        updatePower(true);
    rescheduleAfter(duration, end);
}

void OperationEpEnergyConsumer::handleMessage(cMessage *message)
{
    if (message != end)
        throw cRuntimeError("Unexpected message");
    updatePower(false);
}

} // namespace inet::power
