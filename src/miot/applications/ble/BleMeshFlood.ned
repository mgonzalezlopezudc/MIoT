// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.applications.ble;

// Modeled Mesh network and advertising bearer over ideal explicit links.
simple BleMeshFlood
{
    parameters:
        @class(ble::BleMeshFlood);
        int provisionTarget = default(0); // target of modeled admission exchange
        bool requiresProvisioning = default(false);
        double provisionTime @unit(s) = default(5ms);
        int friendFor = default(0); // preconfigured low-power unicast address
        int friendAddress = default(0); // preconfigured Friend address
        double pollTime @unit(s) = default(30ms);
        double pollWindow @unit(s) = default(5ms);
        int pollCount = default(1); // bounded number of modeled polls
        double pollInterval @unit(s) = default(20ms);
        bool omitFirstFriendResponse = default(false); // deterministic modeled loss
        bool radioBearer = default(false); // use sibling BleRadio on channel 37
        int address;
        int source = default(1);
        int destination = default(3);
        int sequence = default(0); // 24-bit source sequence
        string subscriptions = default(""); // space-separated group addresses
        bool segmentAcknowledgments = default(false);
        int omitFirstSegment = default(-1); // deterministic loss before bearer submission
        int segmentRetries = default(2);
        double segmentTimeout @unit(s) = default(80ms);
        double incompleteTimeout @unit(s) = default(500ms);
        string segmentedPayload = default(""); // bounded modeled lower-transport segments
        string transportPdu = default("010203"); // 1..16 octets, hex
        int transmitCount = default(3); // includes the first transmission
        double retransmitInterval @unit(s) = default(20ms);
        int ttl = default(4);
        bool relay = default(true);
        double startTime @unit(s) = default(10ms);
        double relayDelay @unit(s) = default(1ms);
        @display("i=device/sensor");
    gates:
        input radioIn @loose;
        output radioOut @loose;
        input in[];
        output out[];
}
