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
    gates:
        input radioIn @directIn;
    submodules:
        mobility: StationaryMobility;
        energyStorage: <default("")> like IEnergyStorage if typename != "";
        mesh: BleMeshFlood {
            radioBearer = true;
            address = parentIndex() + 1;
        }
        radio: BleRadio;
    connections:
        mesh.radioOut --> radio.upperLayerIn;
        mesh.radioIn <-- radio.upperLayerOut;
        radioIn --> radio.radioIn;
}

network BleMeshRadioNetwork
{
    submodules:
        radioMedium: ScalarRadioMedium;
        node[3]: BleMeshRadioDevice;
}
