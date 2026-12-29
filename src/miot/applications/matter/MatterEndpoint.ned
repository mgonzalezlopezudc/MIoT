// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.applications.matter;

import inet.applications.contract.IApp;

// Preconfigured operational sessions on UDP port 5540.
// The session header and trailer model overhead only. Payloads are plaintext.
simple MatterEndpoint like IApp
{
    parameters:
        @class(MatterEndpoint);
        @lifecycleSupport;
        @signal[packetSent](type=inet::Packet);
        @signal[packetReceived](type=inet::Packet);
        @signal[onOff](type=bool);
        @statistic[onOff](record=vector);
        @display("i=block/app");
        string role @enum("controller","light");
        string localAddress;
        string peerAddress;
        string additionalSessions = default(""); // Light only: repeated peer localSessionId peerSessionId nextHop quadruples, up to 15.
        string discoveryModule = default(""); // DNS-SD browser, with peerAddress set to ::
        bool routeViaIp = default(false); // Let IPv6 select the egress interface for routed peers.
        string nextHopAddress = default(peerAddress); // Thread children send through their parent locator.
        bool resolvePeer = default(false); // Let the Thread address service choose the next hop.
        string interfaceModule = default("^.wlan[0]");
        int localSessionId = default(1);
        int peerSessionId = default(1);
        int endpoint = default(1);
        bool initiallyOn = default(false);
        string actions = default("read"); // Controller script, space-separated read/on/off/toggle.
        double startTime @unit(s) = default(5s);
        double interval @unit(s) = default(500ms); // From response to next request.
        double retryTimeout @unit(s) = default(300ms);
        int maxRetries = default(2);
        bool dropFirstResponse = default(false); // Suppress one light transmission before UDP.
    gates:
        input socketIn @labels(UdpCommand/up);
        output socketOut @labels(UdpCommand/down);
}
