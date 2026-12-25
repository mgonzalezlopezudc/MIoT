# Conveyor sorting

<iframe class="replay-preview" title="Conveyor sorting comparison" src="../replay/index.html?preview#conveyor"></iframe>

<a href="../replay/index.html#conveyor">Play both runs</a> · [Simulation settings](omnetpp.ini) · [Trace analysis](scenario.py)

A scanner reports each package to a controller over an IEEE 802.15.4 link and waits for a decision. A package reaches its diverter 10, 50, or 180 ms after the scan, representing three distances at a fixed belt speed. The replay uses four packages per distance. A decision received by the deadline sorts the package. Late packages pass the diverter.

The simulation runs twelve exchanges on the same two-node personal area network (PAN). `Poll` sends the scan during the contention access period and polls for the buffered reply. `ReservedSlots` uses reserved transmit and receive Guaranteed Time Slots (GTS). The replay reads the scanner's original data request and both MAC data delivery callbacks from the event log. Scan-to-decision latency excludes the setup and teardown between packages.

| Access policy | Sorted on time | Median scan-to-decision latency |
|---|---:|---:|
| Poll during open access | 8/12 | 11.26 ms |
| Bidirectional GTS | 4/12 | 146.24 ms |

The scanner requests the uplink slot first. The coordinator assigns slots from the end of the superframe, so the reserved uplink reaches the controller after the downlink slot has passed. The radio send records show a new beacon between reception of the scan and transmission of the reply in every reserved exchange. The first reply waits 117.70 ms after the controller receives the scan, compared with 7.49 ms with polling. The quiet two-node link shows how slot order matters for a request and reply with a shared deadline.
