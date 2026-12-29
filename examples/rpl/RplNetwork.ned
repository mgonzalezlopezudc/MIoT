// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.examples.rpl;

import inet.networklayer.configurator.ipv6.Ipv6NetworkConfigurator;
import inet.node.inet.StandardHost;
import miot.routing.rpl.CollectionMonitor;
import miot.linklayer.lowpan.LowpanNativeLinkDomain;
import inet.physicallayer.wireless.ieee802154.packetlevel.Ieee802154NarrowbandScalarRadioMedium;

network RplNetwork
{
    parameters:
        @display("bgb=800,440,#F8FBFC");
        @figure[divider](type=line; points=175,25,175,415; lineColor=#BCD0DB; zIndex=-1);
        @figure[mesh](type=rectangle; pos=205,42; size=565,356; cornerRadius=16; fillColor=#E5F3EE; lineColor=#C6E3D8; zIndex=-2);
    submodules:
        radioMedium: Ieee802154NarrowbandScalarRadioMedium { @display("p=88,55;is=s"); }
        domain: LowpanNativeLinkDomain { @display("p=88,135;is=s"); }
        node[4]: StandardHost { @display("p=335,125,matrix,2,305,170;i=miot/router"); }
        configurator: Ipv6NetworkConfigurator { @display("p=88,215;is=s"); }
        monitor: CollectionMonitor { @display("p=88,295;is=s"); }
}

// Five nodes expose two alternative DODAGs at different advertised ranks.
network RplRankedNetwork
{
    submodules:
        radioMedium: Ieee802154NarrowbandScalarRadioMedium;
        domain: LowpanNativeLinkDomain;
        node[5]: StandardHost;
        configurator: Ipv6NetworkConfigurator;
        monitor: CollectionMonitor;
        scenario: inet.common.scenario.ScenarioManager;
}
