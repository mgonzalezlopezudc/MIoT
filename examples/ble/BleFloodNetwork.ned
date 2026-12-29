// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.examples.ble;

import miot.applications.ble.BleMeshFlood;

network BleFloodNetwork
{
    parameters:
        @display("bgb=610,190,#F8FBFC");
    submodules:
        node[3]: BleMeshFlood {
            parameters:
                address = index + 1;
                @display("p=105,85,row,200;i=miot/beacon");
        }
    connections:
        node[0].out++ --> { delay = 1ms; } --> node[1].in++;
        node[1].out++ --> { delay = 1ms; } --> node[0].in++;
        node[1].out++ --> { delay = 1ms; } --> node[2].in++;
        node[2].out++ --> { delay = 1ms; } --> node[1].in++;
}
