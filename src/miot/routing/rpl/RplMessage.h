// SPDX-License-Identifier: LGPL-3.0-or-later
#ifndef __MIOT_RPLMESSAGE_H
#define __MIOT_RPLMESSAGE_H

#include "miot/routing/rpl/RplHeader_m.h"
#include "inet/networklayer/contract/ipv6/Ipv6Address.h"

namespace inet::rpl {

inline uint8_t advance(uint8_t n) { return n == 127 ? 0 : n + 1; }

// RFC 6550 section 7.2. Compare an observation with the retained value
// of that counter. For an incomparable pair, rule 4 favors a witnessed
// increment (127 followed by 0). Otherwise keep the incumbent.
inline bool newer(int a, int b)
{
    if ((a < 128) != (b < 128))
        return a < 128 ? 256 + a - b <= 16 : 256 + b - a > 16;
    int difference = a - b;
    if (std::abs(difference) > 16)
        return a == advance(b);
    return difference > 0;
}

enum Code : uint8_t { DIS, DIO, DAO, DAO_ACK, DCO = 7, DCO_ACK = 8 };
// RFC 6554 section 4.2. Code 7 belongs to ICMPv6 Destination Unreachable.
constexpr auto SOURCE_ROUTE_ERROR = static_cast<Icmpv6DestUnav>(7);
constexpr int INFINITE_RANK = 65535;

// RFC 6550 section 6 subset. One /128 target per DAO, one transit parent.
struct RplMessage
{
    Code code;
    uint8_t instance = 0, version = 0, mode = 0, dtsn = 0;
    uint16_t rank = INFINITE_RANK;
    Ipv6Address dodag;
    uint8_t doublings = 0, intervalMin = 0, redundancy = 0;
    uint16_t minHop = 0, ocp = 0;
    uint8_t lifetime = 0, sequence = 0, pathSequence = 0, status = 0;
    uint16_t lifetimeUnit = 1;
    bool ack = false, external = false, proxy = false;
    std::vector<uint8_t> rovr;
    Ipv6Address target, parent;
    uint8_t predicates = 0, configurationFlags = 0;

    explicit RplMessage(Code code) : code(code) {}
    Ptr<RplHeader> encode() const;
    bool decode(const RplHeader& header);
};

} // namespace inet::rpl
#endif
