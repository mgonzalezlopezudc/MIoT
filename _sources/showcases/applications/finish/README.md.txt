# The photo finish

<iframe class="replay-preview" title="The photo finish comparison" src="../replay/index.html?preview#finish"></iframe>

<a href="../replay/index.html#finish">Play both runs</a> · [Network](FinishNetwork.ned) · [Simulation settings](omnetpp.ini) · [Trace analysis](scenario.py)

The camera has the photo. The timing desk has a blank screen. At 3 s the
desk requests the stored frame from the camera, just as two cars cross
the line. The first request never reaches the camera. When the link comes
back half a second later, who will ask for the photo again?

Choose **Key moment** and compare the screens. In the first run the desk
sent a non-confirmable CoAP GET. It made one attempt. In the second it
sent a confirmable GET, which starts a timer while the client waits for
an acknowledgement. When that timer runs out, the desk tries again.

| Run 0 | GET attempts | Result at the desk by 25 s |
| --- | ---: | --- |
| NonConfirmable | 1 | No frame |
| Confirmable | 2 | Frame received at 5.647921 s |

## Follow the retry in Qtenv

![The timing desk on the left reaches the finish camera through an Ethernet switch.](qtenv-finish.png)

The [outage](outage.xml) affects only traffic leaving the desk on the
first Ethernet link. The packet error probability starts at 100% and
falls to zero at 3.5 s. In both runs event 7 shows a packet leaving the
desk. The switch never forwards it, and the camera records no request
at that time.

<a href="../replay/packets/finish-non.png">
  <img src="../replay/packets/finish-non.png" alt="The non-confirmable run shows a single GET leaving the client at 3 seconds.">
</a>

In the confirmable run, find the same message identifier, **45891**, at
events 7 and 16. The second send at 5.645894 s is a retry of the original
GET. Event 23 is the switch forwarding it. At event 34 the camera returns
the content in the acknowledgement. The switch forwards that reply at
event 41. The desk receives it about 2 ms after the retry began.

<a href="../replay/packets/finish-get.png">
  <img src="../replay/packets/finish-get.png" alt="The confirmable GET leaves the desk twice. Only the second reaches the server and elicits an ACK with content.">
</a>

Open **Event record**, select the retry and press **Play**. The replay
slows down the round trip. The camera serves the same
[stored resource](photo.xml) throughout the run. Its 12-byte text value,
`FINISH-FRAME`, stands for the photograph. Receiving this marker puts
the frozen image on the desk screen. The simulation omits image transfer,
camera hardware and race timing.

## Reproduce the exchange

With a release build, run both configurations from the project root.
The last command opens the confirmable run in Qtenv. Use **Message/Packet Traffic** and stop at 6 s.

```bash
source setenv
output=$(mktemp -d)
python3 showcases/applications/run.py finish --output "$output"
cd showcases/applications/finish
miot --release -u Qtenv -c Confirmable -r 0
```

The replay shows the first 8 s. The analysis checks the complete 25 s
simulation, including the delivered payload and the number of requests
the server handled. Both runs use seed set 0. Here the link recovers
before the first retry. A longer interruption could also lose that retry.
