// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.examples.dtls;

import inet.networks.base.WiredNetworkBase;
import inet.node.inet.StandardHost;
import inet.node.inet.Router;
import inet.node.ethernet.EthernetLink;

network DtlsRoutedNetwork extends WiredNetworkBase
{
    parameters:
        visualizer.typename = default("");
        @display("bgb=875,465,#F8FBFC");
        @figure[divider](type=line; points=207,35,207,440; lineColor=#BCD0DB; lineWidth=1; zoomLineWidth=true; lineStyle=solid; zIndex=-1);
        @figure[setup](type=text; pos=100,53; anchor=c; text="Network setup"; color=#456478; font=Arial,10,bold; zIndex=-1);
        @figure[left](type=rectangle; pos=248,105; size=281,246; cornerRadius=14; fillColor=#E6F3EE; lineColor=#C7E4D9; zIndex=-1);
        @figure[leftTitle](type=text; pos=389,137; anchor=c; text="Client network"; color=#277060; font=Arial,10,bold; zIndex=-1);
        @figure[right](type=rectangle; pos=557,105; size=281,246; cornerRadius=14; fillColor=#E6EFF9; lineColor=#CFDEEF; zIndex=-1);
        @figure[rightTitle](type=text; pos=698,137; anchor=c; text="Server network"; color=#3D628E; font=Arial,10,bold; zIndex=-1);
    submodules:
        client: StandardHost { @display("p=333,230;i=miot/temperature"); }
        router: Router { @display("p=543,230;i=miot/router"); }
        server: StandardHost { @display("p=753,230;i=miot/broker"); }
    connections:
        client.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> router.ethg++;
        router.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> server.ethg++;
}
