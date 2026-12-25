// SPDX-License-Identifier: LGPL-3.0-or-later
//
package miot.physicallayer.wireless.ieee802154.packetlevel;

import inet.physicallayer.wireless.ieee802154.packetlevel.Ieee802154NarrowbandTransmitter;

// Fixed selected-profile airtime with an observable encoded SHR/PHR view.
module Ieee802154StandardTransmitter extends Ieee802154NarrowbandTransmitter
{
    parameters:
        @class(Ieee802154StandardTransmitter);
}
