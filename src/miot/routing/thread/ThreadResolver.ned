// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.routing.thread;

import miot.applications.coap.CoapEndpointBase;

// One outstanding ML-EID lookup per router, with a bounded data queue.
simple ThreadAddressService extends CoapEndpointBase
{
    parameters:
        @class(ThreadAddressService);
        localPort = 61631;
        timeToLive = default(8);
        string mleModule = default("^.app[0]");
        string interfaceModule = default("^.wlan[0]");
        double lookupLifetime @unit(s) = default(750ms);
        double cacheLifetime @unit(s) = default(4s);
        double notifyDelay @unit(s) = default(80ms);
}

// Example traffic generator and scripted notification age.
simple ThreadResolver extends ThreadAddressService
{
    parameters:
        @class(ThreadResolver);
        int targetId = default(1);
        double firstProbe @unit(s) = default(-1s);
        double probeInterval @unit(s) = default(1s);
        string payloadSizes = default("12 12");
        int scriptedAge = default(-1); // Seconds, negative reads the live child entry.
        int dataHopLimit = default(32);
        string getSchedule = default(""); // Groups of start (s), endpoint ID, count and spacing (s).
}

// A minimal CoAP resource on a mobile child.
simple ThreadResource extends CoapEndpointBase
{
    parameters:
        @class(ThreadResource);
        localPort = 5683;
        string mleModule = default("^.app[0]");
        string interfaceModule = default("^.wlan[0]");
}
