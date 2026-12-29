// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.examples.access;

import miot.linklayer.halow.HalowRaw;
import miot.linklayer.cellular.CellularAccess;
import miot.showcases.ReportSource;
import miot.showcases.ReportCollector;

network HalowUplink
{
    parameters:
        int numDevices = default(16);
    submodules:
        sensor[numDevices]: ReportSource;
        access: HalowRaw;
        collector: ReportCollector;
    connections:
        for i=0..numDevices-1 {
            sensor[i].out --> access.in++;
        }
        access.out --> collector.in;
}

network CellularUplink
{
    parameters:
        int numDevices = default(16);
    submodules:
        sensor[numDevices]: ReportSource;
        access: CellularAccess;
        collector: ReportCollector;
    connections:
        for i=0..numDevices-1 {
            sensor[i].out --> access.in++;
        }
        access.out --> collector.in;
}
