// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.examples.lowpan;

import inet.node.inet.StandardHost;
import miot.applications.ieee802154.Ieee802154ManagementApp;
import miot.linklayer.lowpan.LowpanNativeLinkDomain;
import inet.physicallayer.wireless.ieee802154.packetlevel.Ieee802154NarrowbandScalarRadioMedium;

// Static native IEEE 802.15.4 link with RFC 4944/6282 adaptation.
network LowpanNetwork
{
    parameters:
        bool joinPan = default(false);
    submodules:
        radioMedium: Ieee802154NarrowbandScalarRadioMedium { @display("p=100,50"); }
        domain: LowpanNativeLinkDomain { @display("p=250,50"); }
        node[2]: StandardHost { @display("p=100,160,row,180"); }
        management[joinPan ? 2 : 0]: Ieee802154ManagementApp {
            coordinator = index == 1;
            serviceModule = "^.node[" + string(index) + "].wlan[0].mac";
            dataAdapterModule = "^.node[" + string(index) + "].wlan[0].adapter";
        }
}
