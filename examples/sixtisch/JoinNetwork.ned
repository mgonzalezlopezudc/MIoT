// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.examples.sixtisch;

import inet.common.scenario.ScenarioManager;
import inet.networklayer.configurator.ipv6.Ipv6NetworkConfigurator;
import inet.node.inet.StandardHost;
import inet.physicallayer.wireless.ieee802154.packetlevel.Ieee802154NarrowbandScalarRadioMedium;
import miot.linklayer.lowpan.LowpanNativeLinkDomain;

// A pledge reaches the registrar only through the middle node's CoAP proxy.
network JoinNetwork
{
    submodules:
        radioMedium: Ieee802154NarrowbandScalarRadioMedium;
        domain: LowpanNativeLinkDomain;
        configurator: Ipv6NetworkConfigurator;
        scenario: ScenarioManager;
        node[3]: StandardHost;
}
