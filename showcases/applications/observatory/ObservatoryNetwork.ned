// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.showcases.applications.observatory;

import inet.networklayer.configurator.ipv4.Ipv4NetworkConfigurator;
import inet.node.ethernet.EthernetLink;
import inet.node.ethernet.EthernetSwitch;
import inet.node.inet.StandardHost;

// The wired example topology, arranged around the two management roles.
network ObservatoryNetwork
{
    parameters:
        @display("bgb=1000,470,#F3F7FA");
        @figure[title](type=text; pos=500,35; anchor=c; text="Observatory control link"; color=#234057; font=Arial,16,bold; zIndex=-1);
        @figure[remote](type=rectangle; pos=55,86; size=290,255; cornerRadius=18; fillColor=#E0EDF2; lineColor=#BDD4DF; zIndex=-1);
        @figure[operations](type=rectangle; pos=655,86; size=290,255; cornerRadius=18; fillColor=#E7F1EC; lineColor=#C6DCD0; zIndex=-1);
        @figure[remoteLabel](type=text; pos=200,115; anchor=c; text="Mountain observatory"; color=#34566A; font=Arial,11,bold; zIndex=-1);
        @figure[operationsLabel](type=text; pos=800,115; anchor=c; text="Control centre"; color=#345C4B; font=Arial,11,bold; zIndex=-1);
        @figure[clientRole](type=text; pos=200,285; anchor=c; text="Sleeping LwM2M client"; color=#34566A; font=Arial,10; zIndex=-1);
        @figure[serverRole](type=text; pos=800,285; anchor=c; text="LwM2M server and command queue"; color=#345C4B; font=Arial,10; zIndex=-1);
        @figure[extra](type=text; pos=500,430; anchor=c; text="Updater host is present but unused"; color=#6D7F89; font=Arial,9; zIndex=-1);
    submodules:
        configurator: Ipv4NetworkConfigurator { @display("p=85,405;is=s"); }
        switch: EthernetSwitch { @display("p=500,210;i=miot/switch"); }
        client: StandardHost { @display("p=200,210;i=miot/motor"); }
        updater: StandardHost { @display("p=500,375;i=miot/display;is=s"); }
        server: StandardHost { @display("p=800,210;i=miot/broker"); }
    connections:
        client.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 0.5ms; } <--> switch.ethg++;
        updater.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 0.5ms; } <--> switch.ethg++;
        switch.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 0.5ms; } <--> server.ethg++;
}
