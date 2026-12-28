// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.showcases.applications.alpine;

import inet.networklayer.configurator.ipv6.Ipv6NetworkConfigurator;
import inet.node.inet.StandardHost;
import inet.physicallayer.wireless.ieee802154.packetlevel.Ieee802154NarrowbandScalarRadioMedium;
import miot.linklayer.lowpan.LowpanNativeLinkDomain;
import miot.routing.rpl.CollectionMonitor;

// The radio coordinates are set in the INI; the canvas positions are schematic.
network AlpineNetwork
{
    parameters:
        @display("bgb=830,520,#f2f7fa");
        @figure[title](type=text; pos=415,35; anchor=c; text="Mountain telemetry"; color=#234658; font=Arial,15,bold);
        @figure[links](type=path; path="M 235 135 L 575 135 L 575 365 L 235 365 Z"; lineColor=#a5c3cf; lineWidth=3; zoomLineWidth=true; zIndex=-1);
        @figure[fault](type=text; pos=700,250; anchor=c; text="Link fails at 9 s"; color=#A64127; font=Arial,11,bold);
        @figure[valley](type=text; pos=235,95; anchor=c; text="0  Valley station"; color=#234658; font=Arial,10,bold);
        @figure[relayA](type=text; pos=575,95; anchor=c; text="1  Relay A"; color=#234658; font=Arial,10,bold);
        @figure[relayB](type=text; pos=235,428; anchor=c; text="2  Relay B"; color=#234658; font=Arial,10,bold);
        @figure[sensor](type=text; pos=575,428; anchor=c; text="3  Anemometer"; color=#234658; font=Arial,10,bold);
    submodules:
        radioMedium: Ieee802154NarrowbandScalarRadioMedium { @display("p=70,140;is=s"); }
        domain: LowpanNativeLinkDomain { @display("p=70,210;is=s"); }
        node[4]: StandardHost { @display("p=235,135,m,2,340,230;i=miot/router"); }
        configurator: Ipv6NetworkConfigurator { @display("p=70,280;is=s"); }
        monitor: CollectionMonitor { @display("p=70,350;is=s"); }
}
