// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.examples.lowpan;
import inet.networklayer.configurator.ipv6.Ipv6NetworkConfigurator;
import inet.node.inet.StandardHost;
import miot.linklayer.lowpan.LowpanNativeLinkDomain;
import inet.physicallayer.wireless.ieee802154.packetlevel.Ieee802154NarrowbandScalarRadioMedium;
network LowpanRouteNetwork
{
    parameters:
        @display("bgb=840,330,#F8FBFC");
        @figure[divider](type=line; points=175,25,175,305; lineColor=#BCD0DB; zIndex=-1);
        @figure[leftPan](type=rectangle; pos=200,35; size=300,260; cornerRadius=16; fillColor=#E5F3EE; lineColor=#C6E3D8; zIndex=-2);
        @figure[rightPan](type=rectangle; pos=515,35; size=300,260; cornerRadius=16; fillColor=#E6F0F8; lineColor=#CBDDEB; zIndex=-2);
    submodules:
        mediumLeft: Ieee802154NarrowbandScalarRadioMedium { @display("p=280,88;is=s"); }
        mediumRight: Ieee802154NarrowbandScalarRadioMedium { @display("p=590,88;is=s"); }
        domainLeft: LowpanNativeLinkDomain { @display("p=425,88;is=s"); }
        domainRight: LowpanNativeLinkDomain { @display("p=735,88;is=s"); }
        node[3]: StandardHost { @display("p=280,218,row,227;i=${index == 1 ? \"miot/router\" : \"miot/radio\"}"); }
        configurator: Ipv6NetworkConfigurator { @display("p=88,155;is=s"); }
}
