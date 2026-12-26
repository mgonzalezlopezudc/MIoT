// SPDX-License-Identifier: LGPL-3.0-or-later

package miot.applications.lwm2m;

// A separate provisioning service with an independent CoAP endpoint.
simple LwM2mBootstrapServer extends LwM2mServer
{
    parameters:
        @class(LwM2mServer);
        bootstrap = true;
        localPort = default(5783);
}
