// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.applications.udp;

import inet.applications.udpapp.UdpBasicApp;

// Conservative sender for a single IPv6 destination without extension headers.
// The user supplies the destination reassembly limit. messageLength
// includes INET's eight-byte application header and can be 8..65527 B.
simple AssuredIpv6UdpApp extends UdpBasicApp
{
    parameters:
        @class(::inet::miot::AssuredIpv6UdpApp);
        int assuredReassemblySize @unit(B) = default(1500B); // IPv6 packet including IPv6 and UDP headers
        @signal[packetSuppressed](type=long);
}
