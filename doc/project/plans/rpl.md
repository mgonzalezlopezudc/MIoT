# Implement RPL routing in MIoT

**Proposed scope.** Let a sensor discover a route to an IPv6 gateway, replace
a failed next hop and receive traffic over a learned return path. Start with
one RPL instance, one root and unicast application traffic on stationary IEEE 802.15.4
radios. Deliver upward collection first, then both downward routing modes.
The first release can use the existing contention-based MAC. It does not
depend on [TSCH](tsch-6tisch.md).

RPL is the IPv6 Routing Protocol for Low-Power and Lossy Networks. Its root
advertises a destination-oriented directed acyclic graph (DODAG). A router
selects a preferred parent toward the root. Its rank describes its relative
position in the graph. The objective function decides how to compare paths.

## The first experiment

Build a diamond in one radio network. Only adjacent tiers have usable links.
The sensor sends numbered UDP readings to the root. Both relays stay powered.

```mermaid
flowchart TD
    G["Gateway G"] --- A["Relay A"]
    G --- B["Relay B"]
    A ---|Initial path| S["Sensor S"]
    B ---|Alternate path| S
```

Give A the better initial path through a reproducible link-quality
difference. Verify the initial path through A and the availability of B.
At a fixed time, break S–A and leave S–B usable. Keep the application
running. Record the fault, first failure observed by S, preferred-parent
change and route replacement. Count lost, duplicate and late readings by
source and sequence against a declared delivery deadline.

Measure recovery from the break to reception of the first reading generated
after the break and forwarded through B. If no such reading arrives by the
run limit, report the outage as open. Report a switch without a delivery
gap separately. Record a failed initial route check separately from repair
failures.

Repeat with mild fluctuations, a complete partition and restoration. Include a
fixed-route control and a no-fault run. Use the same offered traffic and fault
schedule for each objective function. In these controls measure delivery
via either relay and report the chosen path. Keeping A can be correct
when the link is still usable. Keep radio and routing random streams
separate. Record the seeds and report the spread over runs. The diamond
isolates parent choice. It cannot establish scalability or mobile performance.

## Integration and ownership

The [two-PAN example](../../../examples/lowpan/route.ini) obtains its routes
from [XML](../../../examples/lowpan/route.xml). The [mesh-under path](../../src/developers-guide/ch-6lowpan.rst)
uses configured link-layer next hops. Keep both intact. In the diamond,
configure only addresses, radio reachability and initial neighbor mappings.
Exclude static, on-link or automatically supplied routes that bypass the
relays. Check the forwarding table and captured next hops before applying
the fault.

| Proposed component | Responsibility and existing boundary |
| --- | --- |
| `src/miot/routing/rpl/Rpl` | Optional module in [LowpanIpv6NetworkLayer](../../../src/miot/linklayer/lowpan/LowpanIpv6NetworkLayer.ned), disabled by default. Own instance, graph version, parent set, timers and routes installed in INET's IPv6 routing table. |
| RPL message codec | Extend the existing [ICMPv6 serializer adapter](../../../src/miot/linklayer/lowpan/wire/LowpanNdSerializer.cc) to delegate type 155. Preserve Neighbor Discovery (ND) and the original serializer for unrelated messages. Avoid competing registry replacements. |
| Control path | Dispatch validated RPL traffic through [LowpanIcmpv6](../../../src/miot/linklayer/lowpan/LowpanIcmpv6.cc). Preserve ingress interface, endpoint addresses and checksum handling. Join the link-local all-RPL-nodes group on participating interfaces and verify actual multicast reception. |
| Forwarding path | Use [LowpanIpv6](../../../src/miot/linklayer/lowpan/LowpanIpv6.cc) for RPL option processing, forwarding errors and source routes. Retain INET's normal lookup for other traffic. |
| Metrics and policy | Keep Trickle, objective functions and neighbor estimates independently testable. Expose rank, minimum hop rank increase and eligible parent set to TSCH. Publish preferred-parent changes with interface, instance, old and new parent and cause for 6TiSCH scheduling. |

