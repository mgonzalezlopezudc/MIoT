//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

package miot.examples.coap;

import inet.networklayer.configurator.ipv4.Ipv4NetworkConfigurator;
import inet.networklayer.configurator.ipv6.Ipv6FlatNetworkConfigurator;
import inet.node.ethernet.EthernetLink;
import inet.node.ethernet.EthernetSwitch;
import inet.node.inet.StandardHost;

//
// IPv4 CoAP example topology connecting client, updater, and server through
// an Ethernet switch.
//
network CoapNetwork
{
    parameters:
        string clientIcon = default("miot/display");
        @display("bgb=812,392,#F8FBFC");
        @figure[divider](type=line; points=146,40,146,365; lineColor=#BCD0DB; lineWidth=1; zoomLineWidth=true; lineStyle=solid; zIndex=-1);
        @figure[resource](type=rectangle; pos=331,32; size=280,112; cornerRadius=14; fillColor=#E6EFF9; lineColor=#CFDEEF; zIndex=-1);
        @figure[endpoints](type=rectangle; pos=181,255; size=587,109; cornerRadius=14; fillColor=#E6F3EE; lineColor=#C7E4D9; zIndex=-1);
    submodules:
        configurator: Ipv4NetworkConfigurator {
            @display("p=74,95;is=s");
        }
        switch: EthernetSwitch {
            @display("p=471,195;i=miot/switch");
        }
        client: StandardHost {
            @display("p=661,300;i=$clientIcon");
        }
        updater: StandardHost {
            @display("p=278,300;i=miot/temperature");
        }
        server: StandardHost {
            @display("p=471,78;i=miot/broker");
        }
    connections:
        client.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 0.5ms; } <--> switch.ethg++;
        updater.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 0.5ms; } <--> switch.ethg++;
        switch.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 0.5ms; } <--> server.ethg++;
}

//
// IPv6 CoAP example topology with autoconfigured client and server hosts.
//
network CoapIpv6Network
{
    parameters:
        @display("bgb=690,235,#F8FBFC");
        @figure[divider](type=line; points=175,25,175,210; lineColor=#BCD0DB; zIndex=-1);
        @figure[endpoints](type=rectangle; pos=210,44; size=440,147; cornerRadius=16; fillColor=#E6F0F8; lineColor=#CBDDEB; zIndex=-2);
    submodules:
        configurator: Ipv6FlatNetworkConfigurator {
            @display("p=88,108;is=s");
        }
        client: StandardHost {
            @display("p=300,108;i=miot/display");
            hasIpv4 = false;
            hasIpv6 = true;
        }
        server: StandardHost {
            @display("p=560,108;i=miot/broker");
            hasIpv4 = false;
            hasIpv6 = true;
        }
    connections:
        client.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 0.5ms; } <--> server.ethg++;
}
