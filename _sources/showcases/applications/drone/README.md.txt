# Drone sensor flyby

<iframe class="replay-preview" title="Drone sensor flyby comparison" src="../replay/index.html?preview#drone"></iframe>

<a href="../replay/index.html#drone">Play both runs</a> · [Simulation settings](omnetpp.ini) · [Trace analysis](scenario.py)

A drone flies at 20 m/s past five sensors, carrying an MQTT-SN gateway,
MQTT broker, and subscribers. Each sensor wakes 0.4 s before the drone passes
its closest point and has four samples to upload, spaced by 200 ms. The
wireless model uses an IEEE 802.11 ad hoc link with a 12 m unit-disk range.
The flight path comes from the INET mobility trace, and the range and geometry
give roughly 0.9 to 1.1 s of contact per sensor.

In **Discovery**, a sensor searches for the gateway after a random delay of
up to 0.8 s. The sample schedule starts once the session opens, with MQTT-SN
topic registration before the first publish. In **Connectionless**, the
gateway address and topic identifiers are preconfigured. QoS −1 permits
publishing as soon as the sensor wakes, without an application acknowledgment.

At seed 0, discovery delivers **16 of 20 samples** and collects a full set from
**3 of 5 sensors**. Connectionless delivery collects **20 of 20**, with a
complete set from **all five sensors**. Separate topic subscriptions on the
drone attribute application deliveries to the originating sensor. The event
timeline records actual MQTT-SN sends and receives alongside those deliveries.
