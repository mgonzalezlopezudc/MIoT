// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.examples.thread;

import inet.node.inet.StandardHost;
import miot.linklayer.lowpan.LowpanNativeLinkDomain;
import inet.physicallayer.wireless.ieee802154.packetlevel.Ieee802154NarrowbandScalarRadioMedium;

// Node 0 moves between parents; 4 reuses its former ID; 5 is a control child.
network ThreadControls
{
    parameters:
        @display("bgb=800,350,#F8FBFC");
        @figure[divider](type=line; points=175,25,175,325; lineColor=#BCD0DB; zIndex=-1);
        @figure[mesh](type=rectangle; pos=205,42; size=565,266; cornerRadius=16; fillColor=#E5F3EE; lineColor=#C6E3D8; zIndex=-2);
    submodules:
        radioMedium: Ieee802154NarrowbandScalarRadioMedium { @display("p=88,100;is=s"); }
        domain: LowpanNativeLinkDomain { @display("p=88,230;is=s"); }
        node[6]: StandardHost { @display("p=300,100,matrix,3,190,130;i=miot/router"); }
}
