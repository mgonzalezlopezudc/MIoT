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
        @display("i=miot/beacon;bgb=460,330,#F8FBFC");
    gates:
        input radioIn @directIn;
    submodules:
        mobility: StationaryMobility { @display("p=95,85"); }
        energyStorage: <default("")> like IEnergyStorage if typename != "" { @display("p=95,210"); }
        host: BleHost { @display("p=300,55"); }
        controller: BleController { @display("p=300,155"); }
        radio: BleRadio { @display("p=300,255;i=miot/radio"); }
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
        @display("bgb=${observers == 0 ? 490 : 730},360,#F8FBFC");
        @figure[divider](type=line; points=175,25,175,335; lineColor=#BCD0DB; zIndex=-1);
        @figure[signal](type=path; path="M 365 149 q 16 21 0 42 m 14 -54 q 25 33 0 66 m 14 -78 q 34 45 0 90"; lineColor=#6DADB2; lineWidth=3; zIndex=-1);
    submodules:
        radioMedium: ScalarRadioMedium { @display("p=88,170;is=s"); }
        advertiser: BleDevice { @display("p=290,170;i=miot/beacon"); }
        scanner[observers]: BleDevice { @display("p=590,${parent.observers == 1 ? 170 : 96},col,148;i=miot/radio"); }
}
