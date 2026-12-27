# Review 39 · Protocol observations and timing

All 20 priority-two and five priority-three findings from
[qualification 36](../36/README.md) have been adjudicated. This review
also covers four priority-four findings on DTLS and MQTT-SN, leaving
118 priority-four findings. The [29 native fixtures](native.csv)
passed debug and release. A separate reviewer assessed each fixture,
the shared DTLS helper and the [updated register](requirements.csv).

Use the [dispositions](dispositions.csv) to compare the original question,
the final observation and its limits. The [complete claims](claims.csv)
include other checks in the same files. The [review records](reviews.csv)
bind those claims to the sources. The comparison revision is `1d08726`.

## What changed

* **6LoWPAN** checks the destination of Packet Too Big, requires a matching
  ACK and success at the same simulation time, and varies the order of
  first fragments independently of the trailing fragments. Matching by
  arrival order alone can no longer satisfy both reassembly cases. The
  registration example distinguishes delayed confirmation from the
  observed counts with a silent authority.
* **CoAP** checks the server input for each replay before accepting the
  second matching ACK. Tagged PUTs must identify the intended resource.
* **DTLS** checks the logical KeyUpdate identity, retry random and record
  numbering. Negative ACK checks walk the represented records of a
  datagram. Several fixtures now retain failure state outside event
  selectors because a failed selector can simply skip an event.
  A packed-handshake check explicitly selects a profile that sends an ACK.
* **IEEE 802.15.4** checks the draw count from selection through completion,
  leaves a late request pending past the end of the access period, tags
  the in-window receive probe and verifies a nondefault coordinator short
  address before leaving. A failed beacon request advances the sequence
  number, but the test cannot locate the frame construction event.
* **MQTT-SN** checks topic and payload identity on retransmission, topic
  names during registration repair, and gateway-side poll and drain
  ordering. Delivery before PUBREL is a profile choice.

## Limits on standards evidence

The drifting-clock test measures a grid anchored at the child's reception
of a beacon. An error in alignment to the coordinator's transmission
could pass. The register moves `radio-034` to related evidence for
`IEEE802154-SUPERFRAME-6` and records why. Two direct examples remain.
The register still has 572 decisions with direct examples out of 597.
This is a focused follow-up. The last full audit retains its original
findings and evidence.
