// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.examples.thread;

import inet.networklayer.configurator.ipv6.Ipv6NetworkConfigurator;
import inet.node.ethernet.EthernetLink;
import inet.node.inet.StandardHost;
import inet.physicallayer.wireless.ieee802154.packetlevel.Ieee802154NarrowbandScalarRadioMedium;
import miot.linklayer.lowpan.LowpanNativeLinkDomain;

// Router 1 connects the Thread line to a wired IPv6 host.
network ThreadBorder
{
    submodules:
        radioMedium: Ieee802154NarrowbandScalarRadioMedium;
        domain: LowpanNativeLinkDomain;
        configurator: Ipv6NetworkConfigurator;
        node[4]: StandardHost;
        backbone: StandardHost;
    connections:
        node[1].ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> backbone.ethg++;
}
