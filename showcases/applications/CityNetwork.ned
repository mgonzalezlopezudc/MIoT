// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.showcases.applications;

import inet.networks.base.WiredNetworkBase;
import inet.node.inet.StandardHost;
import inet.node.ethernet.EthernetSwitch;
import inet.node.ethernet.EthernetLink;
import inet.common.scenario.ScenarioManager;

// The parking sensors and the streetlights use this switched MQTT network.
network CityNetwork extends WiredNetworkBase
{
    parameters:
        visualizer.typename = default("");
        int numPublishers = default(3);
        string publisherIcon = default("miot/motion");
        double publisherSpacing = default(756 / max(1, numPublishers - 1));
        @display("bgb=1150,480,#F8FBFC");
        @figure[divider](type=line; points=207,35,207,455; lineColor=#BCD0DB; lineWidth=1; zoomLineWidth=true; lineStyle=solid; zIndex=-1);
        @figure[setup](type=text; pos=100,53; anchor=c; text="Network setup"; color=#456478; font=Arial,10,bold; zIndex=-1);
        @figure[street](type=rectangle; pos=242,45; size=872,135; cornerRadius=19; fillColor=#E3EBF0; lineColor=#CEDDE5; zIndex=-1);
        @figure[lane](type=line; points=258,78,1098,78; lineColor=#FFFFFF; lineWidth=3; zoomLineWidth=true; lineStyle=dashed; zIndex=-1);
        @figure[services](type=rectangle; pos=372,325; size=612,118; cornerRadius=14; fillColor=#E6F3EE; lineColor=#C7E4D9; zIndex=-1);
    submodules:
        publisher[numPublishers]: StandardHost { @display("p=300,119,row,$publisherSpacing;i=$publisherIcon"); }
        subscriber: StandardHost { @display("p=881,373;i=miot/display"); }
        broker: StandardHost { @display("p=475,373;i=miot/broker"); }
        switch: EthernetSwitch { @display("p=678,244;i=miot/switch"); }
        scenarioManager: ScenarioManager { @display("p=100,300;i=block/control;is=s"); }
    connections:
        for i=0..numPublishers-1 {
            publisher[i].ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
        }
        subscriber.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
        broker.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
}
