# Greenhouse vent controller

<iframe class="replay-preview" title="Greenhouse vent controller comparison" src="../replay/index.html?preview#greenhouse"></iframe>

<a href="../replay/index.html#greenhouse">Play both runs</a> · [Simulation settings](omnetpp.ini) · [Trace analysis](scenario.py)

The book opens with a greenhouse vent that stays shut even though its
controller polls correctly at 5 and 9 s. The readings are 24 °C and
23 °C, while the temperature reaches 30 °C between them. Each response
is accurate at the instant it is sampled, yet neither tells the
controller what happened between polls.

Suppose the controller could ask once and receive each change as
the server learned of it. Would it see the hot spell? To compare
the traffic costs, count both directions at the controller, including
the acknowledgements it sends.

## One temperature resource, two ways to read it

The Constrained Application Protocol (CoAP) exposes the latest reading as
a named resource over UDP. The probe writes to `/temperature` with a PUT
and the controller reads that same resource. It opens the vent at 28 °C or
above and closes it at 25 °C or below. Between those thresholds the vent
holds its current position, so a small fluctuation won't reverse it.

In `Poll`, the controller sends a confirmable GET every four seconds and
the server returns the current reading in its acknowledgement. Each exchange
takes a snapshot. The reads at 5 and 9 s return 24 °C and 23 °C, while the
temperature reaches 30 °C between them, from 6.1 to 8.2 s. The controller
never sees the high reading.

In `Observe`, the initial GET includes an Observe option. MIoT's server
registers the client as an observer and returns the current reading. When
the probe writes 30 °C at 6.1 s, the server sends a confirmable notification
to the controller. An empty acknowledgement confirms receipt of that
notification. The replay opens the vent when the notification arrives at
6.102 s and closes it when the next update delivers 23 °C.
[CoAP server](../../../src/miot/applications/coap/CoapServer.cc) · [CoAP client](../../../src/miot/applications/coap/CoapClient.cc)

## Trace the 30 °C update in Qtenv

![The switch sends CoapNotification to the vent client and CoapResponse to the temperature probe.](qtenv-greenhouse.png)

The two packets leave the switch almost together in `Observe`. The probe
(`updater`) needs confirmation that its write succeeded. The controller
(`client`) needs the new temperature.

<a href="../replay/packets/observe.png">
  <img src="../replay/packets/observe.png" alt="Two CoAP message IDs distinguish the PUT and response from the notification and its empty acknowledgement.">
</a>

Use the message ID (`MID`) to pair the rows. The PUT (`CON 0.03`) has
ID 15430. The server confirms the change with `ACK 2.04` using that
ID. The separate notification (`CON 2.05`) has ID 33524. The controller
returns `ACK 0.00` with that ID. Each packet appears on both sides of
the Ethernet switch. Only the second exchange contributes to the
controller's message count.

## What changes on the wire

The polling run sends 11 GETs and receives 11 responses, for **22**
controller messages. The Observe run exchanges one GET and its response,
then seven notification and acknowledgement pairs, for **16**. These
counts cover the controller over the same 43 s run. The probe's seven
writes happen in both runs. In this 43 s trace the controller
sees the peak and exchanges six fewer messages.

When the temperature holds steady, Observe saves the controller
repeated trips to the server. Polling gives the controller a fixed
schedule if periodic snapshots are enough.

The simulation carries the UDP traffic over Ethernet. The replay applies
the same vent rule to readings measured at the CoAP client. Its temperature
trace is prescribed and continues independently of vent state.
