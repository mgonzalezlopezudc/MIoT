# Streetlight outage detection

<iframe class="replay-preview" title="Streetlight outage detection comparison" src="../replay/index.html?preview#blackout"></iframe>

<a href="../replay/index.html#blackout">Play both runs</a> · [Simulation settings](omnetpp.ini) · [Trace analysis](scenario.py)

A control room needs to know when a streetlight stops communicating.
MQTT can turn prolonged silence into a notification using a keepalive
timer and a prearranged Will. The choice of timer matters because a
short interval detects silence sooner and also causes idle clients to
send liveness traffic more often.

At 1.5 s all eight lamps lose their outbound links together. They
still have power. Will eight outage reports arrive together too?
Look for the last message the broker heard from each lamp before
starting its timer.

## How MQTT reports silence

Each light connects to a broker and registers a Will, a publication the broker
can send if the connection ends unexpectedly. The control client subscribes
to `street/+/status`. The `+` matches one topic level, so the subscription
covers the lights' `street/light/status` topic. The broker forwards each Will
to control with quality of service 1, which uses acknowledgements and may
redeliver an unacknowledged message.

A keepalive interval bounds how long an idle client waits before sending a
liveness packet. Here the broken outbound link prevents those packets from
reaching the broker. The [MIoT broker](../../../src/miot/applications/mqtt/MqttBroker.cc)
sets a deadline at 1.5 times the keepalive after the last received MQTT packet.
When it expires, the broker routes the light's Will. Control learns that a light
has gone silent without polling it. The Will can't tell control why.

## Follow the outage

The lights connect at staggered times. At 1.5 s all eight outbound links begin
corrupting every frame, and at 20 s they are restored. The different connection
phases give the lights different expiry times even though the failure is
simultaneous.

| Keepalive | Wills received | Delay until last Will | Reconnected |
| --- | ---: | ---: | ---: |
| 2 s | 8 of 8 | 2.66 s | 8 of 8 |
| 8 s | 8 of 8 | 11.66 s | 8 of 8 |

All eight Wills arrive in each run. The last reaches control 2.66 s
after the outage with a 2 s keepalive and 11.66 s after it with an 8 s
keepalive. Both sets of clients reconnect. The spread reflects the time
of each client's last received packet as well as the timeout.

The control client's delivery vector measures the Wills, whose unique payload
sizes identify the lights. Client connection vectors measure reconnection.
Those results use seed zero and this particular failure timing. The delay can
change with the time since the broker last received a packet.

## Follow the first two Wills in Qtenv

![All eight uplinks are dark. The first Will is on its way to the control subscriber.](qtenv-blackout.png)

A yellow bulb means the uplink is available. All eight bulbs go dark
at 1.5 s, even though the lamps still have power. In `ShortKeepAlive`
the broker closes the first silent connection with a TCP `FIN`. The
26-byte TCP payload on the way to `subscriber` carries the first Will.

Watch for a warning triangle when control receives each Will. At 20 s
the bulbs turn yellow together as the uplinks recover. Each triangle
clears when that light reconnects to MQTT. This last change uses the
client’s own connection state.

<a href="../replay/packets/wills.png">
  <img src="../replay/packets/wills.png" alt="The first two broker publications and matching control acknowledgements have identifiers 1 and 2.">
</a>

The filtered view shows each MQTT `PUBLISH` (`type=3`) and its
`PUBACK` (`type=4`) crossing the switch. Match `id=1` at about 3.106 s
with its acknowledgement, then find `id=2` about 150 ms later. The same
topic carries both Wills. These identifiers pair acknowledgements with
publications on the control connection. The analysis uses the payload
sizes to identify the lights.

## What the replay represents

The replay uses recorded MQTT deliveries and client connection transitions.
The script corrupts Ethernet frames while the lights retain power. A Will
cannot establish whether a lamp is dark. The client records reconnection
locally. It sends no corresponding online status publication to control.
