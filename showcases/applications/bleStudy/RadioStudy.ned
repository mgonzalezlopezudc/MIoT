// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.showcases.applications.bleStudy;

import inet.physicallayer.wireless.noise.NoiseSource;
import miot.showcases.applications.cadence.BikeNetwork;
import miot.showcases.applications.espresso.EspressoNetwork;
import miot.showcases.applications.baggage.BaggageNetwork;

network BikeStudy extends BikeNetwork
{
    submodules:
        noise: NoiseSource { @display("p=742,95;i=miot/radio"); }
}

network EspressoStudy extends EspressoNetwork
{
    submodules:
        noise: NoiseSource { @display("p=70,230;i=miot/radio"); }
}

network BaggageStudy extends BaggageNetwork
{
    parameters:
        noise.mobility.updateDisplayString = false;
        noise.mobility.updateFromDisplayString = false;
    submodules:
        noise: NoiseSource { @display("p=735,65;i=miot/radio"); }
}
