// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.routing.thread;

import inet.applications.contract.IApp;
import miot.linklayer.ieee802154.contract.IIeee802154ManagementServiceClient;

// MLE discovery and optional child attachment on a provisioned PAN.
simple ThreadMle like IApp, IIeee802154ManagementServiceClient
{
    parameters:
        @class(ThreadDiscovery);
        @lifecycleSupport;
        @signal[packetSent](type=inet::Packet);
        @signal[packetReceived](type=inet::Packet);
        @signal[threadAttached](type=long);
        @signal[threadPoll](type=long);
        @signal[threadPollResult](type=long);
        @statistic[threadPoll](source=threadPoll; record=vector);
        @statistic[threadPollResult](source=threadPollResult; record=vector);
        @display("i=block/control");
        string role @enum("child","leader","router");
        string interfaceModule = default("^.wlan[0]");
        string linkDomainModule = default("^.^.domain");
        int context = default(1); // Shared simulation marker context.
        double startDelay @unit(s) = default(1s);
        double responseDelay @unit(s) = default(20ms);
        double responseWindow @unit(s) = default(750ms);
        int maxRequests = default(1);
        bool attach = default(false);
        double pollPeriod @unit(s) = default(1s);
        bool sleepy = default(false); // Advertise receiver-off-when-idle child mode.
        int linkMargin = default(40); // Advertised dB for the local selection experiment.
        int minLinkMargin = default(10);
        int routerLocator = default(1024);
        int childCapacity = default(1);
        int childTimeout @unit(s) = default(12s);
        int endpointId = default(1); // Low bits of the mesh-local endpoint address.
        bool routing = default(false); // Three configured router IDs with learned paths.
        string inboundQuality = default("333"); // Link qualities from routers 1, 2 and 3.
        double advertiseUntil @unit(s) = default(1e6s);
        double advertisementOffset @unit(s) = default(0s);
        bool maintain = default(true);
        bool reattach = default(false); // Restart discovery after failed Child Update retries.
        int updateRetries = default(3); // Number of transmissions per update.
        double updateRetryInterval @unit(s) = default(1s);
    gates:
        input socketIn @labels(UdpCommand/up);
        output socketOut @labels(UdpCommand/down);
}

// Backwards-compatible example with a dedicated UDP probe and fault injection.
simple ThreadDiscovery extends ThreadMle
{
    parameters:
        @class(ThreadProbe);
        int sleepyProbeFrames = default(1);
        int directProbeEndpointId = default(0);
        double directProbeDelay @unit(s) = default(-1s); // Send after child attachment when nonnegative.
        bool sleepyProbe = default(false); // Parent sends 100 ms after an empty poll.
        int probeTargetId = default(2);
        double probeTime @unit(s) = default(16s); // Negative selects one second after attachment.
        bool staleResponse = default(false);
        bool loseFirstChildId = default(false);
        int routedSourceId = default(4);
}
