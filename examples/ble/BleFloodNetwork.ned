// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.examples.ble;

import miot.applications.ble.BleMeshFlood;

network BleFloodNetwork
{
    submodules:
        node[3]: BleMeshFlood {
            parameters:
                address = index + 1;
        }
    connections:
        node[0].out++ --> { delay = 1ms; } --> node[1].in++;
        node[1].out++ --> { delay = 1ms; } --> node[0].in++;
        node[1].out++ --> { delay = 1ms; } --> node[2].in++;
        node[2].out++ --> { delay = 1ms; } --> node[1].in++;
}
