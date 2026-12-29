// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.examples.energy;

import inet.networklayer.configurator.ipv4.Ipv4NetworkConfigurator;
import inet.node.inet.AdhocHost;
import inet.physicallayer.wireless.ieee80211.packetlevel.Ieee80211ScalarRadioMedium;

// AdhocHost extends StandardHost with an ad hoc wireless interface.
network LifecycleNetwork
{
    parameters:
        @display("bgb=700,280,#F8FBFC");
        @figure[divider](type=line; points=175,25,175,255; lineColor=#BCD0DB; zIndex=-1);
        @figure[signal](type=path; path="M 405 109 q 16 21 0 42 m 14 -54 q 25 33 0 66 m 14 -78 q 34 45 0 90"; lineColor=#6DADB2; lineWidth=3; zIndex=-1);
    submodules:
        configurator: Ipv4NetworkConfigurator { @display("p=88,75;is=s"); }
        radioMedium: Ieee80211ScalarRadioMedium { @display("p=88,185;is=s"); }
        sender: AdhocHost { @display("p=290,130;i=miot/radio"); }
        receiver: AdhocHost { @display("p=585,130;i=miot/display"); }
}
