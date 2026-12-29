// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.examples.thread;

import inet.networklayer.configurator.ipv6.Ipv6NetworkConfigurator;
import inet.node.ethernet.EthernetLink;
import inet.node.inet.StandardHost;
import inet.physicallayer.wireless.ieee802154.packetlevel.Ieee802154NarrowbandScalarRadioMedium;
import miot.linklayer.lowpan.LowpanNativeLinkDomain;

// Router 1 connects the Thread line to a wired IPv6 host.
network ThreadBorder
{
    parameters:
        @display("bgb=850,370,#F8FBFC");
        @figure[divider](type=line; points=175,25,175,345; lineColor=#BCD0DB; zIndex=-1);
        @figure[mesh](type=rectangle; pos=205,35; size=615,130; cornerRadius=16; fillColor=#E5F3EE; lineColor=#C6E3D8; zIndex=-2);
        @figure[wired](type=rectangle; pos=345,227; size=180,112; cornerRadius=16; fillColor=#E6F0F8; lineColor=#CBDDEB; zIndex=-2);
    submodules:
        radioMedium: Ieee802154NarrowbandScalarRadioMedium { @display("p=88,70;is=s"); }
        domain: LowpanNativeLinkDomain { @display("p=88,175;is=s"); }
        configurator: Ipv6NetworkConfigurator { @display("p=88,280;is=s"); }
        node[4]: StandardHost { @display("p=285,90,row,150;i=${index == 1 ? \"miot/gateway\" : \"miot/router\"}"); }
        backbone: StandardHost { @display("p=435,273;i=miot/display"); }
    connections:
        node[1].ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> backbone.ethg++;
}
