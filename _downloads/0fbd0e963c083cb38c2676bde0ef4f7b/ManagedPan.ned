// SPDX-License-Identifier: LGPL-3.0-or-later
//
package miot.examples.wireless.ieee802154managed;

import miot.applications.ieee802154.Ieee802154ManagementApp;
import miot.linklayer.ieee802154.Ieee802154StandardInterface;
import inet.mobility.static.StationaryMobility;
import inet.physicallayer.wireless.common.medium.RadioMedium;

module ManagedNode
{
    parameters:
        bool coordinator = default(false);
        string extendedAddress;
        @networkNode;
    submodules:
        mobility: StationaryMobility { @display("p=90,80"); }
        nic: Ieee802154StandardInterface {
            @display("p=240,80;i=block/wrxtx");
            extendedAddress = parent.extendedAddress;
            enableManagement = true;
            rxOnWhenIdle = parent.coordinator;
            shortAddress = parent.coordinator ? 1 : 65535;
            mac.isPanCoordinator = parent.coordinator;
            mac.clientModule = "^.^.app";
            mac.managementClientModule = "^.^.app";
        }
        app: Ieee802154ManagementApp {
            @display("p=390,80;i=block/control");
            coordinator = parent.coordinator;
            serviceModule = "^.nic.mac";
        }
    connections allowunconnected:
}

network ManagedPan
{
    parameters:
        string deviceIcon = default("miot/temperature");
        @display("bgb=800,330,#F8FBFC");
        @figure[divider](type=line; points=156,36,156,307; lineColor=#BCD0DB; lineWidth=1; zoomLineWidth=true; lineStyle=solid; zIndex=-1);
        @figure[pan](type=rectangle; pos=188,45; size=578,245; cornerRadius=14; fillColor=#EAF5F7; lineColor=#CDE6EA; zIndex=-1);
        @figure[panTitle](type=text; pos=477,79; anchor=c; text="IEEE 802.15.4 PAN"; color=#456478; font=Arial,10,bold; zIndex=-1);
        @figure[radioWaves](type=path; path="M 407 119 q 46 60 0 120 M 433 103 q 60 76 0 152 M 547 119 q -46 60 0 120 M 521 103 q -60 76 0 152"; lineColor=#C7E0E7; lineWidth=3; zoomLineWidth=true; zIndex=-1);
    submodules:
        radioMedium: RadioMedium { @display("p=80,95;is=s"); }
        coordinator: ManagedNode {
            @display("p=664,170;i=miot/gateway");
            coordinator = true;
            extendedAddress = "extended:02-01-12-34-56-78-9A-BC";
        }
        device: ManagedNode {
            @display("p=290,170;i=$deviceIcon");
            extendedAddress = "extended:04-01-12-34-56-78-9A-BC";
        }
}
