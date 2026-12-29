// Copyright (C) 2026 OpenSim Ltd.
// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.applications.coap;
simple CoapGroupServer extends CoapServer
{
    parameters:
        @class(CoapGroupServer);
        string groupAddress;
        double leisure @unit(s) = default(5s);
}
