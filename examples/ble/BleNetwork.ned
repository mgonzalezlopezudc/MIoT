// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.examples.ble;

import inet.mobility.static.StationaryMobility;
import inet.power.contract.IEnergyStorage;
import inet.physicallayer.wireless.common.medium.ScalarRadioMedium;
import miot.applications.ble.BleHost;
import miot.linklayer.ble.BleController;
import miot.physicallayer.wireless.ble.BleRadio;

module BleDevice
{
    parameters:
        @networkNode;
        @display("i=device/sensor");
    gates:
        input radioIn @directIn;
    submodules:
        mobility: StationaryMobility;
        energyStorage: <default("")> like IEnergyStorage if typename != "";
        host: BleHost;
        controller: BleController;
        radio: BleRadio;
    connections:
        host.controllerOut --> controller.hostIn;
        host.controllerIn <-- controller.hostOut;
        controller.radioOut --> radio.upperLayerIn;
        controller.radioIn <-- radio.upperLayerOut;
        radioIn --> radio.radioIn;
}

network BleNetwork
{
    parameters:
        int observers = default(1);
    submodules:
        radioMedium: ScalarRadioMedium;
        advertiser: BleDevice;
        scanner[observers]: BleDevice;
}
