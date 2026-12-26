// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.applications.cojp;

import inet.applications.contract.IApp;

// RFC 9031 join exchange for one provisioned pledge. Modeled OSCORE tags
// and key values provide no confidentiality or cryptographic authentication.
simple CojpEndpoint like IApp
{
    parameters:
        @class(CojpEndpoint);
        @lifecycleSupport;
        @display("i=block/app");
        string role @enum("pledge","proxy","registrar");
        string macModule = default("^.wlan[0].mac");
        string proxyAddress = default(""); // Global IPv6 of the authorized proxy at the registrar.
        string registrarAddress = default(""); // Only the proxy resolves 6tisch.arpa.
        string pledgeId = default(""); // EUI-64 provisioned at the registrar.
        int contextGeneration = default(1); // Modeled PSK identity.
        int beaconKey = default(1);
        int dataKey = default(2);
        bool withholdResponse = default(false);
        double ackTimeout @unit(s) = default(10s);
        int maxRetransmit = default(4);
        double discoveryTimeout @unit(s) = default(10s);
        int readingPort = default(9999); // First ordinary UDP transmission after 6P ADD.
        @signal[packetSent](type=inet::Packet);
        @signal[packetReceived](type=inet::Packet);
    gates:
        input socketIn @labels(UdpCommand/up);
        output socketOut @labels(UdpCommand/down);
}
