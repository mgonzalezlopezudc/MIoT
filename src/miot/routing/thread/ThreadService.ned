// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.routing.thread;

import inet.applications.contract.IApp;

// A single unsigned DNS UPDATE and DNS-SD PTR lookup over unicast UDP.
simple ThreadService like IApp
{
    parameters:
        @class(ThreadService);
        @lifecycleSupport;
        @signal[matterServiceAddress](type=string);
        string role @enum("registrar", "provider", "browser");
        string localAddress;
        string registrarAddress;
        bool multicastBrowse = default(false);
        string interfaceModule = default("^.wlan[0]");
        string instance = default("light");
        int servicePort = default(5540);
        double startTime @unit(s) = default(5s);
        double lease @unit(s) = default(60s);
        @display("i=block/app");
    gates:
        input socketIn @labels(UdpCommand/up);
        output socketOut @labels(UdpCommand/down);
}
