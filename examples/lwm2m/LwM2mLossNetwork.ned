// SPDX-License-Identifier: LGPL-3.0-or-later

package miot.examples.lwm2m;

import inet.common.scenario.ScenarioManager;
import miot.examples.coapdtls.CoapDtlsNetwork;

// Change the client-to-switch error rate after registration.
network LwM2mLossNetwork extends CoapDtlsNetwork
{
    submodules:
        scenarioManager: ScenarioManager { @display("p=88,275;i=block/control;is=s"); }
}
