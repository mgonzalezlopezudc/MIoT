# Greenhouse vent controller

<iframe class="replay-preview" title="Greenhouse vent controller comparison" src="../replay/index.html?preview#greenhouse"></iframe>

<a href="../replay/index.html#greenhouse">Play both runs</a> · [Simulation settings](omnetpp.ini) · [Trace analysis](scenario.py)

A temperature probe updates a CoAP resource over Ethernet. The controller
opens a vent at 28 °C or above and closes it at 25 °C or below. Between those
thresholds the vent holds its previous state, so small changes near either
threshold leave the actuator steady.

In **Poll**, the controller issues a confirmable GET every four seconds. In
**Observe**, a single GET establishes a CoAP Observe relation. The server
then sends every change to the client. A short hot period from 6.1 to 8.2 s
falls between two polls, so polling never opens the vent for that episode.
Observe opens it about 2 ms after the probe update is sent.

The controller-side application sends and receives **22 CoAP messages** under
polling and **16** under Observe, including notification acknowledgments.
The replay applies the same two-threshold rule to reading times measured at
the CoAP client. Its temperature inputs are the scripted probe readings, and
its vent transitions represent the controller's decisions. The temperature
trace is prescribed and continues independently of vent state.
