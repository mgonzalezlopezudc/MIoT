// Copyright (C) 2026 OpenSim Ltd.
// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.applications.coap;

// UDP proxy for individual requests, blocks and observations, see examples/coap/README.md.
simple CoapProxy extends CoapEndpointBase
{
    parameters:
        @class(CoapProxy);
        localPort = default(5683);
        bool forwardMode = default(false);
        string upstreamAddress = default("");
        int upstreamPort = default(5683);
        bool cacheEnabled = default(true);
        int maxUploadClients = default(1024); // distinct Block1 endpoints per proxy lifetime between stops
        int maxCacheEntries = default(64);
}
