// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __INET_LOWPANIPHCCODEC_H
#define __INET_LOWPANIPHCCODEC_H

#include "miot/linklayer/lowpan/wire/LowpanAddress.h"
#include "miot/linklayer/lowpan/LowpanContextTable.h"
#include "miot/linklayer/lowpan/LowpanIphcHeader_m.h"
#include "inet/networklayer/ipv6/Ipv6Header_m.h"

namespace inet { namespace lowpan {

class INET_API LowpanIphcCodec
{
  public:
    static int getInlineLength(const LowpanIphcHeader& header);
    static Ptr<const LowpanIphcHeader> encode(const Ipv6Header& ipv6,
            const LowpanAddress& source, const LowpanAddress& destination, bool udpNhc = false,
            const LowpanContextTable *contexts = nullptr, simtime_t now = SIMTIME_ZERO,
            const Ipv6Header *encapsulating = nullptr);
    static Ptr<Ipv6Header> decode(const LowpanIphcHeader& header, int originalSize,
            const LowpanAddress& source, const LowpanAddress& destination, bool udpNhc = false,
            const LowpanContextTable *contexts = nullptr, simtime_t now = SIMTIME_ZERO,
            const Ipv6Header *encapsulating = nullptr);
};

} } // namespace inet::lowpan
#endif
