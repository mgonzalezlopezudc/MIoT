// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.examples.schc;
import inet.networks.base.NetworkBase;
import inet.node.inet.StandardHost;
import inet.mobility.static.StationaryMobility;
import inet.physicallayer.wireless.common.medium.RadioMedium;
import miot.physicallayer.wireless.lora.LoRaRadio;
import miot.linklayer.lorawan.ClassAMac;
import miot.applications.lorawan.*;
import inet.applications.contract.IApp;

simple LiveSensor
{
    parameters:
        @class(::inet::schc::LiveSensor);
        bool uncompressed = default(false);
        bool fragmentation = default(false);
        bool ackEachWindow = default(false);
        double retransmissionTime @unit(s) = default(12h);
        double receiverInactivity @unit(s) = default(12h);
        int opportunityFactor = default(2);
        int dropFinalAcks = default(0);
        bool downlink = default(false);
        bool fragmentDownlink = default(false);
        double gatewayInactivity @unit(s) = default(36h);
        string rules = default("");
    gates:
        input in;
        output out;
        input ipIn;
        output ipOut;
}
simple LiveSink
{
    parameters:
        @class(::inet::schc::LiveSink);
        bool fragmentation = default(false);
        bool ackEachWindow = default(false);
        double inactivityTime @unit(s) = default(12h);
        double inactivityAfterExpiry @unit(s) = default(0s);
        int dropRegularAcks = default(0);
        int dropFinalDownlinkAcks = default(0);
        bool corruptDownlinkRcs = default(false);
        int dropRegular = default(0);
        bool corruptRcs = default(false);
        bool downlink = default(false);
        bool fragmentDownlink = default(false);
        double gatewayInactivity @unit(s) = default(36h);
        string rules = default("");
    gates:
        input in;
        output out;
        output ipOut;
        input ipIn;
}
simple LiveUdp like IApp {
    parameters:
        @class(::inet::schc::LiveUdp);
        bool sender = default(false);
        bool echo = default(false);
        double echoDelay @unit(s) = default(0s);
        int sendCount = default(1);
        double sendInterval @unit(s) = default(10s);
        string localAddress;
        string peerAddress;
        string secondPeerAddress = default("");
        int localPort;
        int peerPort;
        string payload = default("000102030405060708090a0b");
        double startTime @unit(s) = default(1s);
    gates: input socketIn; output socketOut;
}
module LiveDevice {
    parameters: @networkNode;
    gates: input ipIn; output ipOut;
    submodules:
        mobility: StationaryMobility;
        sensor: LiveSensor;
        mac: ClassAMac;
        radio: LoRaRadio {
            initialRadioMode = "sleep";
            switchingTimes = default("ms 0 0 0 0 0 0 0 1 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0");
        }
    connections allowunconnected:
        ipIn --> sensor.ipIn;
        sensor.ipOut --> ipOut;
        sensor.out --> mac.appIn;
        sensor.in <-- mac.appOut;
        mac.radioOut --> radio.upperLayerIn;
        mac.radioIn <-- radio.upperLayerOut;
}
module LiveServer extends StandardHost {
    gates: input ipIn; output ipOut;
    submodules:
        networkServer: LoRaNetworkServer;
        joinService: LoRaJoinService;
        sink: LiveSink;
    connections allowunconnected:
        networkServer.socketOut --> at.in++;
        networkServer.socketIn <-- at.out++;
        networkServer.applicationOut --> sink.in;
        sink.out --> networkServer.applicationIn;
        sink.ipOut --> ipOut;
        ipIn --> sink.ipIn;
}
network LiveSchcNetwork extends NetworkBase {
    parameters:
        int deviceCount = default(1);
        double returnDelay @unit(s) = default(10ms);
        double extraDelay @unit(s) = default(0s);
        double reportA @unit(s) = default(10ms);
        double reportB @unit(s) = default(10ms);
        double offsetA @unit(s) = default(0s);
        double offsetB @unit(s) = default(0s);
        visualizer.typename = "";
    submodules:
        radioMedium: RadioMedium;
        device[deviceCount]: LiveDevice { mac.firstChannel = 0; }
        source: StandardHost;
        source2: StandardHost if deviceCount > 1;
        destination: StandardHost;
        gatewayA: LoRaGateway { forwarder.gatewayId = 0; forwarder.serverAddress = "server%ppp0"; forwarder.clockOffset = parent.offsetA; }
        gatewayB: LoRaGateway { forwarder.gatewayId = 1; forwarder.serverAddress = "server%ppp1"; forwarder.clockOffset = parent.offsetB; }
        server: LiveServer { networkServer.returnA = parent.returnDelay; networkServer.returnB = parent.returnDelay; networkServer.offsetA = parent.offsetA; networkServer.offsetB = parent.offsetB; }
    connections:
        source.pppg$o++ --> ned.DatarateChannel { datarate = 100Mbps; } --> device[0].ipIn;
        source.pppg$i++ <-- ned.DatarateChannel { datarate = 100Mbps; } <-- device[0].ipOut;
        source2.pppg$o++ --> ned.DatarateChannel { datarate = 100Mbps; } --> device[1].ipIn if deviceCount > 1;
        source2.pppg$i++ <-- ned.DatarateChannel { datarate = 100Mbps; } <-- device[1].ipOut if deviceCount > 1;
        destination.pppg$o++ --> ned.DatarateChannel { datarate = 100Mbps; } --> server.ipIn;
        destination.pppg$i++ <-- ned.DatarateChannel { datarate = 100Mbps; } <-- server.ipOut;
        gatewayA.pppg$o++ --> ned.DatarateChannel { datarate = 100Mbps; delay = parent.reportA - 6400ns; } --> server.pppg$i++;
        gatewayA.pppg$i++ <-- ned.DatarateChannel { datarate = 100Mbps; delay = parent.returnDelay + parent.extraDelay - 5520ns; } <-- server.pppg$o++;
        gatewayB.pppg$o++ --> ned.DatarateChannel { datarate = 100Mbps; delay = parent.reportB - 6400ns; } --> server.pppg$i++;
        gatewayB.pppg$i++ <-- ned.DatarateChannel { datarate = 100Mbps; delay = parent.returnDelay + parent.extraDelay - 5520ns; } <-- server.pppg$o++;
}
