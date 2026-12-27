# Drone sensor flyby

<iframe class="replay-preview" title="Drone sensor flyby comparison" src="../replay/index.html?preview#drone"></iframe>

<a href="../replay/index.html#drone">Play both runs</a> · [Simulation settings](omnetpp.ini) · [Trace analysis](scenario.py)

A passing drone gives each ground sensor only a brief opportunity to
upload its measurements. MQTT-SN can discover a gateway and register
a topic during contact, or it can publish to a preconfigured gateway
and topic without opening a session. The first approach acquires its
settings at runtime. The second saves setup time but also uses QoS −1,
which has no MQTT-SN delivery acknowledgement.

The fourth sensor wakes at 11.6 s. Start a stopwatch there and stop
it at the first publication. How much of that interval passes before
the sensor even sends its first search?

## What happens during contact

The drone flies at 20 m/s past five sensors. Each wakes 0.4 s before the
drone passes its closest point. MQTT-SN, MQTT for Sensor Networks, carries
the sensor publications over UDP on an ad hoc IEEE 802.11 link. A publication
carries a short topic identifier. The drone's gateway maps that identifier to
the MQTT topic name and forwards the sample to an onboard MQTT broker. A
subscriber on each topic records that sensor's deliveries.
[MQTT-SN client](../../../src/miot/applications/mqttsn/MqttSnClient.cc) · [MQTT-SN gateway](../../../src/miot/applications/mqttsn/MqttSnGateway.cc)

In `Discovery`, a sensor broadcasts `SEARCHGW` after a random delay of up
to 0.8 s. The drone replies with `GWINFO`. The sensor opens a session with
`CONNECT` and `CONNACK`, then obtains a topic identifier with `REGISTER`
and `REGACK` before its first `PUBLISH`. The four-sample schedule starts
when the session opens, with samples spaced 200 ms apart. For the fourth
sensor, the first sample arrives at 12.299 s. Its second publication starts
at about 12.497 s, after the radio contact ends.

Across all five sensors at seed 0, `Discovery` delivers **16 of 20**
samples and completes **3 of 5** uploads. The fourth sensor illustrates
the cause of one missed opportunity. It wakes at 11.6 s, but its first
search begins at 12.296 s. The six setup packets take about 3 ms,
leaving much of the contact already spent before the first publication.

## What preconfiguration buys

In `Connectionless`, the sensor already knows the gateway address and
both sides know the topic identifier. The fourth sensor sends immediately
at 11.6 s and fits all four publications into the same contact. Across
the five sensors, all 20 samples arrive in this run. MQTT-SN
quality of service (QoS) −1 avoids session setup and has no MQTT-SN
acknowledgement for successful delivery. Discovery can find a gateway and
establish topic bindings at runtime. Connectionless operation trades that
flexibility for more time to publish when contact is brief.

## Count the setup packets in Qtenv

![The fourth sensor transmits to the drone. The medium also distributes the signal to the other field radios.](qtenv-drone.png)

In `Connectionless`, the fourth sensor transmits at 11.6 s as the drone
approaches the 240 m mark. The dashed line traces the flight. Qtenv
exaggerates the distances perpendicular to the track so you can see
each radio. Filter the packet view to `sensor[3]` and `drone` during
the fourth contact.

<a href="../replay/packets/discovery.png">
  <img src="../replay/packets/discovery.png" alt="Discovery exchanges six setup messages before the first MQTT-SN publication at 12.299 s.">
</a>

**Discovery.** Read the `type` values in pairs. Types 1 and 2 find the
gateway, 4 and 5 open the session, and 10 and 11 register the topic.
Only the last row, type 12, sends a sample. Compare the
11.6 s wake-up with the first search at 12.296 s and the publication
at 12.299 s. Which interval could you shorten by changing the search delay?

<a href="../replay/packets/direct.png">
  <img src="../replay/packets/direct.png" alt="Connectionless sends four type 12 publications on predefined topic 4 between 11.6 and 12.2 s.">
</a>

**Connectionless.** All four rows are publications. `kind=1` selects
the predefined identifier, here 4 for `sample/3`. The gateway maps it
to the same topic that discovery bound dynamically to identifier 1.

## How long is the contact?

The replay uses INET mobility positions, MQTT-SN packet timings, and actual
subscriber deliveries. The 12 m unit-disk radio gives about 0.9 to 1.1 s
of contact per sensor under the specified path. Those windows are properties
of the modelled geometry and range.
