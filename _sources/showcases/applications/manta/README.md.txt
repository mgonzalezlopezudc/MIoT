# Manta after dark

<iframe class="replay-preview" title="Manta after dark comparison" src="../replay/index.html?preview#manta"></iframe>

<a href="../replay/index.html#manta">Play both runs</a> · [Network](MantaNetwork.ned) · [Simulation settings](omnetpp.ini) · [Trace analysis](scenario.py)

A manta glides through a dark aquarium while a camera sends a stream of
updates to a tracking display. Both radios are **above water**. The display
needs each update within 250 ms to keep up. Does delivering every packet
also mean delivering it in time?

At 1.2 s the camera sends its second update. In **Adaptive** it reaches
the display at 1.276 s, before the 1.450 s deadline. In **Hopping** the
same update arrives at 1.536 s. Both runs eventually deliver it. Only
one display can use it within the chosen deadline.

| Run, seed 0 | Delivered by 18 s | Delivered within 250 ms |
| --- | ---: | ---: |
| Hopping, shared hopping cell | 40 / 40 | 1 / 40 |
| Adaptive, autonomous and negotiated cells | 40 / 40 | 40 / 40 |

A cell is a scheduled opportunity to use a radio timeslot and channel.
Both runs hop across channels. Hopping uses the shared cell. Adaptive also
enables the Minimal Scheduling Function (MSF), which adds autonomous and
negotiated cells. A third radio sends periodic multicast traffic on channel
11 in both runs. Scheduling and interference interact in this experiment.
The comparison does not isolate a single collision or establish the effect
of hopping alone. The last update is sent at 8.8 s and arrives at 11.396 s
in Hopping and 8.896 s in Adaptive.

## Read the tracker

Choose **Key moment** at 6.78 s. The camera has sent 29 readings.
One display is still showing reading 22. Its most recent packet spent
1.436 s in transit. The other shows reading 29, which took 86 ms.
The dotted line shows how far the animal has moved from the reported
position. Each square in the strip represents one reading. Grey marks
an outstanding update, green an on-time arrival and amber a late one.
The path ends at the final sample so you can watch the slower tracker
catch up.

![The tracking display sits between the camera and a second transmitter. All three radios are above the tank.](qtenv-manta.png)

## What the replay measures

The simulated camera is `node[0]`, the display is `node[1]`, and the
interferer is `node[2]`. The camera sends 16-byte UDP packets every 200 ms
from 1 s up to 9 s. The simulation continues to 18 s to allow late packets
to drain. The analysis matches the sequence number in each delivered
application payload to the corresponding send time. A reading is on time
if its receive time minus send time is at most 0.250 s. The denominator is
all 40 sent readings, including any that do not arrive. Both runs use the
same offered send times and seed 0.

The manta's path and camera interpretation are illustrations. Packets carry
sequence numbers. The simulation models radio delivery, while the illustrated
coordinates, computer vision and underwater propagation are outside the
model. The 250 ms deadline is a showcase choice. These are two single runs
under a deliberately periodic load and cannot estimate reliability for a
deployed network.

## Inspect the exchange

Look at the second reading in **Message/Packet Traffic**. In Hopping,
event 569 shows the interfering radio sending 83 bytes towards the
display. The camera starts its 54-byte transmission at almost the same
instant. At event 654 the camera tries again, 170 ms later, and the
display acknowledges this attempt at event 665.

<a href="../replay/packets/manta-retry.png">
  <img src="../replay/packets/manta-retry.png" alt="Two radio transmissions at 1.362 s precede a repeat camera transmission and an acknowledgement at 1.535 s.">
</a>

With Adaptive, the camera can send the same update at 1.272 s. The
acknowledgement starts at 1.275 s, well before that competing transmission.
The arrows in the captures show radio sends. The application receive time
determines whether the update met its deadline.

<a href="../replay/packets/manta-cell.png">
  <img src="../replay/packets/manta-cell.png" alt="The Adaptive exchange starts at 1.272 s with an acknowledgement at 1.275 s.">
</a>

From the project root, after building MIoT, run the replay measurements and
open the two configurations in Qtenv. In **Log**, search for
`Dispatching packet to socket` at `node[1].at`. The second reading's
application payload contains sequence 1 in bytes 4–7. Stop after event 688
in Adaptive, or event 673 in Hopping, to see its arrival. Event numbers apply
to run 0 with these settings.

```bash
source setenv
output=$(mktemp -d)
python3 showcases/applications/run.py manta --output "$output"
cd showcases/applications/manta
miot --release -u Qtenv -c Adaptive -r 0
miot --release -u Qtenv -c Hopping -r 0
```

The scenario reuses the [6TiSCH comparison](../../../examples/sixtisch/comparison.ini)
radio settings and bindings. Static IPv6 bindings and close, stationary radios
keep attention on scheduling. The replay's deadline and illustrated path do
not change the simulation.
