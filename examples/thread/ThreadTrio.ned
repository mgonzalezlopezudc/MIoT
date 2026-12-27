// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.examples.thread;

import inet.node.inet.StandardHost;
import miot.linklayer.lowpan.LowpanNativeLinkDomain;
import inet.physicallayer.wireless.ieee802154.packetlevel.Ieee802154NarrowbandScalarRadioMedium;

// One extra peer competes as a parent or for a slot in the child table.
network ThreadTrio
{
    submodules:
        radioMedium: Ieee802154NarrowbandScalarRadioMedium;
        domain: LowpanNativeLinkDomain;
        node[3]: StandardHost;
}
