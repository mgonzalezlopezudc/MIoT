// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.showcases.applications.fire;

import inet.node.inet.StandardHost;
import inet.physicallayer.wireless.ieee802154.packetlevel.Ieee802154NarrowbandScalarRadioMedium;
import miot.linklayer.lowpan.LowpanNativeLinkDomain;

// Each row of four sensors sends alarms to the same 6LoWPAN gateway.
network FireNetwork
{
    parameters:
        @display("bgb=875,510,#F8FBFC");
        @figure[divider](type=line; points=148,36,148,487; lineColor=#BCD0DB; lineWidth=1; zoomLineWidth=true; lineStyle=solid; zIndex=-1);
        @figure[rowTitle](type=text; pos=229,45; anchor=c; text="Row start"; color=#456478; font=Arial,10,bold; zIndex=-1);
        @figure[rowOne](type=rectangle; pos=175,68; size=665,92; cornerRadius=14; fillColor=#FBE7DB; lineColor=#F3D0C2; zIndex=-1);
        @figure[first](type=text; pos=227,114; anchor=c; text="2 s"; color=#A95232; font=Arial,10,bold; zIndex=-1);
        @figure[rowTwo](type=rectangle; pos=175,176; size=665,92; cornerRadius=14; fillColor=#FBF0DD; lineColor=#EEDDC3; zIndex=-1);
        @figure[second](type=text; pos=227,222; anchor=c; text="4 s"; color=#945F23; font=Arial,10,bold; zIndex=-1);
        @figure[rowThree](type=rectangle; pos=175,284; size=665,92; cornerRadius=14; fillColor=#F9F4DF; lineColor=#E9E0BC; zIndex=-1);
        @figure[third](type=text; pos=227,330; anchor=c; text="6 s"; color=#856B26; font=Arial,10,bold; zIndex=-1);
        @figure[front](type=line; points=228,377,228,425; lineColor=#C6A16E; lineWidth=2; zoomLineWidth=true; lineStyle=dashed; zIndex=-1);
        @figure[frontTip](type=path; path="M 221 417 l 7 9 7 -9"; lineColor=#C6A16E; lineWidth=2; zoomLineWidth=true; zIndex=-1);
    submodules:
        radioMedium: Ieee802154NarrowbandScalarRadioMedium {
            @display("p=74,105;is=s");
        }
        domain: LowpanNativeLinkDomain {
            @display("p=74,227;i=block/network;is=s");
        }
        gateway: StandardHost {
            @display("p=539,437;i=miot/gateway");
        }
        sensor[12]: StandardHost {
            @display("p=323,105,matrix,4,144,108;i=miot/smoke");
        }
}
