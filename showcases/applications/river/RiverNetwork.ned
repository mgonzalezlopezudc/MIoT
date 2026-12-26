// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.showcases.applications.river;

import inet.networks.base.WiredNetworkBase;
import inet.node.ethernet.EthernetLink;
import inet.node.ethernet.EthernetSwitch;
import inet.node.inet.StandardHost;
import miot.applications.mqtt.MqttClient;

// Record the handoff of each MQTT publication to TCP.
simple RiverGaugeClient extends MqttClient
{
    parameters:
        @statistic[transmitted](source=packetSentToLower; record="vector(packetBytes)");
}

// Three gauges publish separate MQTT topics as the water level rises.
network RiverNetwork extends WiredNetworkBase
{
    parameters:
        visualizer.typename = default("");
        @display("bgb=966,475,#F8FBFC");
        @figure[divider](type=line; points=207,35,207,450; lineColor=#BCD0DB; lineWidth=1; zoomLineWidth=true; lineStyle=solid; zIndex=-1);
        @figure[setup](type=text; pos=100,53; anchor=c; text="Network setup"; color=#456478; font=Arial,10,bold; zIndex=-1);
        @figure[valley](type=rectangle; pos=239,36; size=694,194; cornerRadius=14; fillColor=#E8F4EB; lineColor=#CCE6D6; zIndex=-1);
        @figure[banks](type=path; path="M 252 157 Q 295 142 334 120 C 409 76 484 76 559 120 S 709 164 784 120 Q 852 80 919 100"; lineColor=#BCDCCF; lineWidth=62; zoomLineWidth=true; zIndex=-1);
        @figure[river](type=path; path="M 252 157 Q 295 142 334 120 C 409 76 484 76 559 120 S 709 164 784 120 Q 852 80 919 100"; lineColor=#AFE0F3; lineWidth=52; zoomLineWidth=true; zIndex=-1);
        @figure[current](type=path; path="M 440 80 l 11 7 -11 7 M 665 146 l 11 7 -11 7 M 862 83 l 11 7 -11 7"; lineColor=#549CBA; lineWidth=2; zoomLineWidth=true; zIndex=-1);
        @figure[services](type=rectangle; pos=704,252; size=205,202; cornerRadius=14; fillColor=#E6EFF9; lineColor=#CFDEEF; zIndex=-1);
    submodules:
        gauge[3]: StandardHost {
            @display("p=334,120,row,225;i=miot/pressure");
        }
        broker: StandardHost {
            @display("p=807,301;i=miot/broker");
        }
        dashboard: StandardHost {
            @display("p=807,398;i=miot/display");
        }
        switch: EthernetSwitch {
            @display("p=465,322;i=miot/switch");
        }
    connections:
        for i = 0..sizeof(gauge)-1 {
            gauge[i].ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
        }
        broker.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
        dashboard.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
}
