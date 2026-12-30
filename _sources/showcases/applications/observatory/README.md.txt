# A window for meteors

<iframe class="replay-preview" title="A window for meteors comparison" src="../replay/index.html?preview#observatory"></iframe>

<a href="../replay/index.html#observatory">Play both runs</a> · [Simulation settings](omnetpp.ini) · [Network](ObservatoryNetwork.ned) · [Trace analysis](scenario.py)

The meteor shower begins at 320 s. In both runs the observatory
controller wakes before then. Choose **Key moment** and look at the two
domes. Why is one still closed?

## Two deadlines

The controller uses Lightweight Machine to Machine (LwM2M) to register with
a management server. In **Queue Mode**, the server can hold work for a
sleeping device. Here the controller requests a 300 s registration and
sends no automatic refresh. An Update from the controller can renew the
registration and tell the server that the device is reachable again.

The server accepts the registration at 1.001 s. At 121.001 s it queues a
Write for the dome. That leaves **180 seconds** before the original
registration expires. The crucial deadline comes almost 19 seconds before
the meteor shower.

| Run 0 | Update sent | What happens to the Write |
| --- | ---: | --- |
| A · Wake after expiry | 311.002 s | The registration expires at 301.001 s. The server discards its pending command. |
| B · Wake before expiry | 291.002 s | The server sends the Write at 291.003 s and receives the successful response at 291.005 s. |

In A the controller registers again, but the new registration has an empty
queue. In B the Update extends the registration. The marker at 301.001 s
in both panels shows the **original** deadline. The server held the Write
for about 170.002 s in B. Sending it and receiving the reply took another
2.031 ms.

## Find the command in Qtenv

![The controller on the mountain connects through a switch to the server that holds the command queue.](qtenv-observatory.png)

Run `miot --release -u Qtenv -c Timely -r 0` from this folder. Press
**Ctrl+F5** and enter 292 s. Filter **Message/Packet Traffic** for
`CoAP`. CoAP carries both the Update and the Write.

<a href="../replay/packets/observatory.png">
  <img src="../replay/packets/observatory.png" alt="At 291 s the server replies to Update 45892 and immediately sends Write 57043. The controller acknowledges Write 57043 with 2.04 Changed.">
</a>

Match the message identifiers in the **Info** column. The request at
event #54 uses 45892. The server answers it at #81. Event #84 starts
a new request in the opposite direction with identifier 57043.
The switch forwards that request at #98. Its reply at #115 carries
`2.04 Changed` and reaches the switch's outgoing link at #122. The
server's success counter confirms completion. The switch also forwards
the client's Update to the idle updater host at #62. Only the server
answers it.

## What the simulation measures

The server writes the integer `1` to a local resource at `/33600/0/0`.
The analysis uses upstream packet sizes, selected packet times, the
queue-wait and request-latency vectors and the server's command counts.
It calculates the enqueue time and original deadline from registration
acceptance and the configured intervals. The replay starts an eight-second
opening movement on the successful response. The dome, motor and shower
from 320 to 340 s are illustrations.

The [server](../../../src/miot/applications/lwm2m/LwM2mServer.cc) owns
the queue. The [client](../../../src/miot/applications/lwm2m/LwM2mClient.cc)
schedules its wake from receipt of the registration reply. This comparison
uses one wired link to each host and one command. It measures no radio energy.

## Reproduce the comparison

With a release build, run both 350 s simulations from the repository root.
The output directory holds the raw recordings and `observatory.json`.

```bash
source setenv
output=$(mktemp -d)
python3 showcases/applications/run.py observatory --output "$output"
```
