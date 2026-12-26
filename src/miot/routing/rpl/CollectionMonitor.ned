// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.routing.rpl;

import inet.common.Module;

// Single-source UDP readings in RplNetwork, with a delivery deadline.
module CollectionMonitor extends Module
{
    parameters:
        bool enabled = default(false);
        bool requireAlternate = default(true);
        double deadline @unit(s) = default(250ms);
        @class(CollectionMonitor);
        @display("i=block/table");
}
