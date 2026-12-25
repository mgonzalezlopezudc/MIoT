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
    submodules:
        gauge[3]: StandardHost {
            @display("p=320,110,row,140;i=miot/pressure");
        }
        broker: StandardHost {
            @display("p=650,250");
        }
        dashboard: StandardHost {
            @display("p=650,380");
        }
        switch: EthernetSwitch {
            @display("p=410,250");
        }
    connections:
        for i = 0..sizeof(gauge)-1 {
            gauge[i].ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
        }
        broker.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
        dashboard.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
}
