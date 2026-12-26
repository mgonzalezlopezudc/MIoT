// SPDX-License-Identifier: LGPL-3.0-or-later
//
package miot.linklayer.ieee802154;

import inet.networklayer.common.NetworkInterface;
import inet.queueing.queue.PacketQueue;
import miot.linklayer.lowpan.LowpanLayer;
import miot.linklayer.lowpan.LowpanNativeBoundary;
import miot.linklayer.lowpan.LowpanManagedMac;
import miot.linklayer.ieee802154.contract.IIeee802154MacServiceProvider;
import inet.linklayer.contract.IWirelessInterface;
import miot.physicallayer.wireless.ieee802154.Ieee802154PhyService;
import miot.physicallayer.wireless.ieee802154.packetlevel.Ieee802154StandardRadio;

// Native direct-data interface with optional radio/access composition.
module Ieee802154StandardInterface extends NetworkInterface like IWirelessInterface
{
    parameters:
        string interfaceTableModule = default("");
        string extendedAddress = default(ieee802154LocalAddress());
        int shortAddress = default(65535);
        int panId = default(65535);
        string upperProtocol = default("");
        bool enableRadio = default(true);
        bool enableManagement = default(false);
        bool enableEnhancedFrames = default(false); // Explicit opt-in to the enhanced-frame profile.
        object enhancedAckHeaderIes = default([]);
        object enhancedAckPayloadIes = default([]);
        object enhancedAckPayload = default([]);
        bool enableSuperframe = default(false); // Requires radio and management.
        string clockModule = default(""); // Empty selects simulation time.
        bool enableTsch = default(false); // Select clocked cells in place of CSMA/CA.
        bool enableLowpan = default(false); // Use the native 6LoWPAN queue and DATA service.
        string linkDomainModule = default("");
        bool rxOnWhenIdle = default(enableLowpan);
        *.linkDomainModule = default(absPath(this.linkDomainModule));
        bridge.interfaceTableModule = default(absPath(this.interfaceTableModule));
        double ccaDuration @unit(s) = default(128us);
        @class(NetworkInterface);
    gates:
        input upperLayerIn;
        output upperLayerOut;
        input radioIn @labels(IWirelessSignal);
    submodules:
        lowpan: LowpanLayer if enableLowpan;
        boundary: LowpanNativeBoundary if enableLowpan {
            macModule = "^.bridge";
        }
        queue: PacketQueue if enableLowpan {
            packetCapacity = default(100);
        }
        bridge: LowpanManagedMac if enableLowpan;
        adapter: Ieee802154MacServiceAdapter {
            serviceModule = "^.mac";
            upperProtocol = parent.upperProtocol;
        }
        mac: <default("Ieee802154StandardMac")> like IIeee802154MacServiceProvider {
            clientModule = default("^.adapter");
            extendedAddress = parent.extendedAddress;
            shortAddress = parent.shortAddress;
            panId = parent.panId;
            accessModule = parent.enableRadio ? "^.access" : "";
            slottedAccessModule = parent.enableSuperframe ? "^.slottedAccess" : "";
            providerModule = parent.enableRadio ? "^.phy" : "";
            superframeModule = parent.enableSuperframe ? "^.superframeController" : "";
            rxOnWhenIdle = parent.rxOnWhenIdle;
            initialCcaDuration = parent.ccaDuration;
            enableTsch = parent.enableTsch;
            clockModule = parent.enableTsch ? parent.clockModule : "";
            enableManagement = parent.enableManagement;
            enableEnhancedFrames = parent.enableEnhancedFrames;
            enhancedAckHeaderIes = dup(parent.enhancedAckHeaderIes);
            enhancedAckPayloadIes = dup(parent.enhancedAckPayloadIes);
            enhancedAckPayload = dup(parent.enhancedAckPayload);
        }
        access: Ieee802154UnslottedAccess if enableRadio {
            clientModule = "^.mac";
        }
        slottedAccess: Ieee802154SlottedAccess if enableSuperframe {
            clientModule = "^.mac";
            clockModule = parent.clockModule;
        }
        superframeController: Ieee802154SuperframeController if enableSuperframe {
            clientModule = "^.mac";
            clockModule = parent.clockModule;
        }
        phy: Ieee802154PhyService if enableRadio {
            clientModule = "^.mac";
            radioModule = "^.radio";
            ccaDuration = parent.ccaDuration;
        }
        radio: Ieee802154StandardRadio if enableRadio;
    connections allowunconnected:
        if !enableLowpan {
            upperLayerIn --> adapter.upperLayerIn;
            adapter.upperLayerOut --> upperLayerOut;
        }
        if enableLowpan {
            upperLayerIn --> lowpan.upperLayerIn;
            lowpan.lowerLayerOut --> boundary.in;
            boundary.out --> queue.in;
            queue.out --> bridge.upperLayerIn;
            bridge.lowerLayerOut --> adapter.upperLayerIn;
            adapter.upperLayerOut --> bridge.lowerLayerIn;
            bridge.upperLayerOut --> boundary.lowerLayerIn;
            boundary.upperLayerOut --> lowpan.lowerLayerIn;
            lowpan.upperLayerOut --> upperLayerOut;
        }
        if enableRadio {
            radioIn --> radio.radioIn;
            radio.upperLayerOut --> phy.lowerLayerIn;
        }
}
