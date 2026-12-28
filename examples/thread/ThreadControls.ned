// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.examples.thread;

import inet.node.inet.StandardHost;
import miot.linklayer.lowpan.LowpanNativeLinkDomain;
import inet.physicallayer.wireless.ieee802154.packetlevel.Ieee802154NarrowbandScalarRadioMedium;

// Node 0 moves between parents; 4 reuses its former ID; 5 is a control child.
network ThreadControls
{
    submodules:
        radioMedium: Ieee802154NarrowbandScalarRadioMedium;
        domain: LowpanNativeLinkDomain;
        node[6]: StandardHost;
}
