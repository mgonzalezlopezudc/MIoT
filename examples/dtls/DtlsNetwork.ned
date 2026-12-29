// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.examples.dtls;

import inet.networks.base.WiredNetworkBase;
import inet.node.contract.IEthernetNetworkNode;
import inet.node.ethernet.EthernetLink;

// A DTLS client and listener using the ordinary host application slots and UDP.
network DtlsNetwork extends WiredNetworkBase
{
    parameters:
        double packetErrorRate = default(0);
        visualizer.typename = default("");
        @display("bgb=780,455,#F8FBFC");
        @figure[divider](type=line; points=215,25,215,430; lineColor=#BCD0DB; zIndex=-1);
        @figure[endpoints](type=rectangle; pos=240,135; size=495,180; cornerRadius=16; fillColor=#E6F0F8; lineColor=#CBDDEB; zIndex=-2);
    submodules:
        client: <default("StandardHost")> like IEthernetNetworkNode {
            @display("p=340,215;i=miot/temperature");
        }
        server: <default("StandardHost")> like IEthernetNetworkNode {
            @display("p=635,215;i=miot/broker");
        }
    connections:
        client.ethg++ <--> EthernetLink { datarate = 100Mbps; per = parent.packetErrorRate; } <--> server.ethg++;
}
