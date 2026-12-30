# Fireworks on the harbour

<iframe class="replay-preview" title="Fireworks on the harbour comparison" src="../replay/index.html?preview#fireworks"></iframe>

<a href="../replay/index.html#fireworks">Play both runs</a> · [Network](FireworksNetwork.ned) · [Simulation settings](omnetpp.ini) · [Trace analysis](scenario.py)

A choreographer sends nine numbered colour cues to a harbour light display.
The display goes offline at **2 s** and restarts at **8 s**. Its MQTT 5
session lasts 30 s, so the broker keeps its subscription and queues QoS 1
messages while it is away. What happens to the show when the display returns?
Choose **Key moment** to freeze the sky just after the display returns.

| Run | Message Expiry Interval | Cues on return | All cues delivered |
| --- | --- | --- | --- |
| History | Not set | 2, 3, 4, 5, 6 | 9 of 9 |
| FreshOnly | 1 s | 6 | 5 of 9 |

Without a deadline, five different cues arrive together. Reliable delivery
has preserved instructions that have lost their place in the show. With a
one-second lifetime, cues 2–5 expire in the broker's queue, while cue 6 is
still eligible when delivery starts. The display then receives cues 7–9
normally. The runs differ only in the expiry property attached to each
publication. Both preserve the same session and use the same cue schedule.

## How does a one-second cue arrive after 1.104 seconds?

![The display subscribes through a broker that can hold publications while the display is offline.](qtenv-fireworks.png)

Look at **cue 6**. It reaches the broker at 7.110088 s. Its one-second
lifetime would end at 8.110088 s. The broker starts sending at 8.006052 s,
with about 104 ms to spare. The display gets the cue at 8.212096 s.
Once the broker has started onward delivery, the expiry timer no longer
removes this cue.

In Qtenv, open `broker.app[0]` and select **Message/Packet Traffic**.
In History, event 789 shows the broker sending the connection acknowledgement
(`type=2`) and five publications (`type=3`) together. Each publication
produces one burst. In the replay, a gold ring means a cue was sent and
has yet to arrive. A slash marks the instant the broker lets a cue expire.

<a href="../replay/packets/fireworks-history.png">
  <img src="../replay/packets/fireworks-history.png" alt="Five 26-byte publications leave the broker together when the subscriber returns.">
</a>

In FreshOnly, four cues have expired by event 793. The surviving
publication has packet identifier 2 on the broker's outgoing connection.
The payload byte identifies the colour cue as 6. MQTT can assign
different packet identifiers on the two sides of the broker.

<a href="../replay/packets/fireworks-fresh.png">
  <img src="../replay/packets/fireworks-fresh.png" alt="The broker sends just one 31-byte publication alongside the connection acknowledgement.">
</a>

## What the replay measures

The publisher's workload offsets are 1, 3, 4, 5, 6, 7, 9, 11 and 13 s from
its first accepted connection, at 0.108071 s. In run 0, the display resumes
its saved session at 8.008066 s. The queued cues reach the application at
8.212112 s in History. Cue 6 reaches it at 8.212096 s in FreshOnly.
The broker log records expiry and forwarding. The client vectors identify
the saved session and each delivered payload. The replay uses the numbered
bytes to select colours. It illustrates the display without simulating
the physics of fireworks.

## Run and inspect

From the project root, after building the release as described in the
[setup guide](../../../README.md), run both experiments and keep the raw
scalars, vectors, event logs and replay JSON.

```bash
source setenv
output=$(mktemp -d)
python3 showcases/applications/run.py fireworks --output "$output"
```

Use a fresh output directory for each comparison. To inspect either run in
Qtenv, start it from this directory and follow `publisher`, `broker`,
and `subscriber` through the shutdown and restart.

```bash
../../../bin/miot --release -u Qtenv -c History -r 0
../../../bin/miot --release -u Qtenv -c FreshOnly -r 0
```

The table above is one deterministic run per configuration, seed set 0,
with a 15 s horizon, OMNeT++ 6.5.0 and INET 4.8.0. To compare expiry of individual messages with
expiry of a session, try the [MQTT 5 example configurations](../../../examples/mqtt5/omnetpp.ini).
