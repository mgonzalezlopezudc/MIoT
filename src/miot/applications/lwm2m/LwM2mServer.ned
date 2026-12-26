// SPDX-License-Identifier: LGPL-3.0-or-later

package miot.applications.lwm2m;

import miot.applications.coap.CoapClient;

// Command offsets are measured from acceptance of Register.
simple LwM2mServer extends CoapClient
{
    parameters:
        @class(LwM2mServer);
        @signal[queueWait](type=simtime_t);
        @statistic[queueWait](unit=s; record=stats,vector; interpolationmode=none);
        numRequests = 0;
        localPort = default(dtlsModule != "" ? 5684 : 5683);
        bool bootstrap = default(false);
        int queueCapacity = default(16);
        xml commands = default(xml("<commands/>"));
}
