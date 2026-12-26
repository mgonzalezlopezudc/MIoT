// SPDX-License-Identifier: LGPL-3.0-or-later

package miot.applications.lwm2m;

import miot.applications.coap.CoapClient;

// Factory or bootstrapped management account with application-level Queue Mode.
simple LwM2mClient extends CoapClient
{
    parameters:
        @class(LwM2mClient);
        numRequests = 0;
        string endpointName = default("node7");
        string bootstrapAddress = default("");
        int bootstrapPort = default(5783);
        string observerAddress = default(""); // optional read-only Device account, UDP
        int observerServerId = default(2);
        int shortServerId = default(1);
        int securityServerId = default(shortServerId);
        string manufacturer = default("MIoT");
        int lifetime @unit(s) = default(300s);
        double refreshMargin @unit(s) = default(30s);
        bool autoRefresh = default(true);
        bool queueMode = default(false);
        double wakeAfter @unit(s) = default(-1s); // from first Created
        double sendAfter @unit(s) = default(-1s);
        double deregisterAfter @unit(s) = default(-1s);
        double readDelay @unit(s) = default(0s);
        xml batteryTrace = default(xml("<trace/>"));
        int firmwareCapacity @unit(B) = default(65536B);
        double installTime @unit(s) = default(2s);
        bool failIntegrity = default(false);
        bool failInstall = default(false);
}
