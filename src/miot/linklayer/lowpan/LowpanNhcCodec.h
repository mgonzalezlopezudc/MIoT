// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __INET_LOWPANNHCCODEC_H
#define __INET_LOWPANNHCCODEC_H

#include "inet/common/packet/Packet.h"
#include "miot/linklayer/lowpan/LowpanIphcCodec.h"

namespace inet { namespace lowpan {

// Header-only transformation: payload views and their region tags stay with the caller.
class INET_API LowpanNhcCodec
{
  public:
    struct Result {
        Ptr<const Chunk> header;
        int originalLength = 0;
        int encodedLength = 0;
    };
    static Result encode(const Packet& packet, const LowpanAddress& source,
            const LowpanAddress& destination, const LowpanContextTable *contexts, simtime_t now);
    static Result decode(const Packet& packet, int originalSize, const LowpanAddress& source,
            const LowpanAddress& destination, const LowpanContextTable *contexts, simtime_t now);
};

} }
#endif
