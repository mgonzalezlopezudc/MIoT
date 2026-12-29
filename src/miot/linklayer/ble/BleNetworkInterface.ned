// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.linklayer.ble;

import inet.common.LayeredProtocolBase;
import inet.networklayer.common.NetworkInterface;
import miot.applications.ble.BleHost;
import miot.physicallayer.wireless.ble.BleRadio;

simple BleNetworkAdapter extends LayeredProtocolBase
{
    parameters:
        @class(ble::BleNetworkAdapter);
        @lifecycleSupport;
        string address = default("auto");
        int peerAddress;
        @display("i=block/ifcard");
    gates:
        input upperLayerIn;
        output upperLayerOut;
        input lowerLayerIn;
        output lowerLayerOut;
}

// Point-to-point IPv6 bridge over a single LE credit-based channel.
module BleNetworkInterface extends NetworkInterface
{
    parameters:
        string interfaceTableModule;
        @display("bgb=410,410,#F8FBFC");
    gates:
        input upperLayerIn;
        output upperLayerOut;
        input radioIn @directIn;
    submodules:
        adapter: BleNetworkAdapter { @display("p=265,50"); }
        host: BleHost {
            application = "network";
            creditPsm = 35;
            @display("p=265,140");
        }
        controller: BleController { @display("p=265,230"); }
        radio: BleRadio {
            antenna.mobilityModule = "^.^.^.mobility";
            @display("p=265,320;i=miot/radio");
        }
    connections:
        upperLayerIn --> adapter.upperLayerIn;
        adapter.upperLayerOut --> upperLayerOut;
        adapter.lowerLayerOut --> host.networkIn;
        adapter.lowerLayerIn <-- host.networkOut;
        host.controllerOut --> controller.hostIn;
        host.controllerIn <-- controller.hostOut;
        controller.radioOut --> radio.upperLayerIn;
        controller.radioIn <-- radio.upperLayerOut;
        radioIn --> radio.radioIn;
}
