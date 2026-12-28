// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.showcases.applications.fireworks;

import inet.networks.base.WiredNetworkBase;
import inet.node.inet.StandardHost;
import inet.node.ethernet.EthernetSwitch;
import inet.node.ethernet.EthernetLink;
import inet.common.scenario.ScenarioManager;

// The same switched network and link order as the MQTT example.
network FireworksNetwork extends WiredNetworkBase
{
    parameters:
        visualizer.typename = default("");
        @display("bgb=1100,480,#F8FBFC");
        @figure[divider](type=line; points=195,35,195,450; lineColor=#BCD0DB; lineWidth=1; zoomLineWidth=true; zIndex=-1);
        @figure[setup](type=text; pos=100,53; anchor=c; text="Network setup"; color=#456478; font=Arial,10,bold; zIndex=-1);
        @figure[sky](type=rectangle; pos=230,50; size=835,370; cornerRadius=20; fillColor=#EEF4FA; lineColor=#D4E1ED; zIndex=-2);
        @figure[sendCard](type=rectangle; pos=255,158; size=195,170; cornerRadius=15; fillColor=#E6F3EE; lineColor=#C7E4D9; zIndex=-1);
        @figure[sendTitle](type=text; pos=352,182; anchor=c; text="CHOREOGRAPHER"; color=#277060; font=Arial,10,bold; zIndex=-1);
        @figure[sendRole](type=text; pos=352,305; anchor=c; text="Publishes numbered cues"; color=#456478; font=Arial,9; zIndex=-1);
        @figure[brokerCard](type=rectangle; pos=542,75; size=200,145; cornerRadius=15; fillColor=#E6EFF9; lineColor=#CFDEEF; zIndex=-1);
        @figure[brokerTitle](type=text; pos=642,98; anchor=c; text="MQTT BROKER"; color=#3D628E; font=Arial,10,bold; zIndex=-1);
        @figure[lightsCard](type=rectangle; pos=834,158; size=200,170; cornerRadius=15; fillColor=#FBF0DD; lineColor=#EEDDC3; zIndex=-1);
        @figure[lightsTitle](type=text; pos=934,182; anchor=c; text="HARBOUR LIGHTS"; color=#945F23; font=Arial,10,bold; zIndex=-1);
        @figure[lightsRole](type=text; pos=934,305; anchor=c; text="Receives the cue stream"; color=#456478; font=Arial,9; zIndex=-1);
        @figure[networkRole](type=text; pos=642,382; anchor=c; text="Switched Ethernet"; color=#456478; font=Arial,9; zIndex=-1);
    submodules:
        publisher: StandardHost { @display("p=352,245;i=miot/display"); }
        subscriber: StandardHost { @display("p=934,245;i=miot/bulb"); }
        broker: StandardHost { @display("p=642,151;i=miot/broker"); }
        switch: EthernetSwitch { @display("p=642,310;i=miot/switch"); }
        scenarioManager: ScenarioManager { @display("p=100,330;i=block/control;is=s"); }
    connections:
        publisher.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
        subscriber.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
        broker.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
}
