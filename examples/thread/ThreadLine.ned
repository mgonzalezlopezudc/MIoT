// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.examples.thread;

import inet.node.inet.StandardHost;
import miot.linklayer.lowpan.LowpanNativeLinkDomain;
import inet.physicallayer.wireless.ieee802154.packetlevel.Ieee802154NarrowbandScalarRadioMedium;

// Node 0 is the child. Nodes 1 through 3 are routers.
network ThreadLine
{
    parameters:
        @display("bgb=850,250,#F8FBFC");
        @figure[divider](type=line; points=175,25,175,225; lineColor=#BCD0DB; zIndex=-1);
        @figure[mesh](type=rectangle; pos=205,42; size=615,166; cornerRadius=16; fillColor=#E5F3EE; lineColor=#C6E3D8; zIndex=-2);
    submodules:
        radioMedium: Ieee802154NarrowbandScalarRadioMedium { @display("p=88,75;is=s"); }
        domain: LowpanNativeLinkDomain { @display("p=88,165;is=s"); }
        node[4]: StandardHost { @display("p=285,115,row,150;i=miot/router"); }
}