Use OMNeT++ 6.5.0 and stock INET 4.8.0. Keep all adaptations in MIoT.
Key neighbors by interface and link-local address. Key graph state by instance,
DODAG ID and version. Retain handles to owned routes so a repair, interface
stop or crash cannot erase an unrelated route. Cancel timers and invalidate
stale callbacks before a restart. Bound parent and destination tables and
report each admission failure.

INET 4.8.0's `Ipv6RoutingTable::addRoute()` clears its destination cache,
but `removeRoute()` leaves cached next hops behind. Invalidate affected
cache entries on withdrawal, expiry and next-hop changes. Warm the cache
with a successful delivery, withdraw the route without installing a
replacement and verify the next packet cannot follow the old path.

### Handle IPv6 extension headers on the packet path

Stock INET 4.8.0 has three constraints that affect the first UDP reading
and the later CoAP reply. Keep the following changes in MIoT.

- **At the sender (R3)**, compute the UDP checksum with the selected
  source and final destination before inserting RPL headers. INET's
  `UdpChecksumInsertionHook` checks the IPv6 base header's Next Header
  field and skips UDP behind an extension header. Verify the checksum
  independently on the wire. In R6 repeat with a source route whose
  first hop differs from the final destination ([RFC 8200 §8.1](https://www.rfc-editor.org/rfc/rfc8200.html#section-8.1)).
- **At each relay (R3)**, process the RPL hop-by-hop option in the
  unicast forwarding path. INET calls `processExtensionHeaders()` from
  `localDeliverFinish()`. Registering a local option handler alone misses
  ordinary transit packets. Capture the sender rank before and after each
  relay. In R6 ensure that a router with remaining segments advances
  the route exactly once and never delivers the UDP payload locally.
- **At the wire boundary (R6)**, add a Type 3 codec. INET's
  `Ipv6RoutingHeaderSerializer` assumes 16 bytes per address. Test full
  addresses and unequal prefix omission counts (`CmprI` and `CmprE`),
  padding and invalid vector lengths against RFC 6554 §§3–4. This encoding
  must work before enabling 6LoRH in R7.

## Implementation sequence

Each row is a separately reviewable change. The last column describes
evidence to collect during implementation.

| Step | Deliverable | Acceptance evidence |
| --- | --- | --- |
| R1 | Add optional wiring, typed messages, byte codecs, printer and dissector. Cover solicitation (DIS), graph advertisement (DIO), destination advertisement (DAO), DAO acknowledgement and the options used below. | Independently constructed packets survive a raw 6LoWPAN link. Exercise invalid checksums, truncation, option lengths and unknown options. With RPL disabled, echo and ND still work. |
| R2 | Implement root startup, DIS, DIO processing, version comparison and Trickle. Schedule a randomized transmission in the second half of an interval, apply redundancy suppression and reset on specified inconsistencies. | Check interval growth, cap and behavior at the minimum interval. A redundancy constant of zero disables suppression. With no restrictive flags, contrast a matching unicast DIS, which requires a unicast DIO with configuration, with a matching multicast DIS that triggers the Trickle reset rule. Record timer expiry separately from radio delivery. |
| R3 | Add Objective Function Zero (OF0), parent eligibility, rank, route ownership and upward-only Mode of Operation 0. Implement uncompressed RPL Packet Information (RPI) for the selected paths, including direction and rank error processing. | Use a separate three-hop chain. Check decreasing rank toward the root, UDP delivery and absence of DAOs in mode 0. Exercise the per-packet Rank-Error rule below. |
| R4 | Add the Minimum Rank with Hysteresis Objective Function (MRHOF), expected transmission count (ETX), link loss detection, local repair and root-initiated version repair. | Run the diamond. Vary path cost on both sides of the switching threshold, poison a parent, exhaust the parent set and cross version counter wrap. Verify stale advertisements cannot restore an invalid route. |
| R5 | Implement storing mode without multicast (mode 2). Process DAO targets, transit information, sequence numbers, requested acknowledgements, lifetimes and No-Path withdrawals. | Initiate a CoAP read at the root through intermediate downward routes. Change the child's parent, lose an acknowledgement and replay an older path sequence for the same target. Check expiry, withdrawal and absence of forwarding via the former parent after withdrawal takes effect. |
| R6 | Add non-storing mode (mode 1). Let the root reconstruct parent chains and generate Routing Header Type 3. Implement header processing and IPv6 encapsulation for each admitted traffic direction. | Repeat the read with no descendant routes at relays. Inspect segments left, addresses, hop limits and actual bytes. Reject loops, invalid address vectors and exhausted forwarding budgets. |
| R7 | Add 6LoWPAN routing header compression (6LoRH), the DODAG configuration switch and decompression at the correct hop. | Compare the same datagrams with compression off and on. Check reconstructed addresses and options, the first extra fragment boundary, malformed chains and a path change during reassembly. |
| R8 | Connect RPL-unaware hosts to the [existing ND registrar](../../../src/miot/linklayer/lowpan/LowpanIpv6NeighbourDiscovery.cc) using the non-storing signaling and cleanup described below. | A host with no RPL module receives traffic through its registrar. Test a registrar change, duplicate registration, lifetime expiry and a late reply from the former registrar. |

**R1–R4 deliver collection and repair.** R5 and R6
add bidirectional experiments. R7 and R8 extend the supported packet and
host profiles. Before R5, use one-way telemetry to evaluate learned routes.
A bidirectional CoAP transaction would otherwise require a separate return
path that could mask missing routing behavior.

### Verify how the return path is learned

Use the three-hop chain from R3 with the same host target in R5 and R6.
Capture the IPv6 endpoints as well as the link-layer next hop (RFC 6550
§§6 and 9.7–9.8).

- In R5, send a unicast DAO to a DAO parent using link-local addresses.
  Leave the parent address out of the Transit Information option. Check
  that a relay installs the child route and originates its own DAO when
  its advertised reachability changes.
- In R6, address the DAO to the root using global or unique-local source
  and destination addresses. Include the DAO parent address in Transit
  Information. Map each parent's link-local identity to its routable
  address. Start with an empty root topology table and withhold the
  distant relay's DAO. Verify that the root cannot infer the missing
  segment from the radio topology. Release the DAO and repeat the read.

Track `DAOSequence` per sender for message freshness and acknowledgement
matching. Track Path Sequence per target for route freshness. Replay a
duplicate DAO, then send a **new** DAO carrying an older Path Sequence.
The second case must reach the route comparison. Exercise each counter's
wrap independently using the RPL comparison rules (§§7, 9.2–9.3).

### Distinguish packet errors from routing changes

For R3, introduce two rank inconsistencies along **one packet's path**
within a single graph version (RFC 6550 §§8.3 and 11.2.2.2). On the first,
set the Rank-Error bit and observe it on the forwarded packet. On the
second, discard the already marked packet. Check Trickle's inconsistency
rule at both routers. An interval already at its minimum does not restart.
Two fresh unmarked packets do not exercise the second-error branch.
For a stale downward route, exercise the optional storing-mode recovery
in R5. Verify the returned forwarding error, removal of the offending
route and retry. With recovery disabled check silent discard. In R6 check
the source-routing error back to the root (§11.2.2.3).

Check RPI on upward data from R3, downward data from R5 and source-routed
data in R6. Check the option type on the wire and preserve it in transit.
If an intermediate router needs to add a routing header, encapsulate the
packet in an outer IPv6 header (RFC 9008). Exercise the hop limit and
MTU after encapsulation.

### Integrate compression and host registration

Use hop-by-hop reassembly for the initial RPL runs. Keep native fragment
forwarding and selective recovery disabled. Their current eligibility
checks exclude active source routes and non-padding hop-by-hop options.

For R7, extend [LowpanDispatchPrefix](../../../src/miot/linklayer/lowpan/LowpanDispatchPrefix.cc).
It recognizes IPHC on dispatch page 1 but currently treats 6LoRH as
unknown. For a fragmented datagram put the RFC 4944 fragment header on
page 0 before switching to page 1 for the routing headers in the first
fragment. Test the reverse order as malformed (RFC 8138 §3).

Distinguish the RFC 9008 option-type flag from the RFC 9035
compression flag. Carry the incoming encoding choice through reassembly
and forwarding. A transit router preserves the originating form. A tunnel
ingress chooses the outer encoding without compressing the inner packet.
Remove routing compression before delivery to an external leaf. Exercise
both settings on the same path and inspect the bytes on every hop.

For R8, extend both the host and registrar. Advertise the required 6LoWPAN
capabilities and handle the routing request bit in the Extended Address
Registration Option. After address validation, use a non-storing DAO with
the updated target and request a DAO acknowledgement. Map the outcome back
to the host. A binding can succeed with the routing bit clear when route
installation fails. Check this case independently of address rejection.
Implement the root-to-registrar Destination Cleanup Object (DCO), including
cleanup while an acknowledgement is pending, and test who refreshes the
registration under each setting of the root's proxy flag.

### Make the path cost reproducible

Use a controlled rank step in R3 to isolate OF0. Before the R4 radio
experiment, add link estimates for both objective functions. Count actual
unicast transmission attempts and their acknowledgement
outcomes per neighbor. Instrument the [native MAC](../../../src/miot/linklayer/lowpan/LowpanNativeMac.cc)
and the managed MAC separately. A channel assessment that prevented a
transmission and a queue expiry need distinct counters. Avoid inferring ETX
from a final success flag or the number of backoffs. Supply a deterministic
metric input for isolated policy checks. For radio runs document estimator
window, initial estimate, aging, probing and unreachable-link policy as
model choices. Compare against hand-calculated path costs before interpreting
parent changes. Test equal costs and an unmeasured alternative. MRHOF
cannot choose a preferred parent whose path cost it cannot compute.
Provide probing before relying on data traffic for estimates.

For MRHOF with ETX, use units of 1/128 transmission, add the link cost
to the neighbor's advertised rank and apply the rank constraints in RFC
6719 §3.3. Keep ETX out of the DIO Metric Container. Check the configured
hysteresis policy below, exactly at and above the threshold. Retaining
the current parent for a smaller improvement is permitted (§3.2.2).
The [6TiSCH baseline](tsch-6tisch.md) uses OF0's separate rank calculation.

## Standards and release boundary

Use these editions to build the requirement-to-observation table before each
step. Check updates and verified errata for the selected paths. Record every
conditional rule with its enabled role and mode.

| Area | Primary references |
| --- | --- |
| Control, repair and forwarding | [RFC 6550 §§6–9, 11, 13, 16](https://www.rfc-editor.org/rfc/rfc6550.html) and [RFC 6206 §4](https://www.rfc-editor.org/rfc/rfc6206.html#section-4) |
| Route selection | [RFC 6552 §4](https://www.rfc-editor.org/rfc/rfc6552.html#section-4), [RFC 6551](https://www.rfc-editor.org/rfc/rfc6551.html) and [RFC 6719 §§3–5](https://www.rfc-editor.org/rfc/rfc6719.html#section-3) |
| Data packets | [RFC 6553](https://www.rfc-editor.org/rfc/rfc6553.html), [RFC 6554](https://www.rfc-editor.org/rfc/rfc6554.html) and [RFC 9008](https://www.rfc-editor.org/rfc/rfc9008.html). Select the RPI option type from the graph configuration. Choose encapsulation by endpoint capability and direction. |
| Compression and leaves | [RFC 8025](https://www.rfc-editor.org/rfc/rfc8025.html), [RFC 8138](https://www.rfc-editor.org/rfc/rfc8138.html), [RFC 9035](https://www.rfc-editor.org/rfc/rfc9035.html), [RFC 8505](https://www.rfc-editor.org/rfc/rfc8505.html), [RFC 9009 §4.3](https://www.rfc-editor.org/rfc/rfc9009.html#section-4.3) and [RFC 9010 §§6–9](https://www.rfc-editor.org/rfc/rfc9010.html#section-6) |

Defer secure RPL control, multicast routing, concurrent instances and
multiple roots. Reject unsupported configured combinations at startup.
Apply the specified receive behavior to unsupported peer messages. Document
any remaining gap against RFC 6550 §16 before describing interoperability.

Ship the diamond and downward examples under `examples/rpl/`, a guide to
the selected modes, per-node control bytes, rank, repair causes and delivery
traces. Keep raw runs under `out/`. Follow the [test review workflow](../../../tests/quality/README.md#review-a-change)
for new fixtures and claims. Run the affected routing, ND and 6LoWPAN
fixtures in debug. Run the new examples and original two-PAN example
in both builds. Compare receiver delivery and packet captures with the
pre-change baseline for the unchanged scenario.
