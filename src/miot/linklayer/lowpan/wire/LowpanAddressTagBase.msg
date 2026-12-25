// SPDX-License-Identifier: LGPL-3.0-or-later

import inet.common.INETDefs;
import inet.common.TagBase;
import miot.linklayer.lowpan.wire.LowpanAddress;

namespace inet;

// Native identities; never compatibility MacAddress aliases or surrogate wire fields.
class LowpanAddressTagBase extends TagBase
{
    LowpanAddress srcAddress;
    LowpanAddress destAddress;
    uint16_t srcPanId = 0xffff;
    uint16_t destPanId = 0xffff;
}

class LowpanAddressReq extends LowpanAddressTagBase
{
}

class LowpanAddressInd extends LowpanAddressTagBase
{
}
