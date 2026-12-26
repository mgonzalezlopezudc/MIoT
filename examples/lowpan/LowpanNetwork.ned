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
        string peerIcon = default("miot/radio");
        @display("bgb=790,365,#F8FBFC");
        @figure[divider](type=line; points=153,38,153,339; lineColor=#BCD0DB; lineWidth=1; zoomLineWidth=true; lineStyle=solid; zIndex=-1);
        @figure[pan](type=rectangle; pos=187,45; size=568,272; cornerRadius=14; fillColor=#EAF5F7; lineColor=#CDE6EA; zIndex=-1);
        @figure[linkTitle](type=text; pos=471,80; anchor=c; text="6LoWPAN over IEEE 802.15.4"; color=#456478; font=Arial,10,bold; zIndex=-1);
        @figure[radioWaves](type=path; path="M 401 117 q 46 60 0 120 M 427 101 q 60 76 0 152 M 541 117 q -46 60 0 120 M 515 101 q -60 76 0 152"; lineColor=#C7E0E7; lineWidth=3; zoomLineWidth=true; zIndex=-1);
    submodules:
        radioMedium: Ieee802154NarrowbandScalarRadioMedium { @display("p=77,94;is=s"); }
        domain: LowpanNativeLinkDomain { @display("p=77,230;i=block/network;is=s"); }
        node[2]: StandardHost { @display("p=280,167,row,382;i=${index == 0 ? \"miot/radio\" : parent.peerIcon}"); }
        management[joinPan ? 2 : 0]: Ieee802154ManagementApp {
            @display("p=280,262,row,382;i=block/control;is=s");
            coordinator = index == 1;
            serviceModule = "^.node[" + string(index) + "].wlan[0].mac";
            dataAdapterModule = "^.node[" + string(index) + "].wlan[0].adapter";
        }
}
