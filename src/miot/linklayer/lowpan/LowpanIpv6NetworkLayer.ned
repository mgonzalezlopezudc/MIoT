// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.linklayer.lowpan;

import inet.common.MessageDispatcher;
import miot.routing.rpl.Rpl;
import inet.networklayer.configurator.contract.IIpv6NodeConfigurator;
import inet.networklayer.contract.INetworkLayer;
import inet.networklayer.icmpv6.Icmpv6;
import inet.networklayer.ipv6.Ipv6RoutingTable;

simple LowpanIcmpv6 extends Icmpv6
{
    parameters:
        @class(LowpanIcmpv6);
        @signal[threadNoRoute](type=inet::Packet);
    gates:
        input rplIn @loose;
        output rplOut @loose;
        input rplExtraIn[] @loose;
        output rplExtraOut[] @loose;
}

// LoWPAN composition with optional native registration; MIPv6, IPsec and MLD are outside this composition.
module LowpanIpv6NetworkLayer like INetworkLayer
{
    parameters:
        bool enableRpl = default(false);
        int numExtraRpl = default(0); // Additional RPL instances
        int rplDownwardOwner = default(-1); // Instance advertising this node's address, when downward instances coexist
        bool forwarding = default(false);
        bool multicastForwarding = default(false);
        string interfaceTableModule = default("");
        *.forwarding = this.forwarding;
        *.multicastForwarding = this.multicastForwarding;
        *.interfaceTableModule = default(absPath(this.interfaceTableModule));
        *.routingTableModule = default(absPath(".routingTable"));
        *.ipv6NeighbourDiscoveryModule = default(absPath(".neighbourDiscovery"));
        *.icmpv6Module = default(absPath(".icmpv6"));
        *.mipv6Module = "";
        *.mldModule = "";
        @display("i=block/fork;bgb=${790 + 130 * (numExtraRpl > 1 ? numExtraRpl - 1 : 0)},480,#F8FBFC");
    gates:
        input ifIn;
        output ifOut;
        input transportIn;
        output transportOut;
    submodules:
        configurator: <default("Ipv6NodeConfigurator")> like IIpv6NodeConfigurator if typename != "" {
            @display("p=95,65;is=s");
        }
        routingTable: Ipv6RoutingTable {
            @display("p=95,205;is=s");
        }
        up: MessageDispatcher {
            @display("p=400,100;b=500,5");
        }
        rpl: Rpl if enableRpl {
            @display("p=690,${parent.numExtraRpl == 0 ? 200 : 150}");
        }
        rplExtra[numExtraRpl]: Rpl {
            @display("p=690,250,row,130");
        }
        icmpv6: LowpanIcmpv6 {
            @display("p=550,200");
        }
        lp: MessageDispatcher {
            @display("p=400,300;b=500,5");
        }
        neighbourDiscovery: LowpanIpv6NeighbourDiscovery {
            @display("p=250,400");
        }
        ipv6: LowpanIpv6 {
            @display("p=400,400");
        }
    connections:
        transportIn --> up.in++;
        transportOut <-- up.out++;
        up.out++ --> lp.in++;
        up.in++ <-- lp.out++;
        up.out++ --> icmpv6.transportIn;
        up.in++ <-- icmpv6.transportOut;
        if enableRpl {
            rpl.out --> icmpv6.rplIn;
            icmpv6.rplOut --> rpl.in;
        }
        for i=0..numExtraRpl-1 {
            rplExtra[i].out --> icmpv6.rplExtraIn++;
            icmpv6.rplExtraOut++ --> rplExtra[i].in;
        }
        icmpv6.ipv6Out --> lp.in++;
        icmpv6.ipv6In <-- lp.out++;
        lp.out++ --> ipv6.transportIn;
        lp.in++ <-- ipv6.transportOut;
        neighbourDiscovery.ipv6Out --> ipv6.ndIn;
        neighbourDiscovery.ipv6In <-- ipv6.ndOut;
        ipv6.queueOut --> ifOut;
        ipv6.queueIn <-- ifIn;
}
