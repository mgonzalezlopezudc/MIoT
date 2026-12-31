// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.linklayer.lorawan;

// Non-IP service. Each PortData request represents one application reading.
simple ClassAMac
{
    parameters:
        @class(ClassAMac);
        int address = default(0x26011bad);
        int networkKey = default(1);
        int applicationKey = default(2);
        int nextUp = default(0);
        int nextDown = default(0);
        bool otaa = default(false);
        int rootKey = default(3);
        int joinEui = default(1);
        int deviceEui = default(2);
        int nextDevNonce = default(0);
        int dataRate = default(5);
        int firstChannel = default(-1); // -1 draws the first channel too
        int nbTrans = default(1);
        bool adr = default(true);
        int unanswered = default(0);
        double bandDuty = default(0.01);
        bool synchronizedRetries = default(true); // Apply section 7 to confirmed readings triggered by a common event
        double clockError @unit(s) = default(0s);
        double uncertainty @unit(s) = default(1ms);
        int searchSymbols = default(8);
        int detectionSymbols = default(5);
        double restartAt @unit(s) = default(-1s); // Warm restart between attempts
        double rejoinAt @unit(s) = default(-1s); // Start a new activation while idle
        bool sessionNotifications = default(false);
        int queueCapacity = default(32);
        @display("i=block/mac");
    gates:
        input appIn;
        output appOut;
        input radioIn;
        output radioOut;
}
