# Watch a TSCH retry move to a new channel

Start with `Pair`, then repeat with `AckFade`. Both examples send two
16-byte UDP payloads over IPv6, 6LoWPAN and a native 2.4 GHz IEEE 802.15.4
radio pair. The second run attenuates the path while the first enhanced
acknowledgment (ACK) is on air. The receiver has already accepted the DATA
frame. Watch the sender repeat it on another frequency and the receiver
acknowledge it again while delivering the payload just once.

From the MIoT root, with the debug library built, run

```sh
source setenv
cd examples/wireless/tsch
miot --debug -u Cmdenv -f omnetpp.ini -c Pair -r 0 --cmdenv-express-mode=false
miot --debug -u Cmdenv -f omnetpp.ini -c AckFade -r 0 --cmdenv-express-mode=false
```

The `Managed` configuration in [link.inc](../../lowpan/link.inc) supplies
the two EUI-64 addresses, PAN 4660, static IPv6 neighbors and one-meter
separation. `Shared` selects enhanced frames and TSCH and turns off legacy
PAN management. `Pair` uses dedicated transmit and receive cells. Run 0
passes typed frames through the radio and run 1 passes serialized bytes.
The `Window` sweep below adds another iteration variable.

## Read the trace

The absolute slot number (ASN) counts 10 ms slots. Every fifth slot,
starting at ASN 1, the selected cell uses channel offset 2. Look up
`(ASN + 2) % 4` in the configured list `[11, 15, 20, 25]`. The MAC log
reports the selected channel at slot start. The separate `TSCH PHY`
entry records the physical transmission start reported by the radio.

| ASN | Channel | DATA starts | Pair | AckFade |
| --- | --- | --- | --- | --- |
| 1 | 25 | 12.120 ms | First packet | First packet, ACK lost |
| 6 | 11 | 62.120 ms | Second packet | Retry of the first packet |
| 11 | 15 | 112.120 ms | No DATA | Second packet |

For `AckFade`, compare the sender's `TSCH DATA attempts` and
`TSCH ACK timeouts` with the receiver's `TSCH duplicate frames` and the
sink's `packetReceived:count`. The expected counts are 3, 1, 1 and 2.
The path loss operates from 14 to 16 ms. It affects transmissions starting
in that interval, so changing the workload or frame length can move
the ACK out of the fade.

| Configuration | What changes |
| --- | --- |
| Fixed | Both radios remain on channel 11. |
| Disjoint | Receiver hopping uses four different channels. Expect zero deliveries. |
| Shared | A station listens in an empty shared cell. A sender performs clear channel assessment (CCA) before DATA. |
| Contention | Both applications start together. A missing ACK invokes backoff counted in shared opportunities. Compare `TSCH shared cells skipped` across seeds. |
| Window | Shift the local ASN 0 epochs to place DATA at, or one picosecond outside, each end of the receive window. |

In `Window`, runs 0 and 1 place the first symbol at the opening boundary,
2 and 3 just before it, 4 and 5 at the closing boundary, and 6 and 7 just
after it. The model accepts starts from 1,020 through 3,220 µs relative
to the receiver's slot boundary. These offsets include the 3,336 ps
propagation time for this geometry and simulator resolution.

## Model choices

The [controller](../../../src/miot/linklayer/ieee802154/Ieee802154Tsch.cc)
uses the local clock for slot boundaries and physical time for within-slot
events. It implements the O-QPSK 10 ms template with a 2,120 µs DATA
offset, optional 128 µs CCA at 1,800 µs and a 1,000 µs ACK delay after
DATA. Every enhanced ACK carries the signed Time Correction IE. These
examples start with prealigned clocks and omit link security. The selected
four-channel sequence and five-slot schedule are local experiment choices.

For long runs with one static link per node, set
`*.node[*].wlan[0].mac.tschSkipEmptySlots = true` to skip unconfigured
slots while the radio is off. The MAC wakes one slot before the next
configured cell. It still visits each receive opportunity, even with no
queued traffic. A configured clock module, time source, beacon interval
or 6P scheduling function keeps the periodic timer. The default is
`false` so event numbers and event logs remain reproducible.

The controller can select among overlapping slotframes. Ready transmissions
take priority, then the lower slotframe handle, then configuration order.
A shared backoff leaves a dedicated opportunity usable. The managed bridge
pulls the first eligible queued frame, preserves the original for completion
and checks its delivery deadline on every attempt. For version 2 it budgets
104 bytes for extended unicast and 108 for short broadcast, including both
PAN fields in the latter header.

See [IEEE 802.15.4-2024](https://standards.ieee.org/ieee/802.15.4/11041/)
§§10.3.2, 10.3.5 and 10.3.8.1 for scheduling, timing and correction rules.
Continue to the [6TiSCH examples](../../sixtisch/README.md) for scanning,
enhanced beacons, negotiated cells and routing.
