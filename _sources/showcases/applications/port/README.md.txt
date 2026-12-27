# Refrigerated container monitoring

<iframe class="replay-preview" title="Refrigerated container monitoring comparison" src="../replay/index.html?preview#port"></iframe>

<a href="../replay/index.html#port">Play both runs</a> · [Simulation settings](omnetpp.ini) · [Trace analysis](scenario.py)

A refrigerated container keeps reporting while its shore-side monitor
is offline. The monitor returns to a reading of 4.1 °C. That tells an
operator the latest reported state, but it leaves open what happened
during the outage.

The container reported 12.0 °C while the monitor was away. In one
run the monitor starts a new subscription. In the other it resumes
its old one. Which broker record would you look for to decide whether
the operator will ever see the 12.0 °C reading?

## How the readings reach the monitor

The container publishes to `port/container/temperature`. The monitor subscribes
to `port/+/temperature`, where `+` matches one topic level. The MQTT broker
matches the subscription and forwards each reading. The producer and monitor
can connect independently, which is useful when the shore-side monitor loses
its connection while the container continues reporting.

Both runs use quality of service 1, or QoS 1. The receiver acknowledges each
publication, and the sender can retry an unacknowledged one. This is
at-least-once delivery, so an application must tolerate duplicates. The broker
also retains the latest publication on the topic. A new matching subscription
receives that value, but retention alone does not provide a history.

In `Latest`, the monitor uses a clean session. Its subscription is discarded
when it disconnects, and a new subscription receives the most recent retained
value when it returns. In `Persistent`, the existing subscription survives and
the broker queues eligible QoS 1 publications during the outage. The
[MIoT broker](../../../src/miot/applications/mqtt/MqttBroker.cc) implements
both retained values and session-based routing.

## Inspect the reconnect in Qtenv

What does a single TCP segment reveal about the missing readings?
In `Persistent` the segment travelling to the monitor carries 77 bytes
of TCP payload at about 7.212 s.

![Qtenv shows tcpseg(l=77) between the switch and the subscriber after the monitor restarts.](qtenv-port.png)

Open the packet view for `broker.app[0]` to separate those bytes into
MQTT messages. The dot in **Relevant Hops** is the broker application.
Both captures show its sends towards TCP.

<a href="../replay/packets/retained.png">
  <img src="../replay/packets/retained.png" alt="Latest sends a connection acknowledgement, a subscription acknowledgement and one 36-byte PUBLISH.">
</a>

**Latest.** After accepting the connection (`type=2`), the broker
acknowledges a new subscription (`type=9`) and publishes the retained
4.1 °C reading (`type=3`, 36 bytes).

<a href="../replay/packets/queued.png">
  <img src="../replay/packets/queued.png" alt="Persistent sends a connection acknowledgement and two queued publications of 41 and 36 bytes at event 627.">
</a>

**Persistent.** At event #627 the broker accepts the connection and
immediately hands both queued publications to TCP. The 41-byte peak
and 36-byte recovery account for all 77 bytes. The time in these rows
is the broker's handoff, earlier than the monitor's receipt.

## What the runs show

The monitor stops at 2 s and returns at 7 s. The container publishes 4.0 °C,
then 12.0 °C during the outage, then 4.1 °C before the monitor returns.

| Configuration | Delivered readings | Spike received? |
| --- | ---: | --- |
| Latest | 2 | No |
| Persistent | 3 | Yes |

Both monitors recover the 4.1 °C reading. Only the persistent session
also delivers the 12.0 °C spike. To recover it, the monitor needed a
subscription before the outage and a QoS level eligible for queueing. The broker had to keep
that session and its messages. For a durable temperature history,
archive the readings separately.

## What is measured

The seed-zero runs record MQTT handoffs and deliveries. The analysis identifies
the readings by their distinct payload sizes. The last payload is `4.1_`,
where the underscore distinguishes it from `4.0`. The replay presents those
recorded events. The temperatures and outage are scripted. The model does not
simulate refrigeration, cargo damage or finite queue capacity.
