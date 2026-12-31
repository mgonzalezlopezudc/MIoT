// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.linklayer.halow;

// One AP and a group of associated S1G stations. Input i has AID i+1.
simple HalowRaw
{
    parameters:
        double beaconInterval @unit(s) = default(102400us);
        bool skipIdlePeriods = default(true); // Set false to schedule every slot opening.
        double rawStart @unit(s) = default(2ms);
        int slotCount = default(4);
        int durationCount = default(200);
        int beaconOffset = default(0); // Substitute for the beacon FCS low word
        int mcs = default(0);
        int retryLimit = default(7);
        int queueCapacity = default(8);
        @display("i=miot/gateway");
    gates:
        input in[];
        output out;
}
