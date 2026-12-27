# River flood warning

<iframe class="replay-preview" title="River flood warning comparison" src="../replay/index.html?preview#river"></iframe>

<a href="../replay/index.html#river">Play both runs</a> · [Simulation settings](omnetpp.ini) · [Trace analysis](scenario.py)

A flood dashboard can warn only after a gauge samples a high water
level and sends it. MQTT distributes that sample, but the sampling
schedule determines how soon a threshold crossing becomes visible.

At about 6.1 s the upstream gauge reports 2.5 m. The water rises
0.5 m each second and the warning threshold is 3.0 m. Sketch two
sampling schedules, one with the next reading a second away and one
with a six-second wait. How much warning could the town gain if the
network delay stayed the same?

## How the dashboard learns what each gauge sees

Each gauge publishes its water level to a distinct topic, such as
`stage/0` for the upstream gauge. The gauge sends an MQTT `PUBLISH` to the
broker, which matches the topic against subscriptions and sends the reading
to the dashboard. The gauge needs only the broker address and topic name.
A second dashboard can subscribe at the broker while the gauge continues
publishing to the same destination. These runs use MQTT quality of service
(QoS) 0 over established TCP connections. MQTT sends no
publication acknowledgement at this level. The dashboard issues a
warning only when it receives a reading of at least 3.0 m.
[MQTT client](../../../src/miot/applications/mqtt/MqttClient.cc) · [MQTT broker](../../../src/miot/applications/mqtt/MqttBroker.cc)

## Why the warning arrives earlier

The upstream gauge reports 2.5 m at about 6.1 s in both runs. In `Adaptive`,
that reading triggers a one-second interval because it is at least 2.0 m and
below 5.0 m. The dashboard receives the next value, 3.0 m, at about 7.112 s.
In `Periodic`, the next sample comes six seconds after the 2.5 m reading,
so the dashboard first warns at about 12.112 s upon receiving 5.0 m. The
difference comes from when the gauges sample. The broker still forwards each
report through the same exchange. Adaptive sampling delivers 24 reports
across the three gauges and gives **12.0 s** of warning. Periodic sampling
delivers 15 and gives **7.0 s**. In this workload the five-second gain
comes with nine additional reports.

## Follow the threshold crossing in Qtenv

![The switch forwards the upstream report to the dashboard on the lower link.](qtenv-river.png)

In `Adaptive`, the 14 bytes of TCP payload on the last hop include
the MQTT header and topic as well as the reading.

<a href="../replay/packets/stage.png">
  <img src="../replay/packets/stage.png" alt="Two groups of four Ethernet hops show consecutive stage/0 publications one second apart.">
</a>

Read the eight rows as **two** readings on `stage/0`. Each
`PUBLISH` (`type=3`) crosses the switch once on its way to the broker
and again on its way to the dashboard. The topic and packet lengths
are identical. The [workload](sampling.xml) identifies the first
payload as 2.5 m and the second as 3.0 m. Event #1159 starts the last
hop at 7.111 s. The analysis uses the subsequent dashboard delivery
at 7.112 s to start the warning clock.

## What determines the warning time

The prescribed wave begins at 1.0 m, rises at 0.5 m/s to 5.0 m, and then
holds. Each downstream station sees it four seconds later, including the town
four seconds past the final gauge. The [sampling workloads](sampling.xml)
replay the local sampling decisions. The analysis checks each payload and
interval against the wave and schedule, then measures warning lead from the
actual subscriber delivery to the prescribed 3.0 m crossing at the town.
