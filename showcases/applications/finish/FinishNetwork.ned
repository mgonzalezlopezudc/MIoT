// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.showcases.applications.finish;

import inet.common.scenario.ScenarioManager;
import inet.networklayer.configurator.ipv4.Ipv4NetworkConfigurator;
import inet.node.ethernet.EthernetLink;
import inet.node.ethernet.EthernetSwitch;
import inet.node.inet.StandardHost;

network FinishNetwork
{
    parameters:
        @display("bgb=920,420,#F8FBFC");
        @figure[divider](type=line; points=175,30,175,390; lineColor=#BCD0DB; lineWidth=1; zIndex=-1);
        @figure[setup](type=text; pos=85,35; anchor=c; text="Network setup"; color=#456478; font=Arial,10,bold; zIndex=-1);
        @figure[title](type=text; pos=540,53; anchor=c; text="The photo finish"; color=#234658; font=Arial,16,bold);
        @figure[request](type=line; points=325,105,728,105; endArrowhead=barbed; lineWidth=2; lineColor=#34837B; zIndex=-1);
        @figure[method](type=text; pos=525,128; anchor=c; text="GET /finish/photo"; color=#277060; font=Arial,11,bold);
        @figure[clientArea](type=rectangle; pos=207,185; size=156,165; cornerRadius=14; fillColor=#E6F3EE; lineColor=#C7E4D9; zIndex=-1);
        @figure[serverArea](type=rectangle; pos=692,185; size=156,165; cornerRadius=14; fillColor=#E6EFF9; lineColor=#CFDEEF; zIndex=-1);
        @figure[desk](type=text; pos=285,320; anchor=c; text="Timing desk"; color=#456478; font=Arial,10,bold; zIndex=-1);
        @figure[camera](type=text; pos=770,320; anchor=c; text="Finish camera"; color=#456478; font=Arial,10,bold; zIndex=-1);
    submodules:
        configurator: Ipv4NetworkConfigurator { @display("p=85,120;is=s"); }
        scenarioManager: ScenarioManager { @display("p=85,235;i=block/control;is=s"); }
        client: StandardHost { @display("p=285,250;i=miot/display"); }
        switch: EthernetSwitch { @display("p=525,250;i=miot/switch"); }
        server: StandardHost { @display("p=770,250;i=miot/camera"); }
    connections:
        client.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 0.5ms; } <--> switch.ethg++;
        switch.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 0.5ms; } <--> server.ethg++;
}
