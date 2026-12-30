// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.showcases.lorawan;

import miot.applications.lorawan.ILoRaSensor;
import miot.applications.lorawan.ILoRaSink;

// Each device has its own local clock phase and measured input trace.
simple FieldSensor like ILoRaSensor
{
    parameters:
        @class(lorawan::FieldSensor);
        double startTime @unit(s);
        double samplePeriod @unit(s);
        int reportEvery = default(1); // In samples
        string samples; // Whole litres used, tenths of a degree C, or headspace in cm
        string application;
        int initialLitres = default(0);
        int binDepthCm = default(200);
        bool alarmOnChange = default(false);
        double spread @unit(s) = default(0s); // Send delay for the second bin survey
        @display("i=block/source");
    gates:
        input in;
        output out;
}

simple OperationsDesk like ILoRaSink
{
    parameters:
        @class(lorawan::OperationsDesk);
        double freshSince @unit(s) = default(0s);
        int pickupPercent = default(80);
        @display("i=block/sink");
    gates:
        input in;
}
