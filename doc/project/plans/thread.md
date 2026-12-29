# Implement Thread in MIoT

Start with a child attaching to a single router over IEEE 802.15.4.
Then let it move between parents while a CoAP client keeps using the
same IPv6 destination. This separates three possible causes of downtime
that a static mesh hides. The child needs a parent, the sender needs
the child's current location, and the routers need a path to that location.

This is a proposed simulation profile for stock INET 4.8.0. The first
release covers one preprovisioned partition, router-to-router links,
always-listening and sleepy children, and mesh-local unicast. The initial
Leader and the set of router IDs are configured. The Leader is a router
with additional network management duties. Traffic need not pass through it.

## Follow one attachment at TH2

Use a Minimal End Device (MED) with its receiver on and one Leader that
can accept a child. Give both the same Active Operational Dataset, the
configuration that identifies the network and supplies its channel,
prefix and modeled key context. Start on channel 15 with PAN ID
`0x1234` and mesh-local prefix `fd12:3456:789a:1::/64`. These are
experiment choices. Load a complete matching dataset for both devices.
Start with an empty child table and no host route to the child. Install
the link-local and mesh-local prefix routes on the Thread interface.
Use link-local addresses for MLE and bind the probe and echo applications
to their ML-EIDs. Confirm both IPv6 addresses on the received datagrams.

Mesh Link Establishment (MLE) runs over link-local IPv6 and UDP.
The child checks that the Parent Response echoes its challenge A.
The parent checks that the Child ID Request echoes its challenge B.
The final response has no third challenge. Match it to the selected
parent and the active attachment attempt.

```mermaid
sequenceDiagram
    participant C as Child
    participant P as Leader and parent
    C->>P: Multicast Parent Request, challenge A
    P-->>C: Parent Response, response A, challenge B
    Note over C: Select a parent
    C->>P: Child ID Request, response B, mode, timeout, addresses
    P-->>C: Child ID Response, assigned address and network data
    Note over C: Enter Child state
    C->>P: UDP probe with sequence 1
    P-->>C: Echo sequence 1
```

