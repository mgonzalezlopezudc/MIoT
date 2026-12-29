// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.power;

import inet.applications.contract.IApp;

// Synthetic independent component load driven by packet events. Concurrent
// operations on this component contribute one active interval, not a sum.
simple OperationEpEnergyConsumer like IApp
{
    parameters:
        string energySourceModule = default("^.energyStorage");
        string observedModule = default("^.app[0]");
        string observedSignal;
        double idlePower @unit(W) = default(0W);
        double activePower @unit(W);
        double operationDuration @unit(s);
        @class(power::OperationEpEnergyConsumer);
        @signal[powerConsumptionChanged](type=double);
        @statistic[powerConsumption](source=powerConsumptionChanged; record=vector; interpolationmode=sample-hold; unit=W);
        @display("i=block/cogwheel");
    gates:
        input socketIn;
        output socketOut;
}
