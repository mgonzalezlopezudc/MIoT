// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.showcases.applications.fire;

import inet.node.inet.StandardHost;
import inet.physicallayer.wireless.ieee802154.packetlevel.Ieee802154NarrowbandScalarRadioMedium;
import miot.linklayer.lowpan.LowpanNativeLinkDomain;

// Each row of four sensors sends alarms to the same 6LoWPAN gateway.
network FireNetwork
{
    submodules:
        radioMedium: Ieee802154NarrowbandScalarRadioMedium {
            @display("p=60,40");
        }
        domain: LowpanNativeLinkDomain {
            @display("p=180,40");
        }
        gateway: StandardHost {
            @display("p=230,395;i=miot/beacon");
        }
        sensor[12]: StandardHost {
            @display("p=80,140,matrix,4,100,80;i=miot/smoke");
        }
}
