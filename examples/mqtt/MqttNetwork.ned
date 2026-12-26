// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.examples.mqtt;
import inet.networks.base.WiredNetworkBase;
import inet.node.inet.StandardHost;
import inet.node.ethernet.EthernetSwitch;
import inet.node.ethernet.EthernetLink;
import inet.common.scenario.ScenarioManager;

// Publisher and subscriber use independent TCP connections to one broker.
network MqttNetwork extends WiredNetworkBase
{
    parameters:
        visualizer.typename = default("");
        @display("bgb=860,465,#F8FBFC");
        @figure[divider](type=line; points=207,35,207,440; lineColor=#BCD0DB; lineWidth=1; zoomLineWidth=true; lineStyle=solid; zIndex=-1);
        @figure[setup](type=text; pos=100,53; anchor=c; text="Network setup"; color=#456478; font=Arial,10,bold; zIndex=-1);
        @figure[clients](type=rectangle; pos=250,53; size=206,357; cornerRadius=14; fillColor=#E6F3EE; lineColor=#C7E4D9; zIndex=-1);
        @figure[clientTitle](type=text; pos=353,82; anchor=c; text="MQTT clients"; color=#277060; font=Arial,10,bold; zIndex=-1);
        @figure[service](type=rectangle; pos=648,128; size=172,205; cornerRadius=14; fillColor=#E6EFF9; lineColor=#CFDEEF; zIndex=-1);
        @figure[serviceTitle](type=text; pos=734,157; anchor=c; text="Topic routing"; color=#3D628E; font=Arial,10,bold; zIndex=-1);
    submodules:
        publisher: StandardHost { @display("p=353,159;i=miot/temperature"); }
        subscriber: StandardHost { @display("p=353,324;i=miot/display"); }
        broker: StandardHost { @display("p=734,241;i=miot/broker"); }
        switch: EthernetSwitch { @display("p=550,241;i=miot/switch"); }
        scenarioManager: ScenarioManager { @display("p=100,300;i=block/control;is=s"); }
    connections:
        publisher.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
        subscriber.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
        broker.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
}
