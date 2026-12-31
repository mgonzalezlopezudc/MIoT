// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.routing.rpl;

import inet.common.SimpleModule;

// One global RPL instance on one IEEE 802.15.4 interface.
simple Rpl extends SimpleModule
{
    parameters:
        string interfaceTableModule;
        string routingTableModule;
        string interfaceName = default("wlan0");
        bool root = default(false);
        int instanceId = default(0);
        string dodagId = default(""); // Optional root address to select when several advertise the instance
        int mode = default(0); // 0 upward only, 1 non-storing, 2 storing, 3 storing with multicast
        string multicastGroup = default(""); // one configured realm-local multicast group
        string objective = default("OF0"); // OF0 or MRHOF
        int rankFactor = default(1); // OF0 only, 1..4 across all links of this instance
        bool recoverStaleRoutes = default(false); // storing mode forwarding errors
        bool use6LoRH = default(false); // root setting, propagated in DIO
        bool useRpi23 = default(false); // RFC 9008 option type, independent of compression
        int cmprI = default(0); // RH3 prefix octets omitted for intermediate addresses
        int cmprE = default(0); // RH3 prefix octets omitted for the final address
        int initialVersion = default(240);
        int intervalMin = default(7); // exponent, in milliseconds
        int intervalDoublings = default(3);
        int redundancy = default(0); // zero disables suppression
        int maxNeighbors = default(16);
        int maxTargets = default(64);
        int lifetime = default(12); // 1..254 lifetime units
        int lifetimeUnit = default(1); // seconds
        bool proxyEdar = default(false); // root and border router are colocated
        int switchThreshold = default(192); // in units of 1/128 ETX
        double startDelay @unit(s) = default(10ms);
        double probeInterval @unit(s) = default(1s);
        double parentLifetime @unit(s) = default(4s);
        double repairAt @unit(s) = default(-1s);
        double ackTimeout @unit(s) = default(500ms);
        @class(Rpl);
        @display("i=block/routing");
        @signal[parentChanged](type=Rpl);
        @signal[rankChanged](type=long);
        @statistic[rank](source=rankChanged; record=vector; interpolationmode=sample-hold);
    gates:
        input in;
        output out;
}
