// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.applications.mqtt;
import inet.common.SimpleModule;
import inet.applications.contract.IApp;

// MQTT 3.1.1 and MQTT 5.0 broker with in-memory sessions. Broker crash loses stored state.
simple MqttBroker extends SimpleModule like IApp
{
    parameters:
        @class(MqttBroker);
        int receiveMaximum = default(65535);
        int maximumPacketSize @unit(B) = default(268435460B);
        int topicAliasMaximum = default(0);
        string authenticationMethod = default(""); // "MIoT-Echo" is a simulation of message timing only
        string serverReference = default(""); // Nonempty redirects level 5 connections to host:port
        string responseInformation = default("");
        int maximumSubscriptionQos = default(2);
        string deniedFilter = default(""); // Exact level 5 filter to refuse
        string silentRefusalClient311 = default(""); // Exact ClientId refused without an applicable CONNACK code
        string transientFailureTopic311 = default(""); // Fail the first level 4 inbound PUBLISH on this exact topic, once per broker instance
        string deniedPublishTopic311 = default(""); // Close a publisher not authorized for this exact topic
        bool acceptLevel5 = default(false);
        int serverKeepAlive @unit(s) = default(-1s); // -1 keeps the client's value
        string localAddress = default(""); // Empty listens on all local addresses.
        int localPort = default(1883); // TCP port, 1..65535.
        string userName = default(""); // Empty accepts anonymous clients.
        string password = default(""); // Exact comparison; no cryptographic authentication.
        double connectTimeout @unit(s) = default(5s); // Positive timeout to receive CONNECT.
        double stopOperationTimeout @unit(s) = default(5s);
        @lifecycleSupport;
        @signal[packetSentToLower](type=inet::Packet);
        @signal[packetReceivedFromLower](type=inet::Packet);
        @signal[connectionChanged](type=long);
        @display("i=block/dispatch");
    gates:
        input socketIn @labels(TcpCommand/up);
        output socketOut @labels(TcpCommand/down);
}
