// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.examples.ble;

import inet.mobility.static.StationaryMobility;
import inet.physicallayer.wireless.common.medium.ScalarRadioMedium;
import inet.power.contract.IEnergyStorage;
import miot.applications.ble.BleMeshFlood;
import miot.physicallayer.wireless.ble.BleRadio;

module BleMeshRadioDevice
{
    parameters:
        @networkNode;
        @display("i=miot/beacon;bgb=435,250,#F8FBFC");
    gates:
        input radioIn @directIn;
    submodules:
        mobility: StationaryMobility { @display("p=95,65"); }
        energyStorage: <default("")> like IEnergyStorage if typename != "" { @display("p=95,165"); }
        mesh: BleMeshFlood {
            radioBearer = true;
            address = parentIndex() + 1;
            @display("p=295,65;i=block/app");
        }
        radio: BleRadio { @display("p=295,165;i=miot/radio"); }
    connections:
        mesh.radioOut --> radio.upperLayerIn;
        mesh.radioIn <-- radio.upperLayerOut;
        radioIn --> radio.radioIn;
}

network BleMeshRadioNetwork
{
    parameters:
        @display("bgb=800,250,#F8FBFC");
        @figure[divider](type=line; points=175,25,175,225; lineColor=#BCD0DB; zIndex=-1);
        @figure[mesh](type=rectangle; pos=205,42; size=565,166; cornerRadius=16; fillColor=#E5F3EE; lineColor=#C6E3D8; zIndex=-2);
    submodules:
        radioMedium: ScalarRadioMedium { @display("p=88,115;is=s"); }
        node[3]: BleMeshRadioDevice { @display("p=300,115,row,190;i=miot/beacon"); }
}
