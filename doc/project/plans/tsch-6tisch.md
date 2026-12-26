# Implement IEEE 802.15.4 TSCH and 6TiSCH in MIoT

**Proposed scope.** Demonstrate two radios exchanging acknowledged frames
on a fixed time-slotted channel hopping (TSCH) schedule. Add synchronization,
IPv6 and distributed scheduling in that order. Keep the existing unslotted,
beacon and guaranteed time slot (GTS) configurations operational.

TSCH determines **when and where a radio can exchange a frame**. 6TiSCH
specifies how IPv6 networks use those opportunities. A static TSCH link
can run independently of routing. The adaptive 6TiSCH scenario needs the
preferred parent and path changes from the [RPL plan](rpl.md).

## Follow one frame through the schedule

A slotframe repeats every *L* slots. A cell specifies a slot offset and a
channel offset. A scheduled link associates a cell with a neighbor and
transmit, receive or shared access options. The absolute slot number (ASN)
advances across slotframe boundaries.

Use this illustrative local configuration for the first radio experiment.
Set *L* to 5, use 10 ms slots, a hopping list of channels [11, 15, 20, 25]
and one A-to-B link at slot offset 1 and channel offset 2. Start ASN 0 at
simulation time zero with ideal clocks.

| ASN | Slot starts at | Index in hopping list | Physical channel | Activity |
| --- | --- | --- | --- | --- |
| 1 | 10 ms | (1 + 2) mod 4 = 3 | 25 | A transmits, B replies in the same slot |
| 6 | 60 ms | (6 + 2) mod 4 = 0 | 11 | Next opportunity for a retry or new frame |
| 11 | 110 ms | (11 + 2) mod 4 = 1 | 15 | Next opportunity |

The table shows slot starts. The transmit offset determines when DATA
actually starts. Drop the first acknowledgement (ACK) and trace both the
retry and B's upper-layer deliveries. Then run two consecutive successful
frames. The 50 ms interval between opportunities is a consequence of this
schedule. Interframe spacing, turnaround time and queueing delay are separate
quantities. These values do not prescribe a 6TiSCH network configuration.

## Where the implementation belongs

Extend [Ieee802154StandardInterface](../../../src/miot/linklayer/ieee802154/Ieee802154StandardInterface.ned)
with an opt-in TSCH controller and schedule. Reject incompatible settings
such as concurrent legacy superframe operation on the same radio. Require
radio service and enhanced frames. Keep one owner for each decision.

| Owner | Responsibility |
| --- | --- |
| TSCH controller | Map the local clock to ASN, select one eligible link per radio, apply synchronization corrections and schedule within-slot events. Use the existing `clockModule` convention. |
| Schedule | Keep slotframes, links, hopping sequence and neighbor bindings. Expose read-only snapshots and validated management operations. Separate configured and negotiated cells. |
| [Standard MAC](../../../src/miot/linklayer/ieee802154/Ieee802154StandardMac.cc) | Own the DATA request, sequence number, admission, frame construction, duplicate handling, retry budget and single terminal confirmation. Route TSCH transactions through the controller instead of legacy contention or GTS timers. |
| [PHY service](../../../src/miot/physicallayer/wireless/ieee802154/Ieee802154PhyService.cc) | Apply channel and radio-state changes through the physical layer (PHY). Report completion, reception start and actual transmission timing. Verify receiver tuning as well as transmitted frequency. |
| 6top Protocol (6P) | Negotiate schedule changes with a peer. Own transaction state, sequence numbers and timeouts. Neither endpoint may edit its peer's schedule directly. |
| Minimal Scheduling Function (MSF) | Select cells and initiate 6P transactions based on traffic, parent changes and collisions. Keep policy outside the slot execution code. |

Use MIoT modules with stock INET 4.8.0 and OMNeT++ 6.5.0. Keep the TSCH
mechanisms under `src/miot/linklayer/ieee802154/` and the 6TiSCH policies
under `src/miot/linklayer/sixtisch/`. These names are proposals.

