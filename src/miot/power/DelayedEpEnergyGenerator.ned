// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.power;

import inet.power.generator.AlternatingEpEnergyGenerator;

// Alternates like INET's generator, starting with the sleep interval.
simple DelayedEpEnergyGenerator extends AlternatingEpEnergyGenerator
{
    parameters:
        @class(power::DelayedEpEnergyGenerator);
}
