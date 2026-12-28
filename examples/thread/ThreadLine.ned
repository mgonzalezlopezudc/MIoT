// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.examples.thread;

import inet.node.inet.StandardHost;
import miot.linklayer.lowpan.LowpanNativeLinkDomain;
import inet.physicallayer.wireless.ieee802154.packetlevel.Ieee802154NarrowbandScalarRadioMedium;

// Node 0 is the child. Nodes 1 through 3 are routers.
network ThreadLine
{
    submodules:
        radioMedium: Ieee802154NarrowbandScalarRadioMedium;
        domain: LowpanNativeLinkDomain;
        node[4]: StandardHost;
}
