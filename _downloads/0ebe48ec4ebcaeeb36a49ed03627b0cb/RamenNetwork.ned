// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.showcases.applications.ramen;

import inet.networks.base.WiredNetworkBase;
import inet.node.inet.StandardHost;
import inet.node.ethernet.EthernetSwitch;
import inet.node.ethernet.EthernetLink;

// One order terminal, a broker and two independent cooking-station clients.
network RamenNetwork extends WiredNetworkBase
{
    parameters:
        visualizer.typename = default("");
        @display("bgb=1000,460,#F8FBFC");
        @figure[title](type=text; pos=500,35; anchor=c; text="The midnight ramen counter"; color=#234658; font=Arial,15,bold);
        @figure[stations](type=rectangle; pos=735,60; size=215,365; cornerRadius=18; fillColor=#FFF0DE; lineColor=#F0D8B3; zIndex=-1);
        @figure[terminalRole](type=text; pos=310,285; anchor=c; text="Order terminal"; color=#456478; font=Arial,11,bold);
        @figure[stationOneRole](type=text; pos=845,192; anchor=c; text="Cooking station 1"; color=#784528; font=Arial,11,bold);
        @figure[stationTwoRole](type=text; pos=845,372; anchor=c; text="Cooking station 2"; color=#784528; font=Arial,11,bold);
    submodules:
        terminal: StandardHost { @display("p=310,220;i=miot/display"); }
        broker: StandardHost { @display("p=550,350;i=miot/broker"); }
        station[2]: StandardHost { @display("p=845,132,col,180;i=miot/motor"); }
        switch: EthernetSwitch { @display("p=550,220;i=miot/switch"); }
    connections:
        terminal.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
        broker.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
        for i=0..1 {
            station[i].ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
        }
}
