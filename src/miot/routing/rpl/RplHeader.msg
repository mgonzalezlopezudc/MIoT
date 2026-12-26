// SPDX-License-Identifier: LGPL-3.0-or-later
import inet.common.TagBase;
import inet.networklayer.icmpv6.Icmpv6Header;

namespace inet;

cplusplus {{
constexpr auto ICMPv6_RPL = static_cast<Icmpv6Type>(155);
}}

// Keep the original options (including unknown ones) for checksum verification.
class RplHeader extends Icmpv6Header
{
    type = ICMPv6_RPL;
    uint8_t code;
    uint8_t body[];
}

// Local adaptation request, reconstructed from the received dispatch at each hop.
class RplCompressed extends TagBase
{
}
