# From one shared cell to a routed 6TiSCH mesh

Start with `Bootstrap` to see how a station acquires the slot clock.
Compare `Adaptive` to see how a sender obtains dedicated capacity from
its parent. Then use `Negotiated` to follow an IPv6 packet across three
independently scheduled radio links. For a controlled comparison of
fixed, hopping and negotiated cells, see the [interference experiment](comparison.md).

The separate [join experiment](join.md) adds enrollment through a proxy
in [join.ini](join.ini).
The examples below start with preconfigured membership.

From the MIoT root, with the debug library built, run

```sh
source setenv
cd examples/sixtisch
miot --debug -u Cmdenv -f omnetpp.ini -c Bootstrap -r 0 --cmdenv-express-mode=false
miot --debug -u Cmdenv -f omnetpp.ini -c Adaptive -r 0 --cmdenv-express-mode=false
miot --debug -u Cmdenv -f routed.ini -c Negotiated -r 0 --cmdenv-express-mode=false
```

Set `--result-dir` to a separate directory for each comparison. In the
two-node examples, run 0 uses typed frames and run 1 serializes them into
bytes before reception. Use `-q runconfig` to inspect the effective
settings. The [TSCH pair](../wireless/tsch/README.md) explains the
underlying radio exchange.

## First contact and delivery deadlines

The proxy-side station in `Bootstrap` announces its clock with an enhanced
beacon (EB) at absolute slot number (ASN) 0. The joining station scans
passively. It accepts a matching EB from its configured time source,
checks the PAN, schedule and hopping identifier, and aligns the next
slot boundary with the observed first symbol. A 101-slot frame at 10 ms
per slot repeats every 1.01 s. The next two shared opportunities carry
UDP, with enhanced ACKs providing time corrections. Another EB is due
at ASN 303.

