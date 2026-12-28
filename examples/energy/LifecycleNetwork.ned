// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.examples.energy;

import inet.networklayer.configurator.ipv4.Ipv4NetworkConfigurator;
import inet.node.inet.AdhocHost;
import inet.physicallayer.wireless.ieee80211.packetlevel.Ieee80211ScalarRadioMedium;

// AdhocHost extends StandardHost with an ad hoc wireless interface.
network LifecycleNetwork
{
    submodules:
        configurator: Ipv4NetworkConfigurator;
        radioMedium: Ieee80211ScalarRadioMedium;
        sender: AdhocHost;
        receiver: AdhocHost;
}
