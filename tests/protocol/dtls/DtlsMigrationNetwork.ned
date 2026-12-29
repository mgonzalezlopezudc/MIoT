package inet.protocoltest.dtls;

import inet.networks.base.WiredNetworkBase;
import inet.node.inet.StandardHost;
import inet.node.ethernet.EthernetSwitch;
import inet.node.ethernet.EthernetLink;

network DtlsMigrationNetwork extends WiredNetworkBase
{
    parameters:
        visualizer.typename = default("");
        macForwardingTableConfigurator.typename = default("");
        @display("bgb=875,465,#F8FBFC");
        @figure[divider](type=line; points=195,25,195,440; lineColor=#BCD0DB; zIndex=-1);
    submodules:
        host1: StandardHost { @display("p=310,220;i=miot/display"); }
        sw: EthernetSwitch { @display("p=535,220;i=miot/switch"); }
        host2: StandardHost { @display("p=760,220;i=miot/broker"); }
    connections:
        host1.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> sw.ethg++;
        host1.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> sw.ethg++;
        host2.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> sw.ethg++;
}