| Configuration in omnetpp.ini | What to check |
| --- | --- |
| Bootstrap | Two UDP deliveries. The bridge permits up to 6 s from frame preparation. |
| Expiry | The only packet arrives at 5 ms. A 1 s lifetime ends at 1.005 s, before the next cell. The sender makes zero DATA attempts. |
| Fragment | A 180-byte payload requires three fragments. The third contends with the EB at ASN 303. Run 0 retries at ASN 404 and run 1 at ASN 505. Both deliver one UDP datagram by 6 s. |
| MismatchedBeaconKey | A different K1 index prevents initial synchronization. |
| MismatchedDataKey | K1 matches. The receiver rejects DATA carrying a different K2 index. |
| Rejoin | A path outage silences the time source. With a 4 s lease, the node returns to scanning, then aligns to a later EB. |
| ProxyAdvertisement | An [RFC 9032](https://www.rfc-editor.org/rfc/rfc9032.html#section-2) IE advertises proxy priority 4 and network ID `lab`. |
| OtherNetwork | The configured network ID excludes this advertiser. |

The network uses preconfigured channel sequence 1 with four O-QPSK
channels. The MAC models the two [RFC 8180 key roles](https://www.rfc-editor.org/rfc/rfc8180.html#section-4.6)
with separate indices. A two-octet auxiliary header and four-octet ASN
marker consume six bytes. The managed bridge reserves this space before
fragmentation, leaving 98 bytes for an extended unicast. The marker checks
agreement on key role and slot number. Frame contents remain visible.
These simulations provide no cryptographic authentication, confidentiality
or evidence of wire-security interoperability.

## Negotiating capacity

In `Adaptive`, the Minimal Scheduling Function (MSF) uses three slotframes
of equal length. Slotframe 0 carries broadcasts. In slotframe 1, each
receiver derives its own autonomous cell from its EUI-64. The sender
computes the same coordinates on demand using
[the SAX hash](https://www.rfc-editor.org/rfc/rfc9033.html#appendix-A).
The 6top Protocol (6P) then negotiates a pair of dedicated links in
slotframe 2.

```mermaid
sequenceDiagram
    participant A as Sender
    participant B as Parent
    B->>A: EB, ASN 0
    A->>B: 6P ADD, ASN 91, five candidates
    B-->>A: Enhanced ACK
    B->>A: 6P response, ASN 175, slot 75 and channel offset 3
    A-->>B: Enhanced ACK
    Note over A,B: Both schedules now contain the negotiated cell
    A->>B: UDP over 6LoWPAN
    B-->>A: Enhanced ACK with time correction
```

The example sends one packet every 500 ms between 3 and 10 s. A short
four-cell observation window makes both allocation and removal visible
within 24 s. The default window is 100 cells. Transmissions count even
when their ACK is lost. Receive utilization counts valid frames from the
parent. Empty opportunities count toward elapsed capacity. Compare the
two `6P committed` log entries for each cell with the `6P frames sent`,
`6P frame bytes` and `TSCH ACK timeouts` scalars. Each neighbor changes
only its own schedule.

`RetryAdd` attenuates the path from 0.9 to 17 s, after initial clock
acquisition. The sender exhausts the MAC retry budget twice in run 0.
Search the event trace for `6P end command=1 seq=0 initiator=1 apply=0
advance=0`. The unacknowledged request leaves the sequence at zero. After
the path recovers, both nodes install the same cell and advance to one.
The four later UDP packets reach the receiver.

`Transactions` selects a separate experimental scheduling function with
local identifier 128. It runs a three-step ADD followed by COUNT, LIST,
RELOCATE, DELETE, ADD, SIGNAL and CLEAR. The application starts beyond
the simulation horizon. Each message travels as subtype 1 in an IETF
payload IE carried by a MAC DATA frame. The two query responses report
one cell before relocation. CLEAR removes negotiated links while leaving
the autonomous receive cell in place.

## Routing comparisons

The configurations in `routed.ini` reuse the [RPL network](../rpl/)
with modeled key indices. Clocks start prealigned except in
`TimedMesh`, where each receiver scans for its upstream neighbor.
A 17-slot schedule shortens convergence. Permitting simultaneous starts
in INET's radio medium allows colliding scheduled transmissions to be
evaluated by the interference model.

| Configuration | Observation |
| --- | --- |
| Routed | Three-hop UDP collection using only the shared cell. |
| Negotiated | Same workload, with 6P exchanges following each preferred-parent selection. |
| TimedMesh | Each relay acquires time from its upstream neighbor, selects a parent and obtains a TX cell before sending its own beacons. |
| CompressedPaths | Non-storing RPL carries CoAP requests from the root and replies from the leaf with 6LoRH enabled. Inspect `requestCompleted:count` at the root. |
| Migration | A path outage starts at 12 s. Trace the parent change, replacement ADD and CLEAR directed to the former parent. Unreachable peers cannot confirm removal of their own stale cells. |

In run 0, the leaf offered 17 UDP readings from 8 to 24 s. At 25 s the
root had received 9 in `Routed`, 17 in `Negotiated` and 15 in `TimedMesh`.
Across all four radios, `Routed` recorded 57 ACK timeouts. Both negotiated
runs recorded zero ACK timeouts and six transmitted 6P frames. In
`TimedMesh` the leaf first synchronized after traffic had started. An ACK
timeout count alone misses delays from initial formation. Compare the
leaf's `packetSent:count`, the root's `packetReceived:count` and the times
of the `TSCH synchronized` events. These counts describe one seed and a
fixed deadline for observing arrivals.

These are bounded profiles. The examples preconfigure the PAN, neighbor
mapping and channel sequence. A station scans for one named source.
Dynamic RPL forwarding and the configured time source are separate
choices. [SixTop](../../src/miot/linklayer/sixtisch/SixTop.cc) implements
one scheduling function per interface, one active exchange per peer and
one cell per change request. It selects candidate offsets deterministically
for reproducibility and keeps at least one upstream transmit cell.
Control frames travel separately from prepared datagrams. The examples
exercise a subset of [RFC 8480](https://www.rfc-editor.org/rfc/rfc8480.html#section-3)
and [RFC 9033](https://www.rfc-editor.org/rfc/rfc9033.html#section-5).
They do not establish conformance across arbitrary schedules, clock
models, link failures or security implementations.
