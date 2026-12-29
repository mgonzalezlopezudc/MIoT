package inet.protocoltest.dtls;

import inet.networks.base.WiredNetworkBase;
import inet.node.inet.StandardHost;
import inet.node.inet.Router;
import inet.node.ethernet.EthernetLink;
import inet.protocoltest.PacketTap;

network DtlsPathMtuNetwork extends WiredNetworkBase
{
    parameters:
        visualizer.typename = default("");
        macForwardingTableConfigurator.typename = default("");
        @display("bgb=930,465,#F8FBFC");
        @figure[divider](type=line; points=195,25,195,440; lineColor=#BCD0DB; zIndex=-1);
    submodules:
        host1: StandardHost { @display("p=270,220;i=miot/display"); }
        router: Router { @display("p=560,220;i=miot/router"); }
        host2: StandardHost { @display("p=850,220;i=miot/broker"); }
        tap: PacketTap { @display("p=415,90;i=block/filter"); }
        peerTap: PacketTap { @display("p=705,220;i=block/filter"); }
    connections:
        host1.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> tap.a;
        tap.b <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> router.ethg++;
        host1.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 2ms; } <--> router.ethg++;
        router.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> peerTap.a;
        peerTap.b <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> host2.ethg++;
}
