// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.routing.thread;
import inet.applications.contract.IApp;

// Deliberately unsecured provisioning exchange for the simulation profile.
simple ThreadCommissioning like IApp
{
    parameters:
        @class(ThreadCommissioning);
        @lifecycleSupport;
        string role @enum("commissioner", "joiner");
        string interfaceModule = default("^.wlan[0]");
        string mleModule = default("^.app[0]");
        int joinerId = default(1);
        int context = default(1);
        int activeSeconds = default(1);
        string networkName = default("MIoT");
        double startTime @unit(s) = default(300ms);
        @display("i=block/control");
    gates:
        input socketIn @labels(UdpCommand/up);
        output socketOut @labels(UdpCommand/down);
}
