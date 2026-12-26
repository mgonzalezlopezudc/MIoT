// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.linklayer.ble;

// One radio and at most one connection. Addresses are public, in host order.
simple BleController
{
    parameters:
        @class(ble::BleController);
        int address;
        int filterAddress = default(0); // 0 accepts any public peer
        bool filterDuplicates = default(true);
        bool chSel = default(true);
        double firstAdvertisement @unit(s) = default(10ms); // -1s draws a random phase
        double advertisingInterval @unit(s) = default(100ms);
        bool threeChannels = default(false);
        double fixedDelay @unit(s) = default(-1s); // negative selects random advDelay
        string localName = default("MI");
        int scanChannel = default(37);
        double scanStart @unit(s) = default(0s);
        double scanWindow @unit(s) = default(20ms);
        double scanInterval @unit(s) = default(40ms);
        double retuneTime @unit(s) = default(40us);
        double turnaround @unit(s) = default(40us);
        int intervalUnits = default(24);
        int timeoutUnits = default(50);
        int latency = default(0);
        int channelMap = default(137438953471);
        double clockPpm = default(0);
        int queueCapacity = default(8);
        // Controlled peer and channel inputs for reproducible experiments
        string rawAdvertisement = default("");
        int requestAddress = default(0);
        bool dropConnect = default(false);
        int dropEvent = default(-1);
        int crcEvent = default(-1);
        int fullEvent = default(-1);
        int blackoutFrom = default(-1);
        int restoreEvent = default(-1);
        double packetErrorRate = default(0);
        @display("i=block/layer");
    gates:
        input hostIn;
        output hostOut;
        input radioIn;
        output radioOut;
}
