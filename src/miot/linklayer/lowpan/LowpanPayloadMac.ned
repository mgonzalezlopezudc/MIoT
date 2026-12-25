// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.linklayer.lowpan;

import inet.linklayer.ieee802154.Ieee802154Mac;

module LowpanPayloadMac extends Ieee802154Mac
{
    parameters:
        string upperLayerProtocol = default(""); // Empty selects legacy EtherType dispatch.
        @class(LowpanPayloadMac);
}
