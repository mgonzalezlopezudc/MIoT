// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.examples.mqttsn;
import inet.networks.base.NetworkBase;
import inet.node.inet.AdhocHost;
import inet.physicallayer.wireless.ieee80211.packetlevel.Ieee80211ScalarRadioMedium;

// Application UDP over an existing Wi-Fi/IP model. This is not a native ZigBee binding.
network MqttSnWirelessNetwork extends NetworkBase
{
    parameters:
        visualizer.typename = default("");
        **.ipv4.arp.typename = default("GlobalArp");
        @display("bgb=795,400,#F8FBFC");
        @figure[divider](type=line; points=195,25,195,375; lineColor=#BCD0DB; zIndex=-1);
        @figure[west](type=rectangle; pos=235,35; size=210,330; cornerRadius=16; fillColor=#E5F3EE; lineColor=#C6E3D8; zIndex=-2);
        @figure[east](type=rectangle; pos=545,35; size=210,330; cornerRadius=16; fillColor=#E6F0F8; lineColor=#CBDDEB; zIndex=-2);
    submodules:
        radioMedium: Ieee80211ScalarRadioMedium { @display("p=100,155;is=s"); }
        sensor: AdhocHost { @display("p=340,108;i=miot/temperature"); }
        gateway: AdhocHost { @display("p=650,108;i=miot/gateway"); }
        broker: AdhocHost { @display("p=340,272;i=miot/broker"); }
        observer: AdhocHost { @display("p=650,272;i=miot/display"); }
}
