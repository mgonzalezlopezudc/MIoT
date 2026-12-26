// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __MIOT_LOWPANRPLCODEC_H
#define __MIOT_LOWPANRPLCODEC_H

#include "miot/linklayer/lowpan/LowpanNhcCodec.h"

namespace inet::lowpan {

// RFC 8138, native (non-tunneled) packets. The reassembly offsets still
// address the original datagram, including its expanded RPI and RH3.
class LowpanRplCodec
{
  public:
    struct Prefix {
        std::vector<std::pair<size_t, int>> entries; // offset and width of each address
        uint8_t flags = 0, instance = 0, high = 0, low = 0;
        size_t length = 0;
    };
    static bool parse(const std::vector<uint8_t>& bytes, Prefix& result);
    static LowpanNhcCodec::Result encode(const Packet& packet, const LowpanAddress& source,
            const LowpanAddress& destination, const LowpanContextTable *contexts, simtime_t now);
    static bool decode(Packet *packet, int originalSize, const LowpanAddress& source,
            const LowpanAddress& destination, const LowpanContextTable *contexts, simtime_t now, uint8_t optionType);
};

} // namespace inet::lowpan
#endif
