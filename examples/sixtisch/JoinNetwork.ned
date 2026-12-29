// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.examples.sixtisch;

import inet.common.scenario.ScenarioManager;
import inet.networklayer.configurator.ipv6.Ipv6NetworkConfigurator;
import inet.node.inet.StandardHost;
import inet.physicallayer.wireless.ieee802154.packetlevel.Ieee802154NarrowbandScalarRadioMedium;
import miot.linklayer.lowpan.LowpanNativeLinkDomain;

// A pledge reaches the registrar only through the middle node's CoAP proxy.
network JoinNetwork
{
    parameters:
        @display("bgb=800,380,#F8FBFC");
        @figure[divider](type=line; points=175,25,175,355; lineColor=#BCD0DB; zIndex=-1);
        @figure[mesh](type=rectangle; pos=205,42; size=565,296; cornerRadius=16; fillColor=#E5F3EE; lineColor=#C6E3D8; zIndex=-2);
    submodules:
        radioMedium: Ieee802154NarrowbandScalarRadioMedium { @display("p=88,52;is=s"); }
        domain: LowpanNativeLinkDomain { @display("p=88,137;is=s"); }
        configurator: Ipv6NetworkConfigurator { @display("p=88,222;is=s"); }
        scenario: ScenarioManager { @display("p=88,307;i=block/control;is=s"); }
        node[3]: StandardHost { @display("p=300,180,row,190;i=miot/radio"); }
}
