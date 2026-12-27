// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.linklayer.schc;
import miot.applications.lorawan.ILoRaSensor;
import miot.applications.lorawan.ILoRaSink;

simple SchcSensor like ILoRaSensor
{
    parameters:
        @class(schc::SchcSensor);
        double startTime @unit(s) = default(1s);
        string datagram;
    gates:
        input in;
        output out;
}
simple SchcSink like ILoRaSink
{
    parameters:
        @class(schc::SchcSink);
        string expected;
    gates:
        input in;
}
