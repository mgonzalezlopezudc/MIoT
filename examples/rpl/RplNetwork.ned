// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.examples.rpl;

import inet.networklayer.configurator.ipv6.Ipv6NetworkConfigurator;
import inet.node.inet.StandardHost;
import miot.routing.rpl.CollectionMonitor;
import miot.linklayer.lowpan.LowpanNativeLinkDomain;
import inet.physicallayer.wireless.ieee802154.packetlevel.Ieee802154NarrowbandScalarRadioMedium;

network RplNetwork
{
    submodules:
        radioMedium: Ieee802154NarrowbandScalarRadioMedium;
        domain: LowpanNativeLinkDomain;
        node[4]: StandardHost;
        configurator: Ipv6NetworkConfigurator;
        monitor: CollectionMonitor;
}

// Five nodes expose two alternative DODAGs at different advertised ranks.
network RplRankedNetwork
{
    submodules:
        radioMedium: Ieee802154NarrowbandScalarRadioMedium;
        domain: LowpanNativeLinkDomain;
        node[5]: StandardHost;
        configurator: Ipv6NetworkConfigurator;
        monitor: CollectionMonitor;
        scenario: inet.common.scenario.ScenarioManager;
}
