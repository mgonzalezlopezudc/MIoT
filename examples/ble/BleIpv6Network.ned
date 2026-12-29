// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.examples.ble;

import inet.node.inet.StandardHost;
import inet.physicallayer.wireless.common.medium.ScalarRadioMedium;
import miot.linklayer.ble.BleNetworkInterface;

module BleIpv6Node extends StandardHost
{
    gates:
        input bleRadioIn @directIn;
    submodules:
        ble: BleNetworkInterface { @display("p=800,1000;i=block/ifcard"); }
    connections allowunconnected:
        bleRadioIn --> ble.radioIn;
        li.out++ --> ble.upperLayerIn;
        ble.upperLayerOut --> li.in++;
}

network BleIpv6Network
{
    parameters:
        @display("bgb=690,240,#F8FBFC");
        @figure[divider](type=line; points=175,25,175,215; lineColor=#BCD0DB; zIndex=-1);
        @figure[mesh](type=rectangle; pos=205,42; size=455,156; cornerRadius=16; fillColor=#E5F3EE; lineColor=#C6E3D8; zIndex=-2);
        @figure[signal](type=path; path="M 405 89 q 16 21 0 42 m 14 -54 q 25 33 0 66 m 14 -78 q 34 45 0 90"; lineColor=#6DADB2; lineWidth=3; zIndex=-1);
    submodules:
        radioMedium: ScalarRadioMedium { @display("p=88,110;is=s"); }
        node[2]: BleIpv6Node { @display("p=305,110,row,255;i=miot/radio"); }
}
