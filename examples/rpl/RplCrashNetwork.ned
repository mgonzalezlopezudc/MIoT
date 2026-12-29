// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.examples.rpl;

import inet.common.scenario.ScenarioManager;

network RplCrashNetwork extends RplNetwork
{
    submodules:
        scenario: ScenarioManager { @display("p=88,375;i=block/control;is=s"); }
}
