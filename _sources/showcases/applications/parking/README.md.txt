# Parking guidance

<iframe class="replay-preview" title="Parking guidance comparison" src="../replay/index.html?preview#parking"></iframe>

<a href="../replay/index.html#parking">Play both runs</a> · [Simulation settings](omnetpp.ini) · [Trace analysis](scenario.py)

A parking sign can receive every MQTT publication and still show an
outdated space if a sensor has yet to report a change. MQTT quality of
service governs delivery of a publication. The sensor's reporting policy
determines when that publication exists.

At 4 s a driver checks space 1, which became occupied almost a second
earlier. What was the last update the sign could have received?
Answer once for a sensor reporting on a timer and once for a sensor
reporting each change.

## How an update reaches a driver

Each sensor publishes its space's state to its own MQTT topic. The display
subscribes to `parking/+/status`, where `+` matches a single space identifier.
The [MIoT broker](../../../src/miot/applications/mqtt/MqttBroker.cc)
matches each publication to that subscription and forwards it. One
connection to the broker lets the display follow all three sensors.

Publications and subscriptions use quality of service 1, or QoS 1. Each leg
uses acknowledgements, with possible retransmission and duplicate delivery.
QoS 1 helps deliver a publication but cannot make an old measurement current.
Freshness also depends on when the sensor sends an update.

## Trace one occupied space in Qtenv

![A 4-byte MQTT acknowledgement travels back to publisher zero as the 25-byte publication travels to the sign.](qtenv-parking.png)

In `EventDriven`, space 1 is `publisher[0]` and the sign is
`subscriber`. At about 3.112 s the switch carries two different TCP
payloads. One acknowledges the sensor and the other updates the sign.

<a href="../replay/packets/occupancy.png">
  <img src="../replay/packets/occupancy.png" alt="The broker acknowledges publication 2 and forwards the occupancy change as publication 4, acknowledged by the subscriber.">
</a>

Follow `parking/0/status` through the switch. The sensor's `PUBLISH`
(`type=3`) uses identifier 2. The broker assigns identifier 4 on the
sign's connection. Each `PUBACK` (`type=4`) repeats the identifier on
its own connection. The sensor can thus get its acknowledgement before
the sign has confirmed receipt. The replay updates the sign on the
subscriber's delivery event.

## Compare the two update policies

All three spaces start free. Space 1 becomes occupied at about 3.1 s, space 2
at 5.1 s and space 3 at 7.1 s. Space 2 becomes free again at 9.1 s. The
periodic sensors report at offsets 1, 6 and 11 s after connecting. The event
sensors send an initial state and then report each change.

Four independent drivers check the display at 4, 6.5, 8 and 10 s. Each
selects the lowest-numbered advertised free space. A choice is wrong when
that space is actually occupied.

| Policy | Wrong choices | Received updates |
| --- | ---: | ---: |
| Periodic | 3 of 4 checks | 9 |
| Event-driven | 0 of 4 checks | 7 |

Three of four periodic choices are wrong, while all four event-driven
choices reflect the actual occupancy in this schedule. At 4 s the
periodic display still offers occupied space 1, while the event display
offers space 2. At 8 s the event display offers no space, while the
periodic display still offers occupied space 3. Event updates reduce delay in
this example, but frequent changes could produce more messages than periodic
sampling.

## What is measured

The subscriber's delivery vector identifies each space and state by a distinct
payload size. The event-policy handoffs establish the shared scripted change
times. The replay reconstructs driver choices from those traces. Choices do not
alter occupancy, and there are no separate simulated vehicles, travel,
reservations or sensor errors.
