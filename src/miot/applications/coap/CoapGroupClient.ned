// Copyright (C) 2026 OpenSim Ltd.
// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.applications.coap;
simple CoapGroupClient extends CoapEndpointBase
{
    parameters:
        @class(CoapGroupClient);
        string groupAddress;
        int groupPort = default(5683);
        string method @enum("GET","PUT","POST","DELETE") = default("GET");
        string body = default("");
        string requestUri = default("/");
        double startTime @unit(s) = default(1s);
        @signal[groupResponse](type=long);
        @statistic[groupResponse](title="distinct group responders"; source=groupResponse; record=count,sum; interpolationmode=none);
}
