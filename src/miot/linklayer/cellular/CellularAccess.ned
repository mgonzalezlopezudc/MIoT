// SPDX-License-Identifier: LGPL-3.0-or-later
package miot.linklayer.cellular;

// One independently scheduled narrowband carrier. Input gate index identifies a UE.
simple CellularAccess
{
    parameters:
        string technology @enum("NB-IoT","LTE-M");
        bool narrowband = technology == "NB-IoT";
        bool skipIdlePeriods = default(true); // Set false to schedule every access opportunity.
        double opportunityPeriod @unit(s) = default(narrowband ? 40ms : 10ms);
        int signatures = default(narrowband ? 12 : 54);
        int preambleRepetitions = default(narrowband ? 2 : 1);
        double responseDelay @unit(s) = default(narrowband ? 12ms : 4ms);
        double msg3Duration @unit(s) = default(narrowband ? 8ms : 1ms);
        double resolutionDelay @unit(s) = default(narrowband ? 16ms : 4ms);
        double backoff @unit(s) = default(80ms);
        int maxAttempts = default(8);
        double inactivityTimer @unit(s) = default(200ms);
        int bytesPerGrant @unit(B) = default(narrowband ? 24B : 100B);
        double grantDuration @unit(s) = default(narrowband ? 8ms : 1ms);
        int repetitions = default(1);
        int queueCapacity = default(8);
        @display("i=miot/gateway");
    gates:
        input in[];
        output out;
}
