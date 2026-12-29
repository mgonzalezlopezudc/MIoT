// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.examples.thread;

import inet.node.inet.StandardHost;
import miot.linklayer.lowpan.LowpanNativeLinkDomain;
import inet.physicallayer.wireless.ieee802154.packetlevel.Ieee802154NarrowbandScalarRadioMedium;

// One extra peer competes as a parent or for a slot in the child table.
network ThreadTrio
{
    parameters:
        @display("bgb=800,250,#F8FBFC");
        @figure[divider](type=line; points=175,25,175,225; lineColor=#BCD0DB; zIndex=-1);
        @figure[mesh](type=rectangle; pos=205,42; size=565,166; cornerRadius=16; fillColor=#E5F3EE; lineColor=#C6E3D8; zIndex=-2);
    submodules:
        radioMedium: Ieee802154NarrowbandScalarRadioMedium { @display("p=88,75;is=s"); }
        domain: LowpanNativeLinkDomain { @display("p=88,165;is=s"); }
        node[3]: StandardHost { @display("p=300,115,row,190;i=miot/router"); }
}
