// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.showcases.applications.manta;

import inet.common.scenario.ScenarioManager;
import inet.networklayer.configurator.ipv6.Ipv6NetworkConfigurator;
import inet.node.inet.StandardHost;
import inet.physicallayer.wireless.ieee802154.packetlevel.Ieee802154NarrowbandScalarRadioMedium;
import miot.linklayer.lowpan.LowpanNativeLinkDomain;

// Keep the module order of JoinNetwork so the same workload remains comparable.
network MantaNetwork
{
    parameters:
        @display("bgb=920,400,#F3F8FA");
        @figure[divider](type=line; points=175,35,175,365; lineColor=#BDD1DA; lineWidth=1; zIndex=-1);
        @figure[setup](type=text; pos=85,36; anchor=c; text="Network setup"; color=#456478; font=Arial,10,bold; zIndex=-1);
        @figure[title](type=text; pos=540,45; anchor=c; text="Manta after dark"; color=#234658; font=Arial,16,bold; zIndex=-1);
        @figure[water](type=rectangle; pos=210,250; size=670,110; cornerRadius=14; fillColor=#DCEEF3; lineColor=#B9D7E0; zIndex=-1);
        @figure[waterLabel](type=text; pos=545,304; anchor=c; text="The radios sit above the tank, one metre apart"; color=#527B8A; font=Arial,10; zIndex=-1);
        @figure[link](type=line; points=360,155,520,155; lineColor=#5C9DA4; lineWidth=2; lineStyle=dashed; endArrowhead=barbed; zIndex=-1);
        @figure[noise](type=line; points=740,155,600,155; lineColor=#C08B70; lineWidth=2; lineStyle=dashed; endArrowhead=barbed; zIndex=-1);
        @figure[camera](type=text; pos=320,105; anchor=c; text="Camera radio"; color=#34566A; font=Arial,10,bold; zIndex=-1);
        @figure[display](type=text; pos=560,105; anchor=c; text="Tracking display"; color=#34566A; font=Arial,10,bold; zIndex=-1);
        @figure[interferer](type=text; pos=800,105; anchor=c; text="Interfering radio"; color=#8C5944; font=Arial,10,bold; zIndex=-1);
    submodules:
        radioMedium: Ieee802154NarrowbandScalarRadioMedium { @display("p=85,95;is=s"); }
        domain: LowpanNativeLinkDomain { @display("p=85,165;is=s"); }
        configurator: Ipv6NetworkConfigurator { @display("p=85,235;is=s"); }
        scenario: ScenarioManager { @display("p=85,338;is=s"); }
        node[3]: StandardHost { @display("p=320,155,row,240;i=miot/radio"); }
}
