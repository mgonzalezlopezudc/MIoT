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
        @display("bgb=940,515,#F8FBFC");
        @figure[services](type=rectangle; pos=480,28; size=425,455; cornerRadius=16; fillColor=#E6F0F8; lineColor=#CBDDEB; zIndex=-2);
        @figure[data](type=rectangle; pos=160,28; size=305,455; cornerRadius=16; fillColor=#E5F3EE; lineColor=#C6E3D8; zIndex=-2);
    gates:
        input upperLayerIn;
        output upperLayerOut;
        input radioIn @labels(IWirelessSignal);
    submodules:
        lowpan: LowpanLayer if enableLowpan { @display("p=235,83"); }
        boundary: LowpanNativeBoundary if enableLowpan {
            macModule = "^.bridge";
            @display("p=235,193");
        }
        queue: PacketQueue if enableLowpan {
            packetCapacity = default(100);
            displayStringTextFormat = default("%p pk (%l)\ndropped %d");
            @display("p=370,193");
        }
        bridge: LowpanManagedMac if enableLowpan { @display("p=370,300"); }
        adapter: Ieee802154MacServiceAdapter {
            serviceModule = "^.mac";
            upperProtocol = parent.upperProtocol;
            @display("p=${parent.enableLowpan ? 370 : 310},${parent.enableLowpan ? 412 : 225}");
        }
        // INET stacks gateless services at 100-pixel intervals during initialization.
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
            @display("p=580,100;i=block/mac");
        }
        access: Ieee802154UnslottedAccess if enableRadio {
            clientModule = "^.mac";
            @display("p=580,200");
        }
        slottedAccess: Ieee802154SlottedAccess if enableSuperframe {
            clientModule = "^.mac";
            clockModule = parent.clockModule;
            @display("p=580,300");
        }
        superframeController: Ieee802154SuperframeController if enableSuperframe {
            clientModule = "^.mac";
            clockModule = parent.clockModule;
            @display("p=580,400");
        }
        phy: Ieee802154PhyService if enableRadio {
            clientModule = "^.mac";
            radioModule = "^.radio";
            ccaDuration = parent.ccaDuration;
            @display("p=785,200");
        }
        radio: Ieee802154StandardRadio if enableRadio { @display("p=785,330;i=miot/radio"); }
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
