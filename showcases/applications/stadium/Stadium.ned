// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.showcases.applications.stadium;

import inet.networks.base.WiredNetworkBase;
import inet.node.ethernet.EthernetLink;
import inet.node.ethernet.EthernetSwitch;
import inet.node.inet.StandardHost;

// The wristbands in each seating sector have similar one-way link delays.
network Stadium extends WiredNetworkBase
{
    parameters:
        int numWristbands = default(24);
        visualizer.typename = default("");
        @display("bgb=1190,748,#F8FBFC");
        @figure[divider](type=line; points=207,35,207,723; lineColor=#BCD0DB; lineWidth=1; zoomLineWidth=true; lineStyle=solid; zIndex=-1);
        @figure[setup](type=text; pos=100,53; anchor=c; text="Network setup"; color=#456478; font=Arial,10,bold; zIndex=-1);
        @figure[stands](type=oval; pos=229,20; size=942,706; fillColor=#E0EDF3; lineColor=#C6DCE5; zIndex=-1);
        @figure[track](type=oval; pos=324,105; size=752,536; fillColor=#F9FBFB; lineColor=#B9D2DE; zIndex=-1);
        @figure[pitch](type=rectangle; pos=437,222; size=526,302; cornerRadius=6; fillColor=#DBEFDF; lineColor=#B5D9C1; zIndex=-1);
        @figure[touchlines](type=rectangle; pos=455,240; size=490,266; cornerRadius=1; fillColor=#DBEFDF; lineColor=#FFFFFF; zIndex=-1);
        @figure[boxes](type=path; path="M 455 313 h 69 v 120 h -69 M 945 313 h -69 v 120 h 69 M 700 240 V 506"; lineColor=#FFFFFF; lineWidth=2; zoomLineWidth=true; zIndex=-1);
        @figure[centreCircle](type=oval; pos=644,317; size=112,112; lineColor=#FFFFFF; lineWidth=2; zoomLineWidth=true; zIndex=-1);
    submodules:
        control: StandardHost { @display("p=281,147;i=miot/display"); }
        broker: StandardHost { @display("p=1119,147;i=miot/broker"); }
        switch: EthernetSwitch { @display("p=700,373;i=miot/switch"); }
        wristband[numWristbands]: StandardHost { @display("p=700,373,cring,423,305;i=miot/bulb;is=s"); }
    connections:
        control.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
        broker.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> switch.ethg++;
        for i=0..numWristbands-1 {
            wristband[i].ethg++ <--> EthernetLink {
                datarate = 100Mbps;
                delay = (4 + 12 * int(i / 4) + 2 * (i % 4)) * 1ms;
            } <--> switch.ethg++;
        }
}
