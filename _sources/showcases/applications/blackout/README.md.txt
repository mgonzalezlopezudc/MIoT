# Streetlight outage detection

<iframe class="replay-preview" title="Streetlight outage detection comparison" src="../replay/index.html?preview#blackout"></iframe>

<a href="../replay/index.html#blackout">Play both runs</a> · [Simulation settings](omnetpp.ini) · [Trace analysis](scenario.py)

Eight streetlights connect at staggered times. Each registers an MQTT Will,
an offline message the broker sends when it decides that the connection has
failed. At 1.5 s all eight outbound Ethernet links begin corrupting every
frame. The links are restored at 20 s. The control client subscribes before
the outage. The only difference between runs is the keepalive interval.

| Keepalive | Wills received | Delay until last Will | Reconnected |
| --- | ---: | ---: | ---: |
| 2 s | 8 of 8 | 2.66 s | 8 of 8 |
| 8 s | 8 of 8 | 11.66 s | 8 of 8 |

The control client's delivery vector measures the Wills. Unique payload sizes
identify the eight devices. Each client's connection vector measures its
reconnection. These seed-zero results reflect the broker's deadline of 1.5
times the keepalive and each failure's phase relative to the last received
packet, plus network delivery time. They are not universal fixed latencies.
The outage affects communication links. It does not model electric power or
prove that the lamps themselves are dark. Reconnection is observed at the
clients and is not an explicit online status publication to control.
