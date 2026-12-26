// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.applications.ble;

// A GAP policy and a single fixed ATT bearer per connection.
simple BleHost
{
    parameters:
        @class(ble::BleHost);
        string role @enum("advertise","active","passive","initiate","off");
        string application @enum("idle","sensor","subscriber") = default("idle");
        int localMtu = default(23);
        bool runExampleActions = default(true); // probe invalid handles and generate numbered values
        int sampleSize = default(1);
        bool indications = default(false);
        bool reconnect = default(false);
        bool withholdResponse = default(false);
        int disconnectEvent = default(-1);
        string update = default(""); // LL control PDU in hex
        string initialFragment = default(""); // data queued with initiation
        int updateEvent = default(-1); // independent measurement at close of event
        int reconnectUpdateEvent = default(-1);
        int readEvent = default(-1); // optional independent client read
        bool useKnownHandles = default(false); // scripted subscriber
        string fragments = default(""); // space separated LLID:hex inputs
        @display("i=block/app");
    gates:
        input controllerIn;
        output controllerOut;
}
