// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.showcases.applications.stadium;

import inet.networks.base.WiredNetworkBase;
import inet.node.ethernet.EthernetLink;
import inet.node.ethernet.EthernetSwitch;
import inet.node.inet.StandardHost;

// The wristbands in each seating sector have similar one-way link delays.
network Stadium extends WiredNetworkBase
{
    parameters:
        int numWristbands = default(24);
        visualizer.typename = default("");
    submodules:
        control: StandardHost { @display("p=295,90"); }
        broker: StandardHost { @display("p=710,90"); }
        switch: EthernetSwitch { @display("p=500,190"); }
        wristband[numWristbands]: StandardHost { @display("p=235,310,matrix,6,115,85;i=miot/bulb"); }
    connections:
        control.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
        broker.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
        for i=0..numWristbands-1 {
            wristband[i].ethg++ <--> EthernetLink {
                datarate = 100Mbps;
                delay = (4 + 12 * int(i / 4) + 2 * (i % 4)) * 1ms;
            } <--> switch.ethg++;
        }
}
