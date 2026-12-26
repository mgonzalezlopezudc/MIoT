# A bag goes unread

<iframe class="replay-preview" title="A bag goes unread comparison" src="../replay/index.html?preview#baggage"></iframe>

<a href="../replay/index.html#baggage">Play both runs</a> · [Simulation settings](omnetpp.ini) · [Trace analysis](scenario.py)

Bag 6 passes the reader first. At 2.4 s it has already left the reading
zone. One reader knows its name. The other has yet to identify a single
bag. Choose **Key moment**, then step forward to see both readers find
bag 5.

The [IATA Resolution 753 implementation guide](https://www.iata.org/contentassets/5c4aa8b8b3b1432697d2bf3301450684/reso753-implementation-guide---2023_issue-4.0.pdf#page=22)
describes tracking bags at handling points. This experiment asks a
narrower question. Can a nearby Bluetooth LE scanner identify a tag
during one pass? The identifiers are fictional. The scenario models one
checkpoint and makes no claim about airline compliance or deployment.

| Run | Base advertising interval | Bags identified | Advertising packets in 11 s |
| --- | --- | --- | --- |
| SlowTags | 2 s | 5 of 6 | 108 |
| FastTags | 250 ms | 6 of 6 | 759 |

The count includes advertisements across three channels from all six
tags throughout the run. It excludes scan requests and responses.
In this pass the shorter interval costs about seven times as many
advertising packets for one additional identification. Packet counts
alone cannot tell us battery life.

## Why the first bag matters

The six tags start four metres apart and travel at 2.5 m/s. The reader
sits one metre to the side of the belt at the 26 m mark. Bag 6 starts at
22 m, so it reaches the reader after 1.6 s. Its first advertising event
starts at 0.725 s in both runs. With a two-second interval, the next
event cannot start before 2.725 s. The bag passes the reader in between.

In `FastTags`, pause just before event **1193**. In **Message/Packet
Traffic**, enable the regular expression filter
`reader.*tag\[5\]|tag\[5\].*reader`. Qtenv numbers modules from zero,
so `tag[5]` is BAG-6.

![Qtenv shows three advertisements without a reply, then an advertisement, request and response between tag 5 and the reader.](../replay/packets/ble-scan.png)

The first three rows show one advertising event on channels 37, 38
and 39. The arrows tell us where the radio signals went. A successful
read requires a reply and a decoded name. In the first row the signal
at the reader is too weak. Compare channel 37 in the two runs.

| Advertising event | Time (s) | Power at reader | Outcome |
| --- | --- | --- | --- |
| First, both runs | 0.725000 | 17.05 pW | Below the receiver threshold |
| Second, FastTags | 0.983734 | 29.24 pW | The reader requests the name. |
| Second, SlowTags | 2.733734 | 10.92 pW | The bag has already passed. |

The receiver threshold of −76 dBm is about **25.12 picowatts** (pW).
The powers come from the reader radio's `Reception started` records.
The selected rows show how the extra opportunity in `FastTags` lets
the reader learn the name before the bag reaches the 26 m mark.

## Follow the scan on channel 37

The reader uses **active scanning**. It can ask for more information
during discovery without first opening a connection. Read the diagram
from top to bottom. The numbers next to the arrows are the sender
events in the highlighted rows above.

![An advertisement, scan request and scan response complete in 812 microseconds, including two 150 microsecond gaps.](scan.svg)

| Sender event | Start (s) | Receiver event | What the receiver learns |
| --- | --- | --- | --- |
| 1140 | 0.983734 | 1154 | The advertisement gives the tag address and flags. The name is still unknown. |
| 1159 | 0.984036 | 1173 | The scanner asks this particular tag for its scan response. |
| 1177 | 0.984362 | 1191 | The reader validates the response containing the name. |

Switch to **Log** and filter for `BLE rx event=0|BLE name|Belt reader`
with **Regular expression** enabled. The capture includes the event
headers so you can identify the receiving module.

![Qtenv logs a valid reception at the reader, tag and reader in turn. At event 1192 the host identifies BAG-6.](../replay/packets/ble-name.png)

In the response, find `06 09 42 41 47 2d 36`. The first byte gives
the field length, six bytes. Type 9 means **Complete Local Name**.
The five remaining bytes spell `BAG-6`. At **1192**, the reader host
matches the number 6 to the low byte of the sender's address and
records the identification. The controller filters duplicate reports.

[![Qtenv shows tag 5 approaching the reader. The log records BAG-6 at event 1192.](../replay/packets/baggage.png)](../replay/packets/baggage.png)

Choose **Timing** and compare **Name received** with **Pass reader**.
The reader knows BAG-6 at 0.984546 s, about **615 ms before** the bag
passes the reader. The slow run has no corresponding name.

## Repeat the pass

After building MIoT, run from the project root. In Qtenv choose **Run Until**
and stop before event 1193 to inspect the first name.

```bash
source setenv
python3 showcases/applications/run.py baggage
cd showcases/applications/baggage
miot --release -u Qtenv -c FastTags -r 0
```

The [network](BaggageNetwork.ned) uses moving radios. The scanner listens
for 39 ms every 40 ms. Each tag adds a random delay of up to 10 ms after
each base interval. The paired runs share starting phases and seed 0.
The chosen 1 µW transmit power and −76 dBm receiver threshold give a
short read zone under free-space propagation. The replay draws a
proximity band and marks a missing name 0.7 s after passage. That display
rule never controls reception.

These choices isolate the time available for discovery. A real belt
has metalwork, changing bag orientations, other transmitters and varying
tag placement. One pass with these settings cannot estimate a read
probability for an airport.
