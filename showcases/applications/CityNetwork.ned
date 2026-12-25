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
    submodules:
        publisher[numPublishers]: StandardHost { @display("p=300,90,matrix,4,125,90"); }
        subscriber: StandardHost { @display("p=640,390"); }
        broker: StandardHost { @display("p=340,390"); }
        switch: EthernetSwitch { @display("p=495,280"); }
        scenarioManager: ScenarioManager { @display("p=800,280"); }
    connections:
        for i=0..numPublishers-1 {
            publisher[i].ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
        }
        subscriber.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
        broker.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
}
