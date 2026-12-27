// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.routing.thread;

import inet.applications.contract.IApp;

// One MLE candidate exchange over a preconfigured native IEEE 802.15.4 PAN.
// Neither role establishes an attachment or provides cryptographic security.
simple ThreadDiscovery like IApp
{
    parameters:
        @class(ThreadDiscovery);
        @lifecycleSupport;
        @signal[packetSent](type=inet::Packet);
        @signal[packetReceived](type=inet::Packet);
        @display("i=block/control");
        string role @enum("child","leader");
        string interfaceModule = default("^.wlan[0]");
        string linkDomainModule = default("^.^.domain");
        int context = default(1); // Shared simulation marker context.
        double startDelay @unit(s) = default(1s);
        double responseDelay @unit(s) = default(20ms);
        double responseWindow @unit(s) = default(750ms);
        int maxRequests = default(1);
    gates:
        input socketIn @labels(UdpCommand/up);
        output socketOut @labels(UdpCommand/down);
}
