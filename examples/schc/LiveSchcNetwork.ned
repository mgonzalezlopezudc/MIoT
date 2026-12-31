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
        // Request one more Class A exchange after a fragmented uplink is acknowledged.
        bool pollAfterUplink = default(false);
        bool ackEachWindow = default(false);
        double retransmissionTime @unit(s) = default(12h);
        double receiverInactivity @unit(s) = default(12h);
        int opportunityFactor = default(2);
        int dropFinalAcks = default(0);
        bool downlink = default(false);
        bool fragmentDownlink = default(false);
        double gatewayInactivity @unit(s) = default(36h);
        string rules = default("");
        // Optional RFC 9011 §5.3 pair for rule 30. Use synthetic values only.
        string iidDevEui = default("");
        string iidAppSKey = default("");
        // One provisioned replacement for the specified over-the-air activation.
        string iidNextAppSKey = default("");
        int iidNextJoinNonce = default(0);
        @signal[schcDeviceAddressChanged](type=string);
        @display("i=block/source");
    gates:
        input in;
        output out;
        input ipIn;
        output ipOut;
        // One accepted LoRaWAN multicast group per gate, carrying PortData.
        input multicastIn[];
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
        // Optional RFC 9011 §5.3 pair for rule 30. Use synthetic values only.
        string iidDevEui = default("");
        string iidAppSKey = default("");
        // One provisioned replacement for the specified over-the-air activation.
        string iidNextAppSKey = default("");
        int iidNextJoinNonce = default(0);
        @signal[schcDeviceAddressChanged](type=string);
        @display("i=block/sink");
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
        string iidSourceModule = default(""); // Path to the local SCHC session event source
        int localPort;
        int peerPort;
        string payload = default("000102030405060708090a0b");
        double startTime @unit(s) = default(1s);
        @display("i=block/socket");
    gates: input socketIn; output socketOut;
}
module LiveDevice {
    parameters:
        @networkNode;
        @display("i=miot/temperature;bgb=445,330,#F8FBFC");
    gates: input ipIn; output ipOut; input multicastIn[];
    submodules:
        mobility: StationaryMobility { @display("p=95,85"); }
        sensor: LiveSensor { @display("p=295,55"); }
        mac: ClassAMac { @display("p=295,155"); }
        radio: LoRaRadio {
            initialRadioMode = "sleep";
            switchingTimes = default("ms 0 0 0 0 0 0 0 1 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0");
            @display("p=295,255;i=miot/radio");
        }
    connections allowunconnected:
        for i=0..sizeof(multicastIn)-1 {
            multicastIn[i] --> sensor.multicastIn++;
        }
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
        networkServer: LoRaNetworkServer { @display("p=855,70"); }
        joinService: LoRaJoinService { @display("p=125,200;is=s"); }
        sink: LiveSink { @display("p=680,70"); }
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
        @display("bgb=970,420,#F8FBFC");
        @figure[divider](type=line; points=195,25,195,395; lineColor=#BCD0DB; zIndex=-1);
        @figure[field](type=rectangle; pos=215,38; size=245,344; cornerRadius=16; fillColor=#E5F3EE; lineColor=#C6E3D8; zIndex=-2);
        @figure[backhaul](type=rectangle; pos=540,38; size=395,344; cornerRadius=16; fillColor=#E6F0F8; lineColor=#CBDDEB; zIndex=-2);
    submodules:
        radioMedium: RadioMedium { @display("p=100,155;is=s"); }
        device[deviceCount]: LiveDevice { mac.firstChannel = 0; @display("p=410,120,col,160;i=miot/temperature"); }
        source: StandardHost { @display("p=275,120;i=miot/display"); }
        source2: StandardHost if deviceCount > 1 { @display("p=275,280;i=miot/display"); }
        destination: StandardHost { @display("p=870,200;i=miot/display"); }
        gatewayA: LoRaGateway { forwarder.gatewayId = 0; forwarder.serverAddress = "server%ppp0"; forwarder.clockOffset = parent.offsetA; @display("p=605,120;i=miot/gateway"); }
        gatewayB: LoRaGateway { forwarder.gatewayId = 1; forwarder.serverAddress = "server%ppp1"; forwarder.clockOffset = parent.offsetB; @display("p=605,280;i=miot/gateway"); }
        server: LiveServer { networkServer.returnA = parent.returnDelay; networkServer.returnB = parent.returnDelay; networkServer.offsetA = parent.offsetA; networkServer.offsetB = parent.offsetB; @display("p=745,200;i=miot/broker"); }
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