## Implementation sequence

### T1–T4. Deliver a synchronized TSCH link

1. **T1 — Schedule and clock.** Implement slotframe and link management,
   ASN arithmetic, hopping, link precedence and the management operations
   in IEEE 802.15.4-2024 §10.3.10. Use integer slots and clock ticks. Derive
   the next boundary from a reference instant. Check the worked example,
   multiple slotframes, conflicting links, empty transmit queues and invalid
   lists. Test transmit precedence over receive and the lower slotframe
   handle for competing links of the same kind (§10.3.2.3.4). Verify that
   a single radio never executes two simultaneous links.
2. **T2 — Time the radio exchange.** Implement the selected 2.4 GHz O-QPSK
   timeslot template, dedicated transmit and receive cells, optional clear
   channel assessment, receive windows and enhanced ACKs. Validate timing
   against PHY turnaround, retuning, frame duration and ACK limits. Reject
   templates that cannot carry the selected frame sizes. Check first and
   last admissible frame starts and one tick outside each. A peer tuned
   to a non-overlapping channel must miss DATA.

   For this profile, idle the receiver at the end of the receive window
   if no frame has started (§10.3.5.2). Finish receiving a frame that
   started inside the window. A late start on the correct channel should
   produce neither an indication nor an ACK. Repeat at T5 because enabling
   6LoWPAN defaults `rxOnWhenIdle` to true. Ensure `restoreIdle()` respects
   the TSCH controller's receive schedule.

   Include the Time Correction information element (IE) in every TSCH
   enhanced ACK from this step (§§10.3.7.1 and 10.3.8.1). Compute it from
   the receive window midpoint minus the observed start timestamp
   (§10.3.5.3). Decode the signed 12-bit correction
   in microseconds separately from the negative acknowledgement flag.
   Exercise both signs with each ACK status. A negative correction alone
   still permits success. Update the MAC's operational IE checks and ACK
   matching as well as the [codec](../../../src/miot/linklayer/ieee802154/Ieee802154InformationElements.cc).
3. **T3 — Contend and retry.** Implement shared-link backoff and retry rules,
   dedicated link behavior and queue admission. Separate a busy assessment,
   a skipped opportunity and a sent frame with a missing ACK. Force each
   outcome, retry exhaustion and a late ACK from a previous slot. Verify the
   physical transmissions, indications and exactly one terminal confirmation
   per admitted request, including stop or crash cleanup at the service boundary.
   A busy channel assessment does not start retransmission backoff.
   After a missing ACK on a shared link, count backoff in shared
   opportunities across slotframes. Insert a dedicated opportunity
   to the same neighbor during backoff and verify that it remains usable
   (§10.3.2.2).
4. **T4 — Acquire and maintain time.** Add TSCH synchronization, slotframe
   and link descriptors, timeslot and hopping information to enhanced beacons.
   Apply corrections only from eligible time sources. Add scanning, selection,
   drift, loss of synchronization and reacquisition. Test signed corrections,
   missed beacons, a stopped time source and a stale scheduled event after
   rejoining. An unsynchronized node must not use its former data schedule.

Deliver a standalone pair and a shared-cell contention example at T4.
Record slot decisions and actual radio events separately so a correct
schedule calculation cannot conceal a mistimed transmission.

### T5–T6. Carry IPv6 and establish a minimal network

**T5 — Adapt the 6LoWPAN bridge.** The current [managed bridge](../../../src/miot/linklayer/lowpan/LowpanManagedMac.cc)
submits legacy DATA, rejects received frame versions above 1 and requires
security level zero. Its [base class](../../../src/miot/linklayer/lowpan/LowpanNativeMacBase.cc)
prepares a fixed payload limit for each address class. Add an explicitly
configured interface profile for TSCH. Select version 2 explicitly and
validate the actual PAN and peer identities. Preserve the legacy checks
on existing configurations.

