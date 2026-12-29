// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.showcases.applications;

import inet.mobility.contract.IMobility;
import miot.applications.ble.BleHost;
import miot.linklayer.ble.BleController;
import miot.physicallayer.wireless.ble.BleRadio;

moduleinterface IBleApplication
{
    gates:
        input controllerIn;
        output controllerOut;
}

simple TagHost extends BleHost like IBleApplication
{
    @class(ble::BleHost);
}

simple BaggageReader extends BleHost like IBleApplication
{
    @class(showcases::BaggageReader);
}

simple CadenceHost extends BleHost like IBleApplication
{
    @class(showcases::CadenceHost);
    double period @unit(s) = default(1s);
    double firstReport @unit(s) = default(1s);
    double firstTurn @unit(s) = default(0.75s);
    double clockOffset @unit(s) = default(58s);
    double sprintStart @unit(s) = default(5.25s);
    double sprintEnd @unit(s) = default(7.25s);
    double cruiseRpm = default(80);
    double sprintRpm = default(120);
}

simple ScaleHost extends BleHost like IBleApplication
{
    @class(showcases::ScaleHost);
    double period @unit(s) = default(100ms);
    double firstReport @unit(s) = default(1s);
    int targetTenths = default(360);
}

simple EspressoCup
{
    parameters:
        @class(showcases::EspressoCup);
        double firstDrop @unit(s) = default(5s);
        double gramsPerSecond = default(1.84);
        double valveDelay @unit(s) = default(120ms);
        @display("i=miot/humidity");
}

// Sensor and client share the packet radio, controller and host interface.
module BleEndpoint
{
    parameters:
        @networkNode;
        host.runExampleActions = false;
        controller.threeChannels = true;
        @display("i=miot/beacon;bgb=415,330,#F8FBFC");
    gates:
        input radioIn @directIn;
    submodules:
        mobility: <default("StationaryMobility")> like IMobility { @display("p=95,85"); }
        host: <> like IBleApplication { @display("p=265,55"); }
        controller: BleController { @display("p=265,155"); }
        radio: BleRadio { @display("p=265,255;i=miot/radio"); }
    connections:
        host.controllerOut --> controller.hostIn;
        host.controllerIn <-- controller.hostOut;
        controller.radioOut --> radio.upperLayerIn;
        controller.radioIn <-- radio.upperLayerOut;
        radioIn --> radio.radioIn;
}
