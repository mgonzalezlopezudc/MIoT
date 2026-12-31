// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.applications.lorawan;

import inet.node.inet.StandardHost;
import inet.mobility.static.StationaryMobility;
import inet.power.contract.IEnergyStorage;
import miot.physicallayer.wireless.lora.LoRaRadio;
import miot.linklayer.lorawan.ClassAMac;

moduleinterface ILoRaSink
{
    gates:
        input in;
}

moduleinterface ILoRaSensor extends ILoRaSink
{
    gates:
        output out;
}

simple LoRaApplication like ILoRaSink
{
    parameters:
        @class(LoRaApplication);
        @display("i=block/app");
    gates:
        input in;
}

simple LoRaSensor extends LoRaApplication like ILoRaSensor
{
    parameters:
        @class(LoRaSensor);
        double startTime @unit(s) = default(1s);
        double interval @unit(s) = default(8s);
        int count = default(1);
        int port = default(10);
        string payload = default("000102030405060708090a0b");
        bool confirmed = default(false);
    gates:
        output out;
}

module LoRaDevice
{
    parameters:
        @networkNode;
        @display("i=miot/temperature;bgb=445,330,#F8FBFC");
    submodules:
        mobility: StationaryMobility { @display("p=95,85"); }
        energyStorage: <default("")> like IEnergyStorage if typename != "" { @display("p=95,210"); }
        sensor: <default("LoRaSensor")> like ILoRaSensor { @display("p=295,55"); }
        mac: ClassAMac { @display("p=295,155"); }
        radio: LoRaRadio {
            initialRadioMode = "sleep";
            switchingTimes = default("ms 0 0 0 0 0 0 0 1 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0");
            @display("p=295,255;i=miot/radio");
        }
    connections allowunconnected:
        sensor.out --> mac.appIn;
        sensor.in <-- mac.appOut;
        mac.radioOut --> radio.upperLayerIn;
        mac.radioIn <-- radio.upperLayerOut;
}

simple LoRaSource
{
    parameters:
        @class(LoRaSource);
        string script; // Repeated tuples of start time, Hz, DR and hex PHYPayload
        double power @unit(dBm) = default(16dBm);
        bool downlink = default(true);
        @display("i=block/source");
    gates:
        output out;
}

module LoRaPeer
{
    parameters:
        @networkNode;
        @display("i=miot/radio;bgb=415,235,#F8FBFC");
    submodules:
        mobility: StationaryMobility { @display("p=90,100"); }
        source: LoRaSource { @display("p=280,55"); }
        radio: LoRaRadio { initialRadioMode = "transmitter"; @display("p=280,155;i=miot/radio"); }
    connections allowunconnected:
        source.out --> radio.upperLayerIn;
}

simple LoRaForwarder
{
    parameters:
        @class(LoRaForwarder);
        int gatewayId;
        string serverAddress;
        string channels = default("868100000 868300000 868500000");
        int demodulators = default(8);
        bool halfDuplex = default(true);
        double preparation @unit(s) = default(10ms);
        double clockOffset @unit(s) = default(0s);
        double power @unit(dBm) = default(16dBm);
        double noiseFloor @unit(dBm) = default(-117dBm);
        int fadeCommand = default(0); // One-based downlink ordinal, zero disables
        int corruptCommand = default(0);
        int loseReport = default(0);
        @display("i=block/dispatch");
    gates:
        input radioIn[];
        output radioOut;
        input socketIn;
        output socketOut;
}

module LoRaGateway extends StandardHost
{
    parameters:
        int chains = default(3);
        mobility.typename = "StationaryMobility";
        @display("i=miot/gateway;bgb=1450,1125");
        @figure[receivers](type=rectangle; pos=1270,12; size=160,550; cornerRadius=16; fillColor=#E6F0F8; lineColor=#CBDDEB; zIndex=-1);
    submodules:
        radio[chains]: LoRaRadio {
            initialRadioMode = "transceiver";
            @display("p=1350,90,col,135;i=miot/radio");
        }
        forwarder: LoRaForwarder { @display("p=1150,70"); }
    connections allowunconnected:
        for i=0..chains-1 {
            radio[i].upperLayerOut --> forwarder.radioIn++;
        }
        forwarder.radioOut --> radio[0].upperLayerIn;
        forwarder.socketOut --> at.in++;
        forwarder.socketIn <-- at.out++;
}

simple LoRaJoinService
{
    parameters:
        @class(LoRaJoinService);
        int joinEui = default(1);
        int deviceEui = default(2);
        int lastDevNonce = default(-1);
        int nextJoinNonce = default(0);
        int offset = default(0);
        int delay = default(1);
        int rx2Rate = default(0);
        string channelList = default("");
        @display("i=block/control");
}

simple LoRaNetworkServer
{
    parameters:
        @class(LoRaNetworkServer);
        int address = default(0x26011bad);
        int devices = default(1); // ABP sessions with consecutive addresses
        int networkKey = default(1);
        int applicationKey = default(2);
        int rootKey = default(3);
        int nextUp = default(0);
        int nextDown = default(0);
        int nbTrans = default(1);
        bool acknowledge = default(true);
        bool adaptive = default(false);
        int replyCount = default(1);
        string reply = default("a5");
        int replyPort = default(11);
        bool confirmed = default(false);
        string commands = default("");
        bool portZero = default(false);
        double collection @unit(s) = default(20ms);
        double decision @unit(s) = default(5ms);
        double skew @unit(s) = default(1ms);
        double retention @unit(s) = default(10s);
        int groupLimit = default(256);
        bool applicationDownlink = default(false);
        bool sessionNotifications = default(false);
        double applicationQueueLifetime @unit(s) = default(30s);
        int applicationQueueLimit = default(16);
        double preparation @unit(s) = default(10ms);
        double linkRate @unit(bps) = default(100Mbps);
        double offsetA @unit(s) = default(0s);
        double offsetB @unit(s) = default(0s);
        double returnA @unit(s) = default(10ms);
        double returnB @unit(s) = default(10ms);
        double busyStartA @unit(s) = default(0s);
        double busyEndA @unit(s) = default(0s);
        double busyStartB @unit(s) = default(0s);
        double busyEndB @unit(s) = default(0s);
        double dutyA = default(1);
        double dutyB = default(1);
        @display("i=block/server");
    gates:
        input socketIn;
        output socketOut;
        output applicationOut;
        input applicationIn;
}

module LoRaServer extends StandardHost
{
    submodules:
        networkServer: LoRaNetworkServer { @display("p=855,70"); }
        joinService: LoRaJoinService { @display("p=125,200;is=s"); }
        sink: <default("LoRaApplication")> like ILoRaSink { @display("p=680,70"); }
    connections allowunconnected:
        networkServer.socketOut --> at.in++;
        networkServer.socketIn <-- at.out++;
        networkServer.applicationOut --> sink.in;
}
