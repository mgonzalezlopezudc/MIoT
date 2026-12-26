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
        visualizer.typename = "";
        @display("bgb=880,460");
    submodules:
        radioMedium: RadioMedium { @display("p=100,100"); }
        device[devices]: LoRaDevice { mac.firstChannel = default(0); @display("p=260,220,column,70"); }
        peer[peers]: LoRaPeer { mobility.initialX = 50m; @display("p=260,90,row,70"); }
        gatewayA: LoRaGateway {
            forwarder.gatewayId = 0;
            forwarder.serverAddress = "server%ppp0";
            forwarder.clockOffset = parent.offsetA;
            @display("p=492,120");
        }
        gatewayB: LoRaGateway {
            forwarder.gatewayId = 1;
            forwarder.serverAddress = "server%ppp1";
            forwarder.clockOffset = parent.offsetB;
            @display("p=492,320");
        }
        server: LoRaServer {
            networkServer.returnA = parent.returnDelay;
            networkServer.returnB = parent.returnDelay;
            networkServer.offsetA = parent.offsetA;
            networkServer.offsetB = parent.offsetB;
            @display("p=752,220;i=device/server");
        }
    connections:
        // At 100 Mbps, 7 PPP + 20 IPv4 + 8 UDP + 20 metadata + 25/14 radio octets.
        gatewayA.pppg$o++ --> ned.DatarateChannel { datarate = 100Mbps; delay = parent.reportA - 6400ns; } --> server.pppg$i++;
        gatewayA.pppg$i++ <-- ned.DatarateChannel { datarate = 100Mbps; delay = parent.returnDelay + parent.extraDelay - 5520ns; } <-- server.pppg$o++;
        gatewayB.pppg$o++ --> ned.DatarateChannel { datarate = 100Mbps; delay = parent.reportB - 6400ns; } --> server.pppg$i++;
        gatewayB.pppg$i++ <-- ned.DatarateChannel { datarate = 100Mbps; delay = parent.returnDelay + parent.extraDelay - 5520ns; } <-- server.pppg$o++;
}
