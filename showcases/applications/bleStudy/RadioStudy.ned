// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.showcases.applications.bleStudy;

import inet.physicallayer.wireless.noise.NoiseSource;
import miot.showcases.applications.cadence.BikeNetwork;
import miot.showcases.applications.espresso.EspressoNetwork;
import miot.showcases.applications.baggage.BaggageNetwork;

network BikeStudy extends BikeNetwork
{
    submodules:
        noise: NoiseSource;
}

network EspressoStudy extends EspressoNetwork
{
    submodules:
        noise: NoiseSource;
}

network BaggageStudy extends BaggageNetwork
{
    submodules:
        noise: NoiseSource;
}
