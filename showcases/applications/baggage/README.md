# A bag goes unread

[Play both runs](../replay/index.html#baggage) · [Simulation settings](omnetpp.ini) · [Trace analysis](scenario.py)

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

With a 250 ms interval the tag advertises again at about 0.984 s. The
reader uses **active scanning**. It hears an address and asks the tag for
more information without opening a connection. The tag sends its name in
a scan response. The application accepts a name when the bag number also
matches the low byte of the sender's address. The controller filters
duplicate reports.

[![Qtenv shows tag 5 approaching the reader. The log records BAG-6 at event 1192.](../replay/packets/baggage.png)](../replay/packets/baggage.png)

In `FastTags`, follow this exchange on primary channel 37. Qtenv numbers
the six tag modules from zero, so `tag[5]` is BAG-6.

| Time (s) | Observation |
| --- | --- |
| 0.983734 | The tag starts an advertisement with its address and flags. |
| 0.984036 | The reader starts a scan request addressed to that tag. |
| 0.984362 | The tag starts its response with the name field `06 09 42 41 47 2d 36`. |
| 0.984546 | The reader reports the complete local name BAG-6 at event 1192. |

The name field begins with length 6 and type 9. The next five bytes spell
`BAG-6`. The reader counts this identification only after receiving the
response. **Timing** separates the identification from the instant each
bag passes the 26 m mark.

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
