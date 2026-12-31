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
        string nextDatagram = default("");
        double interval @unit(s) = default(8s);
        string rules = default("");
        // Optional RFC 9011 §5.3 pair for rule 30. Use synthetic values only.
        string iidDevEui = default("");
        string iidAppSKey = default("");
        @display("i=block/source");
    gates:
        input in;
        output out;
}
simple SchcSink like ILoRaSink
{
    parameters:
        @class(schc::SchcSink);
        string expected;
        string rules = default("");
        // Optional RFC 9011 §5.3 pair for rule 30. Use synthetic values only.
        string iidDevEui = default("");
        string iidAppSKey = default("");
        @display("i=block/sink");
    gates:
        input in;
}
