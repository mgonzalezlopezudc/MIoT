// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.linklayer.access;

import inet.linklayer.acking.AckingMac;
import inet.linklayer.contract.IWirelessInterface;
import inet.networklayer.common.NetworkInterface;
import inet.physicallayer.wireless.apsk.packetlevel.ApskScalarRadio;
import inet.queueing.queue.DropTailQueue;

module ScheduledMac extends AckingMac
{
    parameters:
        @class(ScheduledMac);
        string technology;
        bool coordinator;
        int stationId;
        int cellId;
        int rawSlots;
        bool sharedRawOffset;
        int rawGroupStart;
        int rawGroupEnd;
        int twtPeriod;
        int timSegments;
        int maxRetries;
        int resourceBlocks;
        int repetitions;
        int mcs;
        double beaconInterval @unit(s);
        double slotDuration @unit(s);
        double grantDuration @unit(s);
        double inactivity @unit(s);
        double pagingCycle @unit(s);
        double activeTime @unit(s);
        double psmDuration @unit(s);
        double handoverAt @unit(s);
        int targetCell;
        double measurementInterval @unit(s) = default(0s);
        double distanceMargin @unit(m) = default(2m);
        double timeToTrigger @unit(s) = default(200ms);
        bool loseFirstAck;
        useAck = false;
        fullDuplex = false;
        headerLength = 30B;
        mtu = 1500B;
}

module AccessRadio extends ApskScalarRadio
{
    parameters:
        @class(AccessRadio);
        int symbolBits;
}

module ScheduledInterface extends NetworkInterface like IWirelessInterface
{
    parameters:
        string interfaceTableModule;
        string energySourceModule = default("");
        string technology @enum("S1G","NB-IoT","LTE-M") = default("S1G");
        bool s1g = technology == "S1G";
        bool nb = technology == "NB-IoT";
        int mcs = default(0);
        int resourceBlocks = default(nb ? 1 : 6);
        int repetitions = default(nb ? 2 : 1);
        double bitrate @unit(bps) = default(s1g ? (mcs == 10 ? 150kbps : 300kbps) : resourceBlocks * 120kbps / repetitions);
        *.interfaceTableModule = default(absPath(this.interfaceTableModule));
        *.energySourceModule = default(absPath(this.energySourceModule));
        @display("bgb=410,375,#F8FBFC");
    gates:
        input upperLayerIn;
        output upperLayerOut;
        input radioIn @labels(WirelessSignal);
    submodules:
        queue: DropTailQueue {
            packetCapacity = default(64);
            @display("p=265,95");
        }
        mac: ScheduledMac {
            technology = parent.technology;
            bitrate = parent.bitrate;
            mcs = parent.mcs;
            resourceBlocks = parent.resourceBlocks;
            repetitions = parent.repetitions;
            coordinator = default(false);
            stationId = default(1);
            cellId = default(1);
            rawSlots = default(4);
            sharedRawOffset = default(false);
            rawGroupStart = default(0);
            rawGroupEnd = default(0);
            twtPeriod = default(1);
            timSegments = default(1);
            maxRetries = default(3);
            beaconInterval = default(102400us);
            slotDuration = default(18500us);
            grantDuration = default(8ms);
            inactivity = default(250ms);
            pagingCycle = default(80ms);
            activeTime = default(320ms);
            psmDuration = default(1s);
            handoverAt = default(-1s);
            targetCell = default(2);
            loseFirstAck = default(false);
            @display("p=265,195;i=block/mac");
        }
        radio: AccessRadio {
            symbolBits = parent.s1g ? (parent.mcs == 10 ? 6 : 12) : 0;
            centerFrequency = default(parent.s1g ? 915MHz : 900MHz);
            bandwidth = default(parent.s1g ? 1MHz : parent.resourceBlocks * 180kHz);
            transmitter.bitrate = parent.bitrate;
            transmitter.power = default(10mW);
            transmitter.headerLength = 8b;
            transmitter.preambleDuration = default(parent.s1g ? 560us : 0s);
            receiver.sensitivity = default(-100dBm);
            receiver.energyDetection = default(-110dBm);
            receiver.snirThreshold = default(6dB);
            antenna.mobilityModule = default("^.^.^.mobility");
            @display("p=265,295;i=miot/radio");
        }
    connections:
        upperLayerIn --> queue.in;
        queue.out --> mac.upperLayerIn;
        mac.lowerLayerOut --> radio.upperLayerIn;
        radioIn --> radio.radioIn;
        radio.upperLayerOut --> mac.lowerLayerIn;
        mac.upperLayerOut --> upperLayerOut;
}
