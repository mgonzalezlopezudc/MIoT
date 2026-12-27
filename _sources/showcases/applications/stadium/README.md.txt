# Stadium light show

<iframe class="replay-preview" title="Stadium light show comparison" src="../replay/index.html?preview#stadium"></iframe>

<a href="../replay/index.html#stadium">Play both runs</a> · [Simulation settings](omnetpp.ini) · [Trace analysis](scenario.py)

A stadium controller can publish one colour cue to many MQTT
subscribers. The broker forwards a separate copy to each wristband,
and the copies can arrive at different times. If each wristband acts
on receipt, one publication can produce a visible wave across the crowd.

Put a future time in the cue and let each wristband wait for that
instant. If all the copies arrive early, what will limit the precision
of the light show? Think about the clocks on the wristbands before
comparing the two replays.

## One cue reaches every subscriber

The wristbands subscribe to `arena/cue` using MQTT over TCP. The show
controller publishes just once per beat. The broker matches the topic and
forwards a copy over each subscriber's TCP connection. A new wristband can
join by subscribing, without any change to the controller. This workload uses
MQTT quality of service level 0, which hands off each publication to TCP
without an MQTT delivery acknowledgement.
[MIoT MQTT broker](../../../src/miot/applications/mqtt/MqttBroker.cc)

The first publication leaves the controller at about 1.108 s and reaches the
broker at 1.110 s. The broker sends 24 copies. The first wristband receives
its copy at about 1.115 s and the last at 1.181 s. Each copy carries the same
colour and the same target time of 1.240 s. The switched Ethernet model uses
4–70 ms of one-way delay on the wristband links as a proxy for uneven
distribution delays across the arena.
[Cue workload](cues.xml)

## Follow the first cue in Qtenv

![Six wristbands glow cyan while the switch is still delivering the first cue to the other 18.](qtenv-stadium.png)

At about 1.129 s in `Immediate`, the first six wristbands have turned
cyan. The rest are still dark. The red markers show packets in flight.
Run `Timed` to see the same packets arrive while all 24 bulbs wait for
the beat at 1.240 s. On later beats, each bulb keeps its previous colour
until the new cue takes effect.

<a href="../replay/packets/cue.png">
  <img src="../replay/packets/cue.png" alt="Selected hops of the first MQTT publication from control through the broker to three wristbands.">
</a>

Read the **Relevant Hops** column from top to bottom. Events #3569 and
#3576 carry one `PUBLISH` (`type=3`) from the controller to the broker.
The next rows show three of the broker's 24 copies leaving for separate
connections. The switch sends them within a fraction of a millisecond
of each other. **Sending Time** is in seconds and excludes the remaining
link delay. Compare it with the arrival times in the replay to see why
a single publication can still produce a visible wave.

## What makes the flash line up

The replay uses measured MQTT application delivery times. `Immediate` changes
colour at delivery. `Timed` queues the colour for the time in the cue, with a
prescribed local timer error of −1.2 to +1.2 ms. A cue that reaches a
wristband after its local trigger time lights it on arrival. The wristbands
can line up their flashes only if the cue arrives in time.

| Actuation policy | MQTT deliveries | Worst flash spread | Beats within 5 ms |
|---|---:|---:|---:|
| On receipt | 72/72 | 66.15 ms | 0/3 |
| Timed | 72/72 | 2.40 ms | 3/3 |

The worst spread falls from **66.15 ms** on receipt to **2.40 ms** with
timed actuation. Flash spread is the interval between the first and last
wristband firing for a cue. Every delivery is at least 58.76 ms early in these runs, so local
timer error determines the timed spread. The replay assumes synchronised
clocks with the stated errors and instantaneous LED actuation. MQTT itself
provides no shared clock.
