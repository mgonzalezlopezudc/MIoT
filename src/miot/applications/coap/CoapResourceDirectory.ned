// Copyright (C) 2026 OpenSim Ltd.
// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.applications.coap;
// Bounded RFC 9176 registration and resource-lookup profile.
simple CoapResourceDirectory extends CoapServer
{
    parameters:
        @class(CoapResourceDirectory);
        int maxRegistrations = default(64);
        int maxRegistrationBytes @unit(B) = default(1024B);
}