[LowpanLayer](../../../src/miot/linklayer/lowpan/LowpanLayer.cc) chooses
fragment boundaries before queue admission, when a cell may not yet exist.
Derive a stable payload limit per address class from the configured
timeslot template, PHY frame limit, encoded headers, information elements,
modeled security fields and frame check sequence. Use it in both
`prepareTransmission()` and `isPreparedValid()`. At T7, send 6P separately
if adding its information element would overflow a prepared frame. Test
this at the exact limit without changing any queued fragment offsets.

The [boundary](../../../src/miot/linklayer/lowpan/LowpanBoundaryBase.cc)
requires a bounded `PacketQueue`. The bridge pulls its head and holds
one submitted frame at a time. For TSCH, expose pending destinations
to the scheduler before pulling. Use INET 4.8.0's filtered
`canPullPacket()` and `pullPacket()` with the same filter in one event
to take the first eligible frame in time for radio preparation.
Recheck eligibility on a schedule change.
Queue a frame for A before one for B, give only B a cell and verify that
B transmits while A remains queued. Expire A at its deadline even if
the schedule becomes empty or another request is in service.

Keep the original packet for each completion, correlate handles across
reuse and preserve fragment pacing and deadlines. A busy service retry
must not become a second queued copy. Check schedule removal during a
retry. Send datagrams one byte below, at and above the fragmentation
boundary. Follow reassembled UDP payloads to the sink on a fixed route.

Check the timer budget before attributing losses to interference. The
[bridge default](../../../src/miot/linklayer/lowpan/LowpanManagedMac.ned)
is 1 s from frame preparation. With one usable cell every 101 slots
(the MSF default length) and 10 ms slots, opportunities are 1.01 s apart.
A frame queued just after its cell can expire before its first attempt.
Reproduce that case, then give the example an explicit lifetime covering
its intended wait and retry opportunities. Keep the existing default for
other configurations. At each grant, check that DATA airtime plus the
propagation bound fits by the delivery deadline. Check the ACK against
the slot template separately.

**T6 — Minimal 6TiSCH profile.** Configure the shared minimal cell, enhanced
beacon contents, ACK corrections and joining behavior from RFC 8180.
Model the two preconfigured key roles, frame overhead, acceptance state and
restart constraints separately from the unsecured T4 experiment. Extend
the current MAC admission, serializer and receive checks together. Use
one modeled key for authenticated-only beacons and the other for protected
DATA and matching ACKs. Verify that a retry uses the new ASN and that a
restart cannot reuse an old ASN with the same keys (§4.6). MIoT
simulation markers cannot demonstrate real authentication or encryption.
Document the gap and exclude wire-security interoperability claims.

Run two distinct configurations.

- **Early collection.** With [RPL R1–R4](rpl.md), trace synchronization,
  permission to participate, parent selection and first UDP delivery. This
  upward-only run leaves the routing requirements of RFC 8180 incomplete.
- **Routed baseline.** Use non-storing support from R6 and compressed
  routing headers from R7. RFC 8180 §§5.2–5.4 require non-storing support
  when using RPL, default RPL Trickle parameters and compression of the
  applicable RPL and outer headers. Enable compression at the root and
  verify the transmitted form in both directions. R5 storing support
  provides a separate comparison. Use Objective Function Zero (OF0) with
  the expected transmission count parameters in §5.1, Figure 3.

For both runs, check that a joining router waits for rank before sending
enhanced beacons, advertises `DAGRank(rank) - 1` as its Join Metric and
maintains a time source in its routing parent set (§§6.1–6.3). The time
source and preferred forwarding parent can differ. Test loss of the last
time source and rejoining.

