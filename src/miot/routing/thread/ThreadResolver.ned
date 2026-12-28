// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.routing.thread;

import miot.applications.coap.CoapEndpointBase;

// One outstanding ML-EID lookup per router, with a bounded data queue.
simple ThreadResolver extends CoapEndpointBase
{
    parameters:
        @class(ThreadResolver);
        localPort = 61631;
        timeToLive = default(8);
        string mleModule = default("^.app[0]");
        string interfaceModule = default("^.wlan[0]");
        int targetId = default(1);
        double firstProbe @unit(s) = default(-1s);
        double probeInterval @unit(s) = default(1s);
        string payloadSizes = default("12 12");
        double lookupLifetime @unit(s) = default(750ms);
        double cacheLifetime @unit(s) = default(4s);
        double notifyDelay @unit(s) = default(80ms);
        int scriptedAge = default(-1); // Seconds, negative reads the live child entry.
        int dataHopLimit = default(32);
}
