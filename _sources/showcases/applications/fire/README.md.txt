# Wildfire alarm map

<iframe class="replay-preview" title="Wildfire alarm map comparison" src="../replay/index.html?preview#fire"></iframe>

<a href="../replay/index.html#fire">Play both runs</a> · [Simulation settings](omnetpp.ini) · [Trace analysis](scenario.py)

Twelve sensors mark the passage of a prescribed fire front on an incident map.
Four sensors detect the fire at each of the 2, 4 and 6 s scan ticks. Each sends
one 100-byte UDP alarm over MIoT's native IEEE 802.15.4 MAC and 6LoWPAN
adaptation. The gateway sits beyond the last row of sensors.

In **Simultaneous**, each row reports together. In **Staggered**, the same four
alarms start 0, 50, 100 and 150 ms after the scan tick. The two runs use the
same radio, addressing, and MAC settings. The MAC makes one channel assessment
after its initial random backoff and allows zero frame retries. This deliberately
short retry budget exposes the effect of contention on a one-shot alarm.

With seed 0, the gateway maps **3 of 12 alarms** from simultaneous reporting
and **12 of 12** after staggering. The replay shows when the front actually
reaches each sensor and colors the gateway map from the per-sensor packet
arrivals. The analysis checks arrivals identified in the event log against
the UDP sink's receipt vector and counter.

The front is a straight line advancing through equally spaced rows. The
example models the reporting policy and wireless link using a fixed set of
threshold crossings.
