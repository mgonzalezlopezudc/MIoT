# Wildfire alarm map

<iframe class="replay-preview" title="Wildfire alarm map comparison" src="../replay/index.html?preview#fire"></iframe>

<a href="../replay/index.html#fire">Play both runs</a> · [Simulation settings](omnetpp.ini) · [Trace analysis](scenario.py)

Four sensors spot a fire at the same instant and share one radio
channel. Each UDP alarm needs two IEEE 802.15.4 frames, so the gateway
needs both fragments before it can deliver the alarm to the map. A
frame lost to contention can therefore prevent a complete alarm.

Would you deliberately delay a fire alarm? Suppose the last of the
four sensors waits 150 ms. It gives the others a chance to finish,
but spends part of its own warning time. Count the complete alarms
that reach the map under each policy.

## How an alarm reaches the gateway

Four sensors detect a prescribed fire front at each of the 2, 4 and 6 s scan
ticks. Each sends one UDP alarm with a 100-byte payload to a gateway beyond
the last row.

UDP lets the sensor send an alarm without first opening a transport
connection. IEEE 802.15.4 provides a shared, short-range radio link, and
6LoWPAN lets the sensor use IPv6 and UDP over the radio despite the 127-byte
frame limit. MIoT compresses the IPv6 and UDP headers and divides this alarm
into two fragments. The gateway acknowledges each radio frame separately
and reassembles the datagram when both fragments have arrived. The incident
map marks an alarm only when the UDP sink receives the reassembled datagram.
[6LoWPAN adaptation](../../../src/miot/linklayer/lowpan/LowpanLayer.cc) · [Native IEEE 802.15.4 MAC](../../../src/miot/linklayer/lowpan/LowpanNativeMac.cc)

## Follow one alarm in Qtenv

![Radio paths for the upper-left sensor's first transmission, including the path to the gateway below.](qtenv-fire.png)

The red paths show one radio transmission from the upper-left sensor
in `Staggered`. The medium also presents the signal to other radios.
Only the path to the gateway at the bottom matters for this alarm.

<a href="../replay/packets/alarm.png">
  <img src="../replay/packets/alarm.png" alt="The gateway acknowledges FRAG1 and FRAGN separately for sensor zero.">
</a>

The packet view filters for that pair of radios. The first fragment
(`FRAG1`) and the subsequent fragment (`FRAGN`) share datagram tag 0.
The offset of 136 counts bytes in the original 148-byte IPv6 datagram,
including its headers. The **Length** column instead counts bytes in
each transmitted frame. The first `native-ack` confirms only the first
frame. The gateway still needs event #106 to reconstruct the alarm.

## Why a short delay improves coverage

After an initial random backoff, each sensor checks whether the channel is
clear before transmitting. Several alarms starting at the same tick can
contend for the same clear interval. The configured retry budget allows one
channel assessment per frame and zero frame retries, so a busy channel or
an unacknowledged transmission can leave the gateway with an incomplete
datagram.

In `Staggered`, the four sensors in a row wait 0, 50, 100 and 150 ms after
detection. At the first tick, the first sensor transmits both fragments and
the sink receives the alarm at about 2.009 s. The second sensor starts at
2.050 s, after that exchange has ended. The last sensor waits 150 ms
before it even tries to send. That delay reduces overlap in this workload.

At seed 0, simultaneous attempts produce **3 of 12** mapped alarms.
Staggering them produces **12 of 12**. This result is consistent with
reduced overlap under the configured retry budget, though it does not
measure every possible loss cause or guarantee the same outcome for
another seed or topology.

The fire front is a straight line advancing through equally spaced rows. The
replay compares those prescribed threshold crossings with the alarms
delivered by the actual simulation. The analysis checks each named alarm in
the event log against the UDP receipt vector and counter. The delivery
counts describe this geometry, seed, and retry budget.
