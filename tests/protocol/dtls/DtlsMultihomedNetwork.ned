package inet.protocoltest.dtls;

import inet.networks.base.WiredNetworkBase;
import inet.node.inet.StandardHost;
import inet.node.ethernet.EthernetLink;
import inet.protocoltest.PacketTap;

// Two isolated Ethernet links terminate on distinct interfaces of one server.
network DtlsMultihomedNetwork extends WiredNetworkBase
{
    parameters:
        visualizer.typename = default("");
        macForwardingTableConfigurator.typename = default("");
        @display("bgb=875,465,#F8FBFC");
        @figure[divider](type=line; points=195,25,195,440; lineColor=#BCD0DB; zIndex=-1);
    submodules:
        host1: StandardHost { @display("p=310,115;i=miot/display"); }
        host2: StandardHost { @display("p=760,220;i=miot/broker"); }
        host3: StandardHost { @display("p=310,325;i=miot/display"); }
        tap: PacketTap { @display("p=535,115;i=block/filter"); }
        tap3: PacketTap { @display("p=535,325;i=block/filter"); }
    connections:
        host1.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> tap.a;
        tap.b <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> host2.ethg++;
        host3.ethg++ <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> tap3.a;
        tap3.b <--> EthernetLink { datarate = 100Mbps; delay = 1ms; } <--> host2.ethg++;
}
