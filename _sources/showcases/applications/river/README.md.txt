# River flood warning

<iframe class="replay-preview" title="River flood warning comparison" src="../replay/index.html?preview#river"></iframe>

<a href="../replay/index.html#river">Play both runs</a> · [Simulation settings](omnetpp.ini) · [Trace analysis](scenario.py)

Three gauges send water levels as MQTT payloads. The dashboard warns when its
first report reaches 3.0 m. The river stage at each station starts at 1.0 m,
rises at 0.5 m/s to 5.0 m, and then holds. Each downstream station sees the same
wave four seconds later, including the town four seconds past the final gauge.

In **Periodic**, gauges sample every six seconds. In **Adaptive**, a gauge
takes its next sample one second after any local reading of at least 2.0 m and
below 5.0 m. Otherwise it waits six seconds. The workloads in
[sampling.xml](sampling.xml) replay these two schedules for the same wave, with
times relative to each gauge's MQTT connection. The analysis checks each
payload and sample interval against the wave and schedule, then matches sent
packets with ordered deliveries on separate dashboard subscriptions.

The upstream gauge reaches 3.0 m around 7.1 s. The periodic dashboard learns
this around 12.1 s. Adaptive sampling delivers its first qualifying report
around 7.1 s. This gives the town **7.0 s** of modeled warning with periodic
sampling and **12.0 s** with adaptive sampling, at a cost of **24 reports**
instead of **15**. The town's threshold crossing and propagation speed are
scenario inputs.
