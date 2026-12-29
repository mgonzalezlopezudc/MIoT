// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.linklayer.lowpan;

import inet.linklayer.base.MacProtocolBase;
import inet.linklayer.contract.IMacProtocol;

// Translates native 6LoWPAN queue operations into IEEE 802.15.4 DATA primitives.
simple LowpanManagedMac extends MacProtocolBase like IMacProtocol
{
    parameters:
        bool threadMode = default(false); // Select the installed short address for Thread.
        bool threadIndirectSupport = default(false); // Concurrent submissions for a Thread parent with sleepy children.
        string linkDomainModule;
        double maxLowerDeliveryLifetime @unit(s) = default(1s);
        @class(LowpanManagedMac);
        @signal[lowpanUnicastAttempt](type=bool); // ACK received, original queued frame in details.
        @statistic[packetSentToLower](source=packetSentToLower; record=count);
        @statistic[packetDropped](source=packetDropped; record=count);
        @display("i=block/mac");
}
