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
        @display("bgb=870,590,#F8FBFC");
        @figure[reports](type=rectangle; pos=25,24; size=580,542; cornerRadius=16; fillColor=#E5F3EE; lineColor=#C6E3D8; zIndex=-2);
        @figure[uplink](type=rectangle; pos=655,215; size=170,160; cornerRadius=16; fillColor=#E6F0F8; lineColor=#CBDDEB; zIndex=-2);
    submodules:
        // Leave an opening in the ring for the collector link.
        sensor[numDevices]: ReportSource {
            @display("p=${315 - 230 * cos(5.5 * ((index + 0.5) / parent.numDevices - 0.5))},${285 + 225 * sin(5.5 * ((index + 0.5) / parent.numDevices - 0.5))};i=miot/radio;is=s");
        }
        access: HalowRaw { @display("p=315,285;i=miot/gateway"); }
        collector: ReportCollector { @display("p=740,285;i=miot/broker"); }
    connections:
        for i=0..numDevices-1 {
            sensor[i].out --> { @display("ls=#87A5B5"); } --> access.in++;
        }
        access.out --> collector.in;
}

network CellularUplink
{
    parameters:
        int numDevices = default(16);
        @display("bgb=870,590,#F8FBFC");
        @figure[reports](type=rectangle; pos=25,24; size=580,542; cornerRadius=16; fillColor=#E5F3EE; lineColor=#C6E3D8; zIndex=-2);
        @figure[uplink](type=rectangle; pos=655,215; size=170,160; cornerRadius=16; fillColor=#E6F0F8; lineColor=#CBDDEB; zIndex=-2);
    submodules:
        // Leave an opening in the ring for the collector link.
        sensor[numDevices]: ReportSource {
            @display("p=${315 - 230 * cos(5.5 * ((index + 0.5) / parent.numDevices - 0.5))},${285 + 225 * sin(5.5 * ((index + 0.5) / parent.numDevices - 0.5))};i=miot/radio;is=s");
        }
        access: CellularAccess { @display("p=315,285;i=miot/gateway"); }
        collector: ReportCollector { @display("p=740,285;i=miot/broker"); }
    connections:
        for i=0..numDevices-1 {
            sensor[i].out --> { @display("ls=#87A5B5"); } --> access.in++;
        }
        access.out --> collector.in;
}
