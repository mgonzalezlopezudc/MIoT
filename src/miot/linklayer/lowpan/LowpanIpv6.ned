// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.linklayer.lowpan;

import inet.networklayer.ipv6.Ipv6;

simple LowpanIpv6 extends Ipv6
{
    parameters:
        string rplMplGroup = default(""); // Optional scope-3 UDP multicast flood over an RPL network
        @class(LowpanIpv6);
}
