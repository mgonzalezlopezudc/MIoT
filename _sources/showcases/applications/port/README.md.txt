# Refrigerated container monitoring

<iframe class="replay-preview" title="Refrigerated container monitoring comparison" src="../replay/index.html?preview#port"></iframe>

<a href="../replay/index.html#port">Play both runs</a> · [Simulation settings](omnetpp.ini) · [Trace analysis](scenario.py)

A refrigerated container sends three QoS 1 readings through an MQTT broker.
The monitor disconnects at 2 s and returns at 7 s. The container warms to
12.0 °C during the outage, then returns to 4.1 °C. Both policies publish
retained values. The clean-session monitor subscribes again and receives only
the latest value. The persistent subscription queues the QoS 1 readings for
delivery on reconnection.

| Configuration | Delivered readings | Spike received? |
| --- | ---: | --- |
| Latest | 2 | No |
| Persistent | 3 | Yes |

The seed-zero results use recorded MQTT handoff and delivery vectors. The
three payloads have different sizes so the trace identifies each reading.
The last payload is `4.1_`, where the underscore distinguishes it from `4.0`.
The 12-second run uses one container and one monitor. Temperature is scripted
and the model does not simulate refrigeration, cargo damage or queue capacity.
The broker retains only the last value on this topic. The comparison
depends on QoS 1 and a persistent subscription created before disconnection.
