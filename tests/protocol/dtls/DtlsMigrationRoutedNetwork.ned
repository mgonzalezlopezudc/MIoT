package inet.protocoltest.dtls;

import inet.networks.base.WiredNetworkBase;
import inet.node.inet.StandardHost;
import inet.node.inet.Router;
import inet.node.ethernet.EthernetLink;

network DtlsMigrationRoutedNetwork extends WiredNetworkBase
{
    parameters:
        visualizer.typename = default("");
        macForwardingTableConfigurator.typename = default("");
        @display("bgb=875,465,#F8FBFC");
        @figure[divider](type=line; points=195,25,195,440; lineColor=#BCD0DB; zIndex=-1);
    submodules:
        host1: StandardHost { @display("p=310,220;i=miot/display"); }
        router: Router { @display("p=535,220;i=miot/router"); }
        host2: StandardHost { @display("p=760,220;i=miot/broker"); }
    connections:
        host1.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> router.ethg++;
        host1.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> router.ethg++;
        router.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> host2.ethg++;
}
