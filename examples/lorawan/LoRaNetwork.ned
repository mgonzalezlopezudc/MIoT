// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.examples.lorawan;

import inet.networks.base.NetworkBase;
import inet.physicallayer.wireless.common.medium.RadioMedium;
import miot.applications.lorawan.*;

network LoRaNetwork extends NetworkBase
{
    parameters:
        int devices = default(1);
        int peers = default(0);
        double returnDelay @unit(s) = default(10ms);
        double extraDelay @unit(s) = default(0s);
        double reportA @unit(s) = default(10ms);
        double reportB @unit(s) = default(10ms);
        double offsetA @unit(s) = default(0s);
        double offsetB @unit(s) = default(0s);
        // NetworkBase stacks every gateless device below the configurator.
        // Keep the NED grid for the radio-only devices and peers.
        @class(::inet::Module);
        visualizer.typename = "";
        @display("bgb=1010,485,#F8FBFC");
        @figure[divider](type=line; points=195,25,195,460; lineColor=#BCD0DB; zIndex=-1);
        @figure[field](type=rectangle; pos=216,35; size=388,415; cornerRadius=16; fillColor=#E5F3EE; lineColor=#C6E3D8; zIndex=-2);
        @figure[backhaul](type=rectangle; pos=680,35; size=300,415; cornerRadius=16; fillColor=#E6F0F8; lineColor=#CBDDEB; zIndex=-2);
    submodules:
        radioMedium: RadioMedium { @display("p=100,155;is=s"); }
        device[devices]: LoRaDevice { mac.firstChannel = default(0); @display("p=${410 - 45 * (parent.devices <= 4 ? parent.devices - 1 : 3)},${parent.devices <= 4 ? 235 : 130},matrix,4,91,112"); }
        peer[peers]: LoRaPeer { mobility.initialX = 50m; @display("p=410,78,row,100;i=miot/radio"); }
        gatewayA: LoRaGateway {
            forwarder.gatewayId = 0;
            forwarder.serverAddress = "server%ppp0";
            forwarder.clockOffset = parent.offsetA;
            @display("p=755,130;i=miot/gateway");
        }
        gatewayB: LoRaGateway {
            forwarder.gatewayId = 1;
            forwarder.serverAddress = "server%ppp1";
            forwarder.clockOffset = parent.offsetB;
            @display("p=755,335;i=miot/gateway");
        }
        server: LoRaServer {
            networkServer.returnA = parent.returnDelay;
            networkServer.returnB = parent.returnDelay;
            networkServer.offsetA = parent.offsetA;
            networkServer.offsetB = parent.offsetB;
            @display("p=910,232;i=miot/broker");
        }
    connections:
        // At 100 Mbps, 7 PPP + 20 IPv4 + 8 UDP + 20 metadata + 25/14 radio octets.
        gatewayA.pppg$o++ --> ned.DatarateChannel { datarate = 100Mbps; delay = parent.reportA - 6400ns; } --> server.pppg$i++;
        gatewayA.pppg$i++ <-- ned.DatarateChannel { datarate = 100Mbps; delay = parent.returnDelay + parent.extraDelay - 5520ns; } <-- server.pppg$o++;
        gatewayB.pppg$o++ --> ned.DatarateChannel { datarate = 100Mbps; delay = parent.reportB - 6400ns; } --> server.pppg$i++;
        gatewayB.pppg$i++ <-- ned.DatarateChannel { datarate = 100Mbps; delay = parent.returnDelay + parent.extraDelay - 5520ns; } <-- server.pppg$o++;
}