The diagram omits link acknowledgments and retransmissions. Let the
configured router ID be 1 and allocate child ID 1. Combining the router
ID in the upper six bits with the child ID gives the 16-bit routing
locator (RLOC16) `0x0401`. Its IPv6 routing locator is
`fd12:3456:789a:1:0:ff:fe00:401`. The child's mesh-local endpoint
identifier (ML-EID) is a separate IPv6 address. Assign its interface
identifier once and keep it through parent changes in this network.
See the OpenThread guides to [attachment](https://openthread.io/guides/thread-primer/network-discovery)
and [addressing](https://openthread.io/guides/thread-primer/ipv6-addressing).

Plan `examples/thread/omnetpp.ini` with these configurations. In
`Attach`, start the child at 1 s, require attachment by 15 s, send the
probe at 16 s to the parent's ML-EID and observe through 20 s. Configure
the parent application address at the child. After attachment the MED
sends through its learned parent and the parent uses the child's address
registration for the return path. The deadlines are local regression
bounds for a quiet channel.

| Configuration | Change from Attach | Evidence at the receiving nodes |
| --- | --- | --- |
| `Attach` | None | One live child entry at the parent, the assigned locator at the child, one delivered probe and one matching echo. |
| `StaleResponse` | A scripted parent returns an incorrect challenge response on every attempt with fresh counters and valid modeled integrity. | Require at least one Parent Response rejected by MLE for challenge mismatch. No Child ID Request, attachment or probe delivery through 20 s. |
| `LostChildId` | Drop the first complete Child ID Response before MLE processing, after its frames have been acknowledged. Replace the fixed probe with one sent 1 s after attachment. | Observe the drop and a subsequent valid response before attachment. Require one live child entry and one matching echo by 120 s. |

Apply the 15 s attachment deadline only to `Attach`. In `StaleResponse`,
verify that the application tries to send at 16 s and that the detached
stack blocks that probe. In `LostChildId`, exercise MLE recovery with
no outstanding MAC retransmission able to supply the missing response.

The intended command after TH2, from the repository root with a debug build, is

```sh
source setenv
cd examples/thread
miot --debug -u Cmdenv -f omnetpp.ini -c Attach -r 0 --result-dir=../../out/thread/Attach
```

## Where Thread fits in the stack

```mermaid
flowchart TD
    App[CoAP or UDP probe] --> IP[UDP and IPv6]
    MLE[MLE endpoint] <--> IP
    MLE --> State[Parent, child and router tables]
    State --> Resolve[Endpoint and next-hop resolution]
    IP --> Resolve
    Resolve --> Adapt[6LoWPAN compression, mesh header and fragments]
    Adapt --> Bridge[Thread DATA adapter]
    Bridge <-->|DATA and poll service| MAC[Unslotted MAC with indirect queue]
    MAC <--> Radio[IEEE 802.15.4 radio]
```

The [control plane](../../../src/miot/routing/thread/) uses the existing
[managed interface](../../../src/miot/linklayer/ieee802154/Ieee802154StandardInterface.ned),
including its unslotted access procedure, radio, DATA service and
acknowledgments. The examples leave TSCH, superframes, RPL and automatic
static route installation disabled. Both radios start on the configured
PAN and MLE establishes the parent relationship.

| Existing boundary | Change for Thread |
| --- | --- |
| [LowpanIpv6NetworkLayer](../../../src/miot/linklayer/lowpan/LowpanIpv6NetworkLayer.ned) | The optional ThreadAddressService registers an IPv6 local output hook for mesh-local unicast. Before attachment it drops child traffic in this scope while allowing link-local control messages to follow their existing path. |
| [LowpanNativeBoundary](../../../src/miot/linklayer/lowpan/LowpanNativeBoundary.cc) | Today the boundary obtains the local address and resolves neighbors from the [static domain](../../../src/miot/linklayer/lowpan/LowpanNativeLinkDomain.ned). Keep radio identity, PAN checks and propagation bounds there. In Thread mode select the local address and resolve peers from each node's own attachment state. |
| [LowpanManagedMac](../../../src/miot/linklayer/lowpan/LowpanManagedMac.cc) | The existing bridge sends extended unicast and checks static peers on reception. Provide a Thread adapter that accepts the appropriate extended or short address for each phase, validates the PAN and tracks the selected peer through DATA confirmation. |
| [LowpanNativeMacBase](../../../src/miot/linklayer/lowpan/LowpanNativeMacBase.cc) | Replace static request validation and the fixed payload limit in the Thread path. Calculate the frame budget from both address modes and actual security overhead. Recheck the binding and budget before transmitting a queued frame, especially after reattachment. |
| [LowpanLayer](../../../src/miot/linklayer/lowpan/LowpanLayer.ned) | Reuse header compression, fragmentation and reassembly. Add a dynamic mesh lookup and short-address handling instead of installing extended-address XML routes. Keep the existing static mode as the default. |

## Implementation sequence

### TH1. Establish the control path

Bind MLE to [UDP port 19788](https://github.com/openthread/openthread/blob/main/src/core/thread/mle_types.hpp).
For this attachment send the Parent Request to the link-local all-routers
group (`ff02::2`) and use unicast for the other three messages. Check
interface, link-local source and [Hop Limit 255](https://github.com/openthread/openthread/blob/main/src/core/thread/mle.hpp).
Build a codec for the command, security envelope and type-length-value
fields used by the four messages above. Keep candidate state separate
from established neighbors. Bound candidate
storage, outstanding challenges and retry timers. Cancel callbacks for a
previous attempt when detaching or restarting.

Represent the MLE and MAC security contexts separately. The current
[standard MAC](../../../src/miot/linklayer/ieee802154/Ieee802154StandardMac.cc)
rejects secured DATA outside TSCH and rejects secured polls. Add an
opt-in Thread path for frame construction, size checks and reception,
preserving those defaults for ordinary links. Account for each header
and integrity field where it occurs. Model acceptance, key sequence and
replay state, leaving contents readable. Do not reuse TSCH slot-number
markers. Check independently encoded messages and mutations of length,
required fields, challenge and context. Rejection must leave the active
parent and address tables intact.

### TH2. Attach and maintain a child

Implement response collection, candidate eligibility and ranking,
Child ID allocation, address registration and Child Update exchanges.
Record the reason for choosing or rejecting each candidate. Keep the
parent's entry lifetime independent of the child's local state. Exercise
the three runs above, a full child table, duplicate requests and expiry
followed by reuse of a child ID. A late timer for the former child must
leave the replacement intact.

### TH3. Learn router paths and locate endpoints

Establish bidirectional links between configured routers through MLE
Link Request and Link Accept exchanges. Process Advertisements and route
information, track asymmetric link quality, path cost, route age and
next hop. Propagate versioned Network Data and update compression
contexts consistently. Distinguish the version of stable data sent to
eligible children from the full data version.

Implement [Thread address resolution](https://github.com/openthread/openthread/blob/main/src/core/thread/address_resolver.cpp)
as a Thread Management Framework (TMF) service on
[UDP port 61631](https://github.com/openthread/openthread/blob/main/src/core/thread/tmf.hpp).
Use a separate [CoAP endpoint](../../../src/miot/applications/coap/CoapEndpointBase.h)
and join realm-local all-routers (`ff03::2`) on each router.

1. Send a non-confirmable Address Query POST for the target ML-EID.
   The [Multicast Protocol for Low-Power and Lossy Networks](https://www.rfc-editor.org/rfc/rfc7731.html)
   must relay it on the same radio interface, suppress duplicates and
   deliver it locally. [INET's multicast forwarding loop](https://github.com/inet-framework/inet/blob/v4.8.0/src/inet/networklayer/ipv6/Ipv6.cc)
   skips the incoming interface. Add this relay in MIoT and keep MLE
   Parent Requests confined to one radio hop.
2. The parent of a registered MED sends a separate confirmable Address
   Notification POST to the requester. Include the target, child's
   mesh-local interface identifier, **parent's RLOC16** and time since
   last contact. Dispatch this as an inbound request. Complete the lookup
   by target address, independently of the original query's CoAP token.
   Acknowledge the accepted notification.
3. Bound cache and pending packet lifetimes. Start each trial with an
   outstanding query. Inject two notifications for the same target and
   child identity in both orders. Let router 1 report 20 s since last
   contact and router 2 report 1 s. Following OpenThread's resolver,
   keep router 2's fresher registration. The first accepted notification
   can release the waiting datagram. After both arrive, send a fresh
   probe and check which router forwards it to the child.

For example, router 3 sends toward router 1 (`0x0400`) for a MED whose
own locator is `0x0401`. Router 2 relays the mesh frame, changing only
the hop count and per-link envelope. Router 1 resolves the final radio
hop using its child table. Preserve the IPv6 endpoint addresses throughout.
Check the mesh hop budget separately from the IPv6 Hop Limit.

On the 3–2–1 line both paths start with radio neighbor 2. For the new
mapping, router 3 sends directly to router 2 without a mesh header.
Require router 2 to deliver the fresh probe to its child and check that
no copy goes to router 1. A count of transmissions from router 3 to
router 2 cannot identify the winner.

The [mesh serializer](../../../src/miot/linklayer/lowpan/LowpanMeshHeaderSerializer.cc)
already handles short addresses. In [LowpanLayer](../../../src/miot/linklayer/lowpan/LowpanLayer.cc)
select mesh encapsulation per packet. Leave direct neighbor traffic
unencapsulated at the mesh layer. Accept the local extended address
and any currently assigned short address. Calculate header length from
both address widths and recognize the local router locator.
Two short addresses use five bytes with an inline hop count. Budget
the additional byte for an extended hop count before fragmenting.

Hold unresolved datagrams before compression until lookup completes
or a bounded deadline expires. The current unicast path drops immediately
when neighbor lookup returns no address. In the three-router line,
place the end routers out of range. Require a query on the first send,
no new query for the cached destination and a timeout with no data
delivery for an unregistered address.

Run the size comparison before the move, on the path through router 1.
Vary payload length across the actual one-frame limit with the selected
security and mesh headers. Inspect every hop and require one application
delivery per datagram with the original bytes. Separately choose a
payload producing at least three fragments. Suppress every copy of a
middle fragment on the last hop and check reassembly expiry without
delivery.

### TH4. Measure recovery after a parent change

In `Reparent`, keep the 1–2–3 backbone intact. Verify a successful CoAP
GET from router 3 and a live mapping to router 1. Then move only the
child's usable link from router 1 to router 2. Configure a 30 s child
timeout and exercise the MED's periodic Child Update and retry procedure
so it can detect the loss even when no downlink reaches it.

Send 60 non-confirmable GETs from router 3 to the same ML-EID, at odd
seconds from 1 to 119 after the cut. Use a unique token per request.
This keeps a complete outage within the [64 pending requests](../../../src/miot/applications/coap/CoapEndpointBase.ned)
allowed by default. [CoapEndpointBase](../../../src/miot/applications/coap/CoapEndpointBase.cc)
can retain an unanswered request for 247 s. Require 60 admitted requests
and zero capacity rejections. Compare with an unbroken link under the
same schedule.

Have both parents allocate child ID 1. The child's RLOC16 changes from
`0x0401` to `0x0801`. Router 3's cached parent changes from `0x0400`
to `0x0800`. Keep router 1 reachable. Losing a child does not invalidate
the route to its former parent.

Trace detection, reattachment, stale mapping removal and cache repair.
Count recovery only on a matching response to a GET issued after
reattachment and delivered through the new parent. A queued earlier
request cannot satisfy this check. Report timeout if none arrives by
120 s. Report unanswered probes at that deadline separately from
confirmed drops.

In a separate run, exercise the stale mapping explicitly. Once router 1
has removed the child, send a probe while router 3 still has the old
mapping. Verify those preconditions before injecting the probe. Follow
[OpenThread's no-route error path](https://github.com/openthread/openthread/blob/main/src/core/thread/mesh_forwarder_ftd.cpp)
and return ICMPv6 Destination Unreachable, code 0, to the mesh source.
At router 3 check the Thread interface, locator addresses and quoted
IPv6 destination before invalidating that mapping.
Require a new lookup on the next send. Keep another cached destination
as a control. Reuse the old child ID in another run and verify
that a different child never accepts a packet for the original ML-EID.

### TH5. Deliver to a sleepy child

Switch the child to a [Sleepy End Device](https://openthread.io/guides/thread-primer/node-roles-and-types)
with the receiver off while idle. Enable management and register a poll
client. Allow the attached child's parent to serve indirect requests
through its MLE child table. The [TH5 example](../../../examples/thread/README.md#deliver-to-a-sleepy-child)
extends the coordinator path to registered sleepy children. Connect MAC Data Requests and the Frame Pending indication
to the [MAC's pending transactions](../../../src/miot/linklayer/ieee802154/Ieee802154PendingTransactions.h).
Bound entries per child. Keep only the original for completion tracking
at the bridge. Complete each submission once on delivery, terminal
failure, expiry or child removal. Include retries, empty
polls, multiple pending frames and loss of the poll acknowledgment.

After attachment and any fast polling, use a 1 s poll period. Have the
parent send one single-frame downlink to its own child 100 ms after
receiving an empty poll. Verify admission to the MAC's indirect queue.
Exclude other traffic and record the next actual poll time. Set the
[bridge delivery lifetime](../../../src/miot/linklayer/lowpan/LowpanManagedMac.ned)
to 3 s in both cases so its default 1 s deadline cannot mask MAC expiry.

With beacon order 15, [MIoT's MAC](../../../src/miot/linklayer/ieee802154/Ieee802154StandardMac.cc)
uses 15.36 ms per persistence unit. Set the MAC attribute
`macTransactionPersistenceTime` before enqueue and verify its value.

| Units | Lifetime from MAC admission | Expected result |
| ---: | ---: | --- |
| 128 | 1966.08 ms | The next poll finds data pending. Require one delivery after about 900 ms of waiting plus channel access and transfer time. |
| 32 | 491.52 ms | The transaction expires before the next poll. Require an expiry confirmation, no pending indication and no delivery. |

Observe two further polls to catch duplicates or late delivery.
For the always-listening control, send directly at the same offset
from attachment, since that child does not poll. Measure radio-on time
directly before drawing conclusions about energy.

[Review 49](../../../tests/reports/black-box/49/README.md) records the
delivery, expiry, loss, concurrent traffic, capacity and removal checks.
[Review 50](../../../tests/reports/black-box/50/README.md) adds exhaustion
of a poll's MAC retries and reuse of a retired short address before the
old transaction deadline. [Review 53](../../../tests/reports/black-box/53/README.md) checks two
sleepy children with staggered polls, a per-child limit and a deadline
between polls. The [transaction boundary examples](../../../examples/thread/README.md#follow-a-transaction-across-a-change-of-state)
add simultaneous poll starts, retirement before an ACK, reuse during a
delayed confirmation, a change of parent and polls on either side of the
MAC deadline. They distinguish aborting a submission at the parent from
preventing reception of a signal already on the air.

### Use the services from an INET application

The [UDP examples](../../../examples/thread/README.md#use-ordinary-udp-applications)
separate the reusable `ThreadMle` and `ThreadAddressService` modules from
the probes and fault injection in `ThreadDiscovery` and `ThreadResolver`.
The sender addresses a child by its stable endpoint and binds to its
own router locator for return traffic. IPv6 holds an unresolved outgoing
datagram until a notification supplies the parent or the lookup expires.
For [both packet modes](../../../tests/check-thread-services.py), follow
the first query and the subsequent cache hit through the relay to the
child. Compare the direct and polled deliveries and repeat with an
unknown endpoint to check the timeout path.

## Standards and release checks

Use the [Thread 1.4.1 specification](https://threadgroup.org/ThreadSpec)
as the target edition. The Thread Group distributes it by request.
Before freezing TH1 fixtures, map each supported role, timer, security
condition, required field and permitted alternative to the applicable
clauses in that edition. The linked OpenThread material explains the
design. Pin a reference implementation revision for independent traces
and distinguish its choices from Thread requirements.

Check mesh and fragment layout against [RFC 4944 §§5.2–5.3](https://www.rfc-editor.org/rfc/rfc4944.html#section-5.2)
and compression against [RFC 6282 §§3–4](https://www.rfc-editor.org/rfc/rfc6282.html#section-3).
Run the [shared checks](README.md#how-to-verify-each-implementation-change)
and retain the existing [managed and associated links](../../../INTEGRATION.md)
and [RPL examples](../../../examples/rpl/README.md) as regression controls.

Leave dynamic router promotion, Leader replacement, partition merging,
commissioning, border routing, service discovery and general application
multicast for subsequent profiles. The proposed security model can
measure overhead and state transitions only.
