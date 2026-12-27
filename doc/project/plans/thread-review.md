# Thread implementation readiness review

Keep the [proposed attachment and reparenting experiments](thread.md).
Before implementing them, resolve four integration gaps. The first
affects even a single child on a quiet link. A correctly addressed
Parent Request can reach IPv6 and never arrive at the Mesh Link
Establishment (MLE) socket.

This is a static review of MIoT `b0a5cf0`, stock INET v4.8.0 and
the local Thread draft with SHA-256
`5ad2b08bbd521731eeed50647d9490a3f61144dd5c054e1fa62e74bea948261d`.
The original draft is unchanged. OpenThread links below pin one
implementation for comparison. The [Thread Group](https://threadgroup.org/ThreadSpec)
distributes the target 1.4.1 edition by request. Its clauses remain
unverified. Treat the proposed checks as engineering decisions pending
that review. No Thread simulation was run.

## 1. TH1–TH2 need a receiving socket and a usable short address

[OpenThread's attachment sequence](https://openthread.io/guides/thread-primer/network-discovery)
starts with multicast discovery. The plan selects the correct
[MLE port](https://github.com/openthread/openthread/blob/fa9767c48286cbc10dd7560454ee86c4bc753ba7/src/core/thread/mle_types.hpp#L78)
for this reference. [INET UDP](https://github.com/inet-framework/inet/blob/v4.8.0/src/inet/transportlayer/udp/Udp.cc#L1078-L1085)
also filters multicast by socket membership. Join `ff02::2` on the
router's receiving socket on the Thread interface. Verify both IP
reception and delivery to MLE. Repeat without socket membership to
isolate a socket drop from a radio loss. Keep unicast reception working
on port 19788.

On attachment, the child must install its routing locator's short
address in the MAC's information base. The [standard MAC](../../../src/miot/linklayer/ieee802154/Ieee802154StandardMac.cc)
uses `macShortAddress` for both source selection and destination
filtering. Changing only the resolver leaves the radio using an old
identity. The [current adapter](../../../src/miot/linklayer/ieee802154/Ieee802154MacServiceAdapter.cc)
throws on GET and SET confirmations.

Give the Thread adapter the confirmation handlers and one increasing
request-ID sequence for DATA, SET, GET and polls. The existing
[management application](../../../src/miot/applications/ieee802154/Ieee802154ManagementApp.cc)
shows how to share the allocator. Record pending state before submitting
a SET because confirmation can occur inside the call. A busy admission
also consumes its request ID. Retry with a fresh ID. Gate ordinary
traffic until the address is installed, retire it on detach and
invalidate queued frames tied to the previous attachment.

**Acceptance check.** Force a busy SET, then success. Send separately
addressed frames requesting acknowledgments to `0x0401` and `0x0801`
after the move. Confirm both reach the child's radio, only the new
address elicits an acknowledgment, and exactly one payload reaches
the application. Repeat with the old parent still reachable.

## 2. TH3 needs distinct multicast, mesh and IPv6 forwarding paths

The draft correctly identifies the same-interface multicast problem.
There is an earlier obstacle. The Multicast Protocol for Low-Power and
Lossy Networks (MPL) uses IPv6 option `0x6d`
([RFC 7731 §6.1](https://www.rfc-editor.org/rfc/rfc7731.html#section-6.1)).
[INET's option handler](https://github.com/inet-framework/inet/blob/v4.8.0/src/inet/networklayer/ipv6/Ipv6.cc#L1317-L1324)
discards an unrecognized option of this class. Also,
[local delivery](https://github.com/inet-framework/inet/blob/v4.8.0/src/inet/networklayer/ipv6/Ipv6.cc#L670-L681)
can start before forwarding.

Handle the option and duplicate check before exposing a query to the
local Thread Management Framework endpoint or scheduling a relay. Verify
that the option survives 6LoWPAN serialization and decompression.
Join `ff03::2` at the endpoint. Inject two copies with the same MPL
seed identifier and sequence, then one with another seed and the same
sequence. Expect two distinct local queries. Inspect relay decisions
separately from protocol retransmissions. Keep link-local Parent
Requests on the originating link.

For unicast, make the handoff to the final parent explicit.

```mermaid
flowchart LR
    R3[Router 3] -->|Mesh destination 1| R2[Router 2]
    R2 -->|Mesh hops left decreases| R1[Router 1]
    R1 -->|IPv6 Hop Limit decreases| C[Child]
```

[LowpanIpv6NetworkLayer](../../../src/miot/linklayer/lowpan/LowpanIpv6NetworkLayer.ned)
defaults to forwarding disabled. Enable IPv6 forwarding on routers,
install the child's route and disable
[IPv6 redirects](https://github.com/inet-framework/inet/blob/v4.8.0/src/inet/networklayer/ipv6/Ipv6.ned#L70)
on the shared radio. Verify the inner Hop Limit stays unchanged at
router 2 and decreases once on the final parent's IPv6 forwarding path,
as in [OpenThread](https://github.com/openthread/openthread/blob/fa9767c48286cbc10dd7560454ee86c4bc753ba7/src/core/net/ip6.cpp#L1537-L1558).
After reparenting, router 2 becomes that final parent. Check the last
radio hop and absence of forwarding to router 1 in the repaired case.

## 3. TH4 needs a Thread-specific no-route error path

In the stale-cache trial router 3 sends from its mesh-local endpoint
address. Router 1 must be able to report a missing child to router 3's
routing locator (RLOC). Those addresses differ.
[OpenThread addresses the error to the mesh source](https://github.com/openthread/openthread/blob/fa9767c48286cbc10dd7560454ee86c4bc753ba7/src/core/thread/mesh_forwarder_ftd.cpp#L447-L454)
and [quotes only the original IPv6 header](https://github.com/openthread/openthread/blob/fa9767c48286cbc10dd7560454ee86c4bc753ba7/src/core/net/icmp6.cpp#L126-L135).
[INET's generic error path](https://github.com/inet-framework/inet/blob/v4.8.0/src/inet/networklayer/icmpv6/Icmpv6.cc#L339)
sends to the original IPv6 source instead.

Carry the mesh source through decapsulation. At router 3, intercept
validated Thread errors in [LowpanIcmpv6](../../../src/miot/linklayer/lowpan/LowpanIcmpv6.cc)
before generic transport dispatch. For a UDP datagram the
[UDP handler](https://github.com/inet-framework/inet/blob/v4.8.0/src/inet/transportlayer/udp/Udp.cc#L1178-L1193)
expects eight bytes beyond the quoted IPv6 header. Preserve ordinary
ICMPv6 and RPL error processing outside this path.

**Acceptance check.** Use different endpoint and locator addresses.
Verify the actual error recipient, checksum, interface, code, locator
pair and quoted target. An accepted error should cause a new lookup
for that target alone. Repeat with a truncated quote and an unrelated
target. Deliver a delayed error after cache repair. The
[reference resolver](https://github.com/openthread/openthread/blob/fa9767c48286cbc10dd7560454ee86c4bc753ba7/src/core/thread/address_resolver.cpp#L988-L1007)
removes by quoted destination after its checks. If MIoT additionally
requires the reporting parent to match the current cache entry, record
that stricter choice and compare the resulting extra lookups.

## 4. TH5 needs more than one outstanding indirect frame

The [managed bridge](../../../src/miot/linklayer/lowpan/LowpanManagedMac.cc)
waits for its single current frame to complete before submitting
another in unslotted operation. [The base class](../../../src/miot/linklayer/lowpan/LowpanNativeMacBase.cc)
owns that original until completion. A sleepy child could therefore
hold up every other child and direct traffic even if the MAC queue
has space.

Track bounded outstanding originals by a unique live handle and
request ID in the Thread adapter. Retire each exactly once on delivery,
failure, expiry, cancellation or child removal. Prevent a late
confirmation from completing a replacement after handle reuse.
Keep the existing bridge behavior for other protocols.

**Acceptance check.** Admit two frames to the MAC for one sleeping
child before its first poll. Deliver independent direct traffic while
both wait. Exercise out-of-order confirmations, removal and reuse.
Count MAC admissions separately from adapter queue entries.

The draft's timer comparison is sound for the current
[MAC calculation](../../../src/miot/linklayer/ieee802154/Ieee802154StandardMac.cc).
At beacon order 15 the persistence unit is 15.36 ms. The two lifetimes
of 491.52 ms and 1966.08 ms bracket the intended 900 ms wait and both
fit within the proposed 3 s bridge deadline. Check actual MAC admission
and poll times. Preserve the 60-request limit in TH4 as well. With
[the current CoAP defaults](../../../src/miot/applications/coap/CoapEndpointBase.ned),
an unanswered exchange can remain pending for 247 s and the default
capacity is 64. Use a fresh endpoint or verify the number of free
entries before the first timed probe.
