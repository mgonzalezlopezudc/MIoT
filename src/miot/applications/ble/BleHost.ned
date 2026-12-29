// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.applications.ble;

// A GAP policy with a fixed ATT bearer or a scripted credit-based channel.
simple BleHost
{
    parameters:
        @class(ble::BleHost);
        string role @enum("advertise","active","passive","initiate","off");
        string application @enum("idle","sensor","subscriber","credit","ipv6","network") = default("idle");
        int creditChannels = default(1); // up to four LE channels or five enhanced channels
        bool enhancedCredits = default(false);
        int enhancedMps = default(64); // receive limit in octets
        int reconfigureMps = default(0); // initiator's new receive limit, zero disables
        double setupDecisionDelay @unit(s) = default(0s); // Send Pending before a delayed enhanced setup decision.
        int enhancedCapacity = default(5); // maximum accepted channels
        bool creditDisconnect = default(false); // receiver closes each channel after its SDU
        int creditPsm = default(128); // fixed example service or IPSP SPSM 35
        string creditSdu = default("000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f"); // initiator payload in hex
        int ipv6PeerAddress = default(0); // 48-bit Bluetooth address used by the peer
        int udpSourcePort = default(10000);
        int udpDestinationPort = default(10001);
        string udpPayload = default("68656c6c6f"); // UDP payload as hex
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
        input networkIn @loose;
        output networkOut @loose;
        input controllerIn;
        output controllerOut;
}
