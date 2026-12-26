//
// Copyright (C) 2026 OpenSim Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

package miot.applications.lwm2m;

import inet.applications.contract.IApp;
import miot.transportlayer.contract.IDtls;

module LwM2mDtlsServer like IApp
{
    parameters:
        @application;
        @display("i=block/app");
    gates:
        input socketIn;
        output socketOut;
    submodules:
        dtls: <default("Dtls")> like IDtls {
            localPort = default(5684);
            @display("p=200,280");
        }
        coap: LwM2mServer {
            dtlsModule = "^.dtls";
            @display("p=200,150");
        }
    connections allowunconnected:
        socketIn --> dtls.socketIn;
        dtls.socketOut --> socketOut;
}
