// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __MIOT_SIXTISCH_JOININFORMATION_H
#define __MIOT_SIXTISCH_JOININFORMATION_H

#include <optional>
#include "miot/linklayer/ieee802154/Ieee802154InformationElements.h"

namespace inet::sixtisch {

// RFC 9032 section 2. A received advertisement is a candidate for
// enrollment. It cannot confer authenticated network membership.
struct JoinInformation
{
    bool router = false;
    uint8_t priority = 127;
    uint16_t rankPriority = 0;
    uint8_t panPriority = 0;
    std::optional<uint64_t> interfaceId;
    std::string network;

    Ieee802154InformationElements::Payload encode() const
    {
        if (priority > 127 || rankPriority > 4095 || network.size() > 16)
            throw cRuntimeError("Invalid 6TiSCH Join Information field");
        // R, P, 3 reserved bits, 7-bit proxy priority and 12-bit rank priority.
        std::vector<uint8_t> bytes{2,uint8_t((router ? 0x80 : 0) | (interfaceId ? 0x40 : 0) | (priority >> 4)),
                uint8_t((priority << 4) | (rankPriority >> 8)),uint8_t(rankPriority),panPriority};
        if (interfaceId)
            for (int i = 7; i >= 0; --i)
                bytes.push_back(*interfaceId >> (8 * i));
        bytes.insert(bytes.end(),network.begin(),network.end());
        return {5,std::move(bytes)};
    }

    static std::optional<JoinInformation> decode(const Ieee802154InformationElements::Payload& ie)
    {
        auto& bytes = ie.content;
        if (ie.group != 5 || bytes.size() < 5 || bytes[0] != 2)
            return {};
        bool hasId = bytes[1] & 0x40;
        size_t first = hasId ? 13 : 5;
        if (bytes.size() < first || bytes.size() > first + 16)
            return {};
        JoinInformation info;
        info.router = bytes[1] & 0x80;
        info.priority = ((bytes[1] & 7) << 4) | (bytes[2] >> 4);
        info.rankPriority = ((bytes[2] & 15) << 8) | bytes[3];
        info.panPriority = bytes[4];
        if (hasId) {
            uint64_t value = 0;
            for (size_t i = 5; i < first; ++i)
                value = (value << 8) | bytes[i];
            info.interfaceId = value;
        }
        info.network.assign(bytes.begin() + first,bytes.end());
        return info;
    }
};

} // namespace inet::sixtisch
#endif
