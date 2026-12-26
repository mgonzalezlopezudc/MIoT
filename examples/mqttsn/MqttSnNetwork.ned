// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.examples.mqttsn;
import inet.networks.base.WiredNetworkBase;
import inet.node.inet.StandardHost;
import inet.node.ethernet.EthernetSwitch;
import inet.node.ethernet.EthernetLink;
import inet.common.scenario.ScenarioManager;

network MqttSnNetwork extends WiredNetworkBase
{
    parameters:
        visualizer.typename = default("");
        @display("bgb=870,465,#F8FBFC");
        @figure[divider](type=line; points=207,35,207,440; lineColor=#BCD0DB; lineWidth=1; zoomLineWidth=true; lineStyle=solid; zIndex=-1);
        @figure[setup](type=text; pos=100,53; anchor=c; text="Network setup"; color=#456478; font=Arial,10,bold; zIndex=-1);
        @figure[edge](type=rectangle; pos=250,50; size=203,366; cornerRadius=14; fillColor=#E6F3EE; lineColor=#C7E4D9; zIndex=-1);
        @figure[edgeTitle](type=text; pos=352,78; anchor=c; text="MQTT-SN"; color=#277060; font=Arial,10,bold; zIndex=-1);
        @figure[service](type=rectangle; pos=632,50; size=198,366; cornerRadius=14; fillColor=#E6EFF9; lineColor=#CFDEEF; zIndex=-1);
        @figure[serviceTitle](type=text; pos=731,78; anchor=c; text="MQTT"; color=#3D628E; font=Arial,10,bold; zIndex=-1);
    submodules:
        sensor: StandardHost { @display("p=352,154;i=miot/temperature"); }
        gateway: StandardHost { @display("p=352,324;i=miot/gateway"); }
        broker: StandardHost { @display("p=731,154;i=miot/broker"); }
        observer: StandardHost { @display("p=731,324;i=miot/display"); }
        switch: EthernetSwitch { @display("p=542,239;i=miot/switch"); }
        scenarioManager: ScenarioManager { @display("p=100,300;i=block/control;is=s"); }
    connections:
        sensor.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
        gateway.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
        broker.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
        observer.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
}
