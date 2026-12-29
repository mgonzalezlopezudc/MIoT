// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.examples.access;

import inet.node.inet.WirelessHost;
import inet.node.inet.StandardHost;
import inet.node.ethernet.EthernetSwitch;
import inet.node.ethernet.EthernetLink;
import inet.networklayer.configurator.ipv4.Ipv4NetworkConfigurator;
import inet.physicallayer.wireless.common.medium.ScalarRadioMedium;
import inet.visualizer.contract.ISceneVisualizer;

network PacketAccess
{
    parameters:
        int cells = default(1);
        int stations = default(1);
        @display("bgb=575,360,#F8FBFC");
        @figure[divider](type=line; points=175,25,175,335; lineColor=#BCD0DB; zIndex=-1);
        @figure[stations](type=rectangle; pos=200,35; size=155,290; cornerRadius=16; fillColor=#E5F3EE; lineColor=#C6E3D8; zIndex=-2);
        @figure[cells](type=rectangle; pos=395,35; size=155,290; cornerRadius=16; fillColor=#E6F0F8; lineColor=#CBDDEB; zIndex=-2);
    submodules:
        configurator: Ipv4NetworkConfigurator { @display("p=88,195;is=s"); }
        radioMedium: ScalarRadioMedium { @display("p=88,85;is=s"); }
        base[cells]: WirelessHost { @display("p=472,${parent.cells == 1 ? 170 : 96},col,148;i=miot/gateway"); }
        device[stations]: WirelessHost { @display("p=277,${parent.stations == 1 ? 170 : 96},col,148;i=miot/radio"); }
}

network MobileAccess extends PacketAccess
{
    parameters:
        @display("bgb=810,360,#F8FBFC");
    submodules:
        scene: <default(firstAvailableOrEmpty("SceneCanvasVisualizer"))> like ISceneVisualizer if typename != "" {
            @display("p=88,300;i=block/app;is=s");
        }
        switch: EthernetSwitch { @display("p=630,170;i=miot/switch"); }
        sink: StandardHost { @display("p=745,170;i=miot/broker"); }
    connections:
        sink.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
        for i=0..cells-1 {
            base[i].ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
        }
}
