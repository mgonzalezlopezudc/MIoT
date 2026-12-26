// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.routing.rpl;

import inet.physicallayer.wireless.common.pathloss.FreeSpacePathLoss;

// Radio experiment for a vector of hosts. Link endpoints are host indices.
module ScheduledPathLoss extends FreeSpacePathLoss
{
    parameters:
        int sensor;
        int primary;
        int alternate;
        double range @unit(m);
        double breakAt @unit(s);
        double restoreAt @unit(s);
        bool partition = default(false);
        double fadeUntil @unit(s) = default(7s);
        double alternateFade @unit(s) = default(0s); // outage at the start of each second
        @class(ScheduledPathLoss);
}
