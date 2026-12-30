# The broken mountain link

<iframe class="replay-preview" title="The broken mountain link comparison" src="../replay/index.html?preview#alpine"></iframe>

<a href="../replay/index.html#alpine">Play both runs</a> · [Simulation settings](omnetpp.ini) · [Network](AlpineNetwork.ned) · [Trace analysis](scenario.py)

At 10 s the wind at the summit triples. The valley display still reads
**8 m/s**. Choose **Key moment** and compare the age of the last reading
in each run. Which display has heard from the summit since the gust began?

## A detour through relay B

An anemometer above a cable car station offers a 24-byte UDP reading every
half second from 4 to 15.5 s. A packet needs two radio hops to reach
the valley. At 9 s the experiment cuts the link between the anemometer
and relay A in both directions. Reading 10, sent just then, is lost in
both runs. The next reading takes a different path in only one of them.

![The anemometer at node 3 can reach the valley at node 0 through relay A at node 1 or relay B at node 2. The link to A fails at 9 s.](qtenv-alpine.png)

| Run 0 | Via A | Via B | Received in the valley | First delivery from a post-fault send |
| --- | ---: | ---: | ---: | --- |
| A · Fixed route | 10 | 0 | 10 of 24 | None by 18 s |
| B · RPL adaptive route | 10 | 13 | 23 of 24 | 9.509504 s |

In A, [static routes](../../../examples/rpl/fixed.xml) keep pointing at
relay A. In B, RPL, the IPv6 routing protocol for low-power and lossy
networks, lets the sensor change its **parent**, the neighbour it uses
to reach the valley. The sensor selects B at 9.021680 s. The route
changes in 21.680 ms, yet a new reading takes almost 510 ms to arrive.
Most of that time goes into waiting for the next sample.

## Follow reading 11 in Qtenv

Run `miot --release -u Qtenv -c Adaptive -r 0` from this folder.
Press **Ctrl+F5**, enter 10 s and filter **Message/Packet Traffic**
for `UdpBasicAppData-11`.

<a href="../replay/packets/alpine.png">
  <img src="../replay/packets/alpine.png" alt="The sensor sends reading 11 after the route change. Relay B handles the next hop toward the valley.">
</a>

Six rows show **two radio transmissions**. The first three rows share
sender event #4836. The sensor, `node[3]`, starts transmitting at
9.500960 s. At #4864, relay B, `node[2]`, starts forwarding the reading
at 9.506304 s. Qtenv lists each signal sent to another radio, even if
that radio cannot decode the frame.

To check reception, open **Event record** in the replay, choose the
send at 9.500000 s and step forward twice. Relay B finishes receiving
reading 11 at 9.504160 s. The valley application receives it at 9.509504 s.
The moving dot interpolates between these observations. Its travel
includes channel access and forwarding delays.

## What the wind display measures

The [collection monitor](../../../src/miot/routing/rpl/CollectionMonitor.cc)
correlates UDP sequence numbers at the source, each relay's adaptation
layer and the sink. The analysis matches each delivery to a successful
reception at the selected relay. Neither run has duplicate deliveries or
readings pending at the 18 s limit.

The replay assigns 8 m/s to readings generated before 10 s and 24 m/s
thereafter. Reading 12 brings the gust to the adaptive display at
10.009504 s. The fixed display keeps the value sampled at 8.5 s.
The UDP packets carry sequence numbers. Wind, terrain and gondola motion
are illustrations.

The radios use a small diamond with an 11 m range limit. The
[link schedule](../../../src/miot/routing/rpl/ScheduledPathLoss.cc)
also blocks the sensor–B path for the first 40 ms of every second before
the failure. Relay B starts routing 600 ms late in the adaptive run.
These choices make one route change easy to study. The results describe
one seed and this schedule.

## Reproduce the comparison

With a release build, run both simulations from the repository root.
The output directory holds the raw recordings and `alpine.json`.

```bash
source setenv
output=$(mktemp -d)
python3 showcases/applications/run.py alpine --output "$output"
```
