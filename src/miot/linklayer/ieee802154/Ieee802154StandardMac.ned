// SPDX-License-Identifier: LGPL-3.0-or-later
//
package miot.linklayer.ieee802154;

import inet.common.SimpleModule;
import miot.linklayer.ieee802154.contract.IIeee802154MacServiceProvider;
import miot.linklayer.ieee802154.contract.IIeee802154AccessClient;
import miot.linklayer.ieee802154.contract.IIeee802154ManagementServiceProvider;
import miot.linklayer.ieee802154.contract.IIeee802154SuperframeClient;
import miot.physicallayer.wireless.ieee802154.contract.IIeee802154PhyServiceClient;

// Native service owner with explicitly selected managed receive capability.
simple Ieee802154StandardMac extends SimpleModule like IIeee802154MacServiceProvider, IIeee802154AccessClient, IIeee802154PhyServiceClient, IIeee802154ManagementServiceProvider, IIeee802154SuperframeClient
{
    parameters:
        string clientModule = default("^.adapter");
        string managementClientModule = default("");
        double tschJoinUntil @unit(s) = default(40s); // Absolute cutoff for first-hop join exceptions
        bool tschRequireJoin = default(false); // Pledge waits for a verified enrollment response
        string tschJoinPeer = default(""); // Proxy permits one pre-enrollment address
        bool enableTsch = default(false);
        bool tschSkipEmptySlots = default(false); // Skip unconfigured slots on static single-link schedules. Changes event numbers.
        string clockModule = default("");
        int tschBeaconInterval = default(0); // In slotframes. Zero disables enhanced beacons.
        int tschProxyPriority = default(-1); // -1 omits the RFC 9032 IE. 127 declines enrollment.
        string tschNetworkId = default(""); // Up to 16 octets, empty accepts any network ID.
        int tschPanPriority = default(0);
        string tschTimeSource = default(""); // Empty selects a pre-synchronized local clock.
        double tschSyncTimeout @unit(s) = default(10s);
        bool modelThreadSecurity = default(false); // Framing and replay markers only; no cryptography.
        int threadDataKeyIndex = default(1);
        bool modelTschSecurity = default(false); // ASN markers only. No cryptographic operations.
        int tschBeaconKeyIndex = default(1);
        int tschDataKeyIndex = default(2);
        bool enableMsf = default(false);
        string tschParent = default(""); // Static peer for MSF without RPL.
        int msfSampleSize = default(100); // Number of elapsed negotiated TX cells.
        int msfMaxTx = default(256);
        double msfCheckInterval @unit(s) = default(60s);
        string sixPCommands = default(""); // Local experimental SF. "listen" or a space-separated transaction sequence.
        double tschEpoch @unit(s) = default(0s); // Local clock time of ASN 0.
        bool tschCca = default(false);
        object tschChannels = default([11,15,20,25]);
        object tschSlotframes = default([{handle: 0, length: 5}]);
        object tschLinks = default([{handle: 0, offset: 1, "channel": 2, options: "shared", peer: "*"}]);
        bool enableManagement = default(false);
        bool enableEnhancedFrames = default(false); // Disabled unless the containing interface opts in.
        object enhancedAckHeaderIes = default([]); // Array of {id, content: [octets]}.
        object enhancedAckPayloadIes = default([]); // Array of {group, content: [octets]}.
        object enhancedAckPayload = default([]); // ACK payload octets.
        int pendingCapacity = default(16);
        int scanCapacity = default(16);
        int threadPendingPerChild = default(8); // Per-child bound for Thread indirect DATA.
        int initialTransactionPersistenceTime = default(500); // BO=15 units are 15.36 ms.
        @signal[threadChildPoll](type=long); // Low 16 bits child; bit 16 means pending.
        @statistic[threadChildPoll](source=threadChildPoll; record=vector);
        @signal[threadIndirectAdmission](type=long); // Service request ID admitted to indirect queue.
        @statistic[threadIndirectAdmission](source=threadIndirectAdmission; record=vector);
        double pollResponseWait @unit(s) = default(2s); // Model bound for the selected peer's response access delay.
        string interfaceModule = default("^");
        string accessModule = default("");
        string slottedAccessModule = default("");
        string providerModule = default("");
        string superframeModule = default("");
        string extendedAddress = default(ieee802154LocalAddress());
        int shortAddress = default(65535);
        int panId = default(65535);
        int dsnRng = default(0);
        bool rxOnWhenIdle = default(false);
        bool isPanCoordinator = default(false);
        double maxPropagationDelay @unit(s) = default(1us);
        double initialCcaDuration @unit(s) = default(128us);
        @lifecycleSupport;
        @class(Ieee802154StandardMac);
        @display("i=block/rxtx");
        @signal[packetSentToLower](type=inet::Packet);
        @signal[packetReceivedFromLower](type=inet::Packet);
        @signal[periodicBeaconStart](type=long); // Actual first-symbol local time, low 24 bits in symbols.
        @signal[outgoingCapActive](type=bool); // Outgoing CAP receive duty starts/ends.
        @signal[syncMissed](type=long); // Consecutive acquisition or tracking failures.
        @signal[syncLost](type=long); // BEACON_LOST after four failures.
        @signal[capWindowInstalled](type=long); // Borrowed Ieee802154MacWindowObservation: physical CAP bounds and origin.
        @signal[cfpWindowInstalled](type=long); // Borrowed Ieee802154MacWindowObservation: physical CFP bounds and role.
        @signal[gtsAllocated](type=long); // Coordinator ledger allocation; borrowed Ieee802154MacGtsObservation.
        @signal[gtsDeallocated](type=long); // Individual coordinator deallocation, excluding lifecycle-wide clears.
        @signal[gtsActivity](type=long); // Qualifying received DATA or matching ACK, not mode/configuration changes.
        @statistic[gtsAllocations](source=gtsAllocated; record=count; interpolationmode=none);
        @statistic[gtsDeallocations](source=gtsDeallocated; record=count; interpolationmode=none);
        @statistic[gtsActivities](source=gtsActivity; record=count; interpolationmode=none);
}