For OF0 use the recommended switch threshold of 640 rank units (§6.4).
Document how `3 × ETX − 2` becomes an integer step of rank
([RFC 6552 §6.1](https://www.rfc-editor.org/rfc/rfc6552.html#section-6.1)).
With equally ranked parents and a minimum hop rank increase of 256,
test improvements of two steps (512, retain) and three steps (768,
switch). Both parents must remain eligible. The threshold itself is
unreachable with these inputs.

### T7–T9. Negotiate and adapt the schedule

| Step | Change | Evidence required before proceeding |
| --- | --- | --- |
| T7 | Carry 6P messages in real MAC frames. Implement two- and three-step exchanges, ADD, DELETE, RELOCATE, COUNT, LIST, CLEAR and SIGNAL. Track peer, scheduling function, sequence and locked cells. | Compare independent captures and both schedules. Lose each exchange leg and final ACK in turn. Exercise simultaneous requests, duplicate replies, timeout, sequence wrap, reset and recovery from inconsistent schedules. |
| T8 | Implement MSF autonomous and negotiated cells, join order, utilization thresholds, parent migration and collision relocation. Use preconfigured security context for this milestone. | Raise and lower offered load, change the RPL parent mid-transaction and impair one cell. Observe cell additions, relocation, release and delivery through the new parent. Confirm old callbacks cannot alter the new schedule. |
| T9 | Add join advertisements, join proxy and registrar roles and the Constrained Join Protocol (CoJP). Carry the join exchange over CoAP with a modeled OSCORE context. | Trace a new node through enrollment to its first negotiated transmission. Withhold the join response, reject a stale context and restart the registrar. Confirm failed enrollment cannot enable normal service. |

For T7, carry the single-hop 6top subtype 1 in IETF Payload IE group 5
([RFC 8137 §5](https://www.rfc-editor.org/rfc/rfc8137.html#section-5)
and RFC 8480 §§3.2, 6.1). The MAC currently rejects DATA payload groups
above 2. Add explicit dispatch for the new group on transmit and receive.
Verify little-endian fields against independent bytes. Send 6P alone
with no application traffic, then alongside a 6LoWPAN payload that
leaves enough room for the IE. Verify one delivery
to each intended handler and no empty datagram at the adaptation layer.

Track sequence numbers per neighbor and scheduling function (RFC 8480
§3.4.6). For ADD, the initiator advances at transaction end if it received
the request's link-layer ACK. The responder advances on receiving the
ACK for its response in a two-step exchange, or on sending the ACK for
the confirmation in a three-step exchange. In each case drop every copy
of the final ACK. Check counters and installed cells at both peers,
then verify detection and recovery from any disagreement. Normal wrap
goes from 255 to 1. Reset and completed CLEAR return the counter to zero.

For T8, use slotframe 0 for bootstrap broadcasts, 1 for autonomous cells
and 2 for negotiated cells (RFC 9033 §§2–5). Give all three the same
length of 101 slots in this example. Apply the specified SAX hash
to the receiver's own EUI-64 for its autonomous receive cell. Have the
sender independently compute the same coordinates from the destination
EUI-64 for its shared autonomous transmit cell. Report pending unicast
destinations from both the T5 bridge and the T7 control queue. Create
the cell on demand when no negotiated transmit cell serves the frame.
Remove it when demand ends or negotiated capacity becomes available.
CLEAR must leave autonomous cells intact. When autonomous links coincide,
verify transmit precedence with a ready frame and reception during backoff.

MSF uses two-step transactions initiated toward the parent (SFID 0).
Exercise three-step transactions and SIGNAL with a scripted peer in T7.
For ADD and RELOCATE, propose distinct, locally unused slot offsets
excluding offset 0 (§§6–8). Send the first ADD request and response over
autonomous cells. Request one transmit cell with at least five candidates.
Force the first ADD to fail and verify that the joining router retries.
Start its enhanced beacons and broadcast DIOs on the minimal cell only
after installing the first negotiated transmit cell to the parent
(RFC 9033 §§4.6–4.7).

Check utilization separately in each direction (§5.1). Count a sent
frame even if its ACK is lost. Count valid receptions from the parent,
using the autonomous receive cell until a negotiated receive cell exists.
Exercise both thresholds at equality and one count on either side.
On parent change, exercise the recommended sequence of adding replacement
capacity before clearing the old schedule. Restrict collision relocation
to negotiated transmit cells.

T9 replaces the preconfigured admission shortcut with the join exchange
between a new node and the Join Registrar/Coordinator through a non-caching
CoAP forward proxy. Test both directions over autonomous cells on the
first hop. Carry the [RFC 9032](https://www.rfc-editor.org/rfc/rfc9032.html)
join IE in enhanced beacons. Implement Proxy-Scheme and Uri-Host handling
and the extended token support required by RFC 9031 §7.1 at the registrar and upstream
proxies. The [current CoAP codec](../../../src/miot/applications/coap/CoapHeaderSerializer.cc)
limits tokens to eight bytes. Scope [RFC 8974](https://www.rfc-editor.org/rfc/rfc8974.html)
support across framing, token matching and proxy state.

Model the join exception to T6's link security rules (RFC 9031 §§4–5).
The new node sends its request without link protection. The proxy uses
network authentication on frames it sends back and accepts an unsecured
ACK during enrollment. Retain the response frame for validation once the
new node has the modeled keys. Only successful validation establishes the
ASN as trusted. Verify that failure leaves ordinary traffic disabled and
that the join exception ends. Already joined hops keep normal protection.

T9 depends on a separate model of [Object Security for Constrained RESTful
Environments (OSCORE)](https://www.rfc-editor.org/rfc/rfc8613.html).
Until available, report only the preconfigured T6–T8 results and identify
the omitted enrollment exchange.

## Standards and release checks

- Use [IEEE 802.15.4-2024](https://standards.ieee.org/ieee/802.15.4/11041/)
  §10.3.2 for access, hopping and precedence, §§10.3.3–10.3.7 for formation,
  synchronization and exchange behavior, and §§10.3.8–10.3.11 for information
  elements, primitives and parameters. Cross-check older IEEE references
  in [RFC 8180 §§4–6](https://www.rfc-editor.org/rfc/rfc8180.html#section-4)
  against the 2024 edition. Record edition differences and local timing choices.
- Follow [RFC 9030](https://www.rfc-editor.org/rfc/rfc9030.html) for the architecture,
  [RFC 8480 §3](https://www.rfc-editor.org/rfc/rfc8480.html#section-3) for transactions,
  [RFC 9033 §§2–15](https://www.rfc-editor.org/rfc/rfc9033.html#section-2) for MSF,
  [RFC 9032](https://www.rfc-editor.org/rfc/rfc9032.html) for join information and
  [RFC 9031](https://www.rfc-editor.org/rfc/rfc9031.html) for CoJP.
- Ship examples under `examples/wireless/tsch/` and `examples/sixtisch/`.
  Compare fixed-channel, hopping and adaptive schedules under the same traffic
  and interferer. The [native link domain](../../../src/miot/linklayer/lowpan/LowpanNativeLinkDomain.cc)
  rejects unlisted radios on its medium. Use a declared peer with controlled
  traffic for the IPv6 comparison. Verify its transmission times and channel
  overlap at the receiver. Use multiple seeds. Log ASN, slotframe, peer, channel, queue
  delay, frame attempts, synchronization error, radio state durations, control
  bytes and receiver deadlines. Report energy only with a documented power model.
- Follow the [independent review procedure](../../../tests/quality/README.md#review-a-change)
  for each affected fixture and claim. Run timing, PHY, enhanced ACK, GTS,
  6LoWPAN and routing fixtures in debug. Compare radio timing and receiver
  outcomes in both debug and release examples. Keep raw traces under
  `out/` and publish the supported profile and limitations with each milestone.
