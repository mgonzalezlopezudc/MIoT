// SPDX-License-Identifier: LGPL-3.0-or-later

import inet.common.INETDefs;

cplusplus {{
#include "miot/linklayer/lowpan/wire/LowpanAddress.h"
}}

namespace inet;

class LowpanAddress
{
    @existingClass;
    @opaque;
    @toString(.str());
    @fromString(LowpanAddress($));
}
