// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.examples.access;

import inet.node.inet.WirelessHost;
import inet.node.inet.StandardHost;
import inet.node.ethernet.EthernetSwitch;
import inet.node.ethernet.EthernetLink;
import inet.networklayer.configurator.ipv4.Ipv4NetworkConfigurator;
import inet.physicallayer.wireless.common.medium.ScalarRadioMedium;

network PacketAccess
{
    parameters:
        int cells = default(1);
        int stations = default(1);
    submodules:
        configurator: Ipv4NetworkConfigurator;
        radioMedium: ScalarRadioMedium;
        base[cells]: WirelessHost;
        device[stations]: WirelessHost;
}

network MobileAccess extends PacketAccess
{
    submodules:
        switch: EthernetSwitch;
        sink: StandardHost;
    connections:
        sink.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
        for i=0..cells-1 {
            base[i].ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
        }
}
