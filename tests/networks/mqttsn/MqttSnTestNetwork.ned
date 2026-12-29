// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.tests.mqttsn;
import inet.networks.base.WiredNetworkBase;
import inet.node.inet.StandardHost;
import inet.node.ethernet.EthernetSwitch;
import inet.node.ethernet.EthernetLink;

network MqttSnTestNetwork extends WiredNetworkBase
{
    parameters:
        visualizer.typename = default("");
        @display("bgb=875,465,#F8FBFC");
        @figure[divider](type=line; points=195,25,195,440; lineColor=#BCD0DB; zIndex=-1);
    submodules:
        sensor: StandardHost { @display("p=300,110;i=miot/temperature"); }
        secondSensor: StandardHost { @display("p=300,340;i=miot/temperature"); }
        gateway: StandardHost { @display("p=525,65;i=miot/gateway"); }
        alternative: StandardHost { @display("p=525,385;i=miot/gateway"); }
        broker: StandardHost { @display("p=750,110;i=miot/broker"); }
        observer: StandardHost { @display("p=750,340;i=miot/display"); }
        switch: EthernetSwitch { @display("p=525,225;i=miot/switch"); }
    connections:
        sensor.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
        secondSensor.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
        gateway.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
        alternative.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
        broker.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
        observer.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
}
