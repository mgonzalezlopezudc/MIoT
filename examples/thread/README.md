# Attach a Thread child and route packets to it

Use `Discovery` to see how a child identifies a candidate, or jump to
[`Attach`](#attach-and-exchange-a-probe) to follow the address change
and a UDP round trip. In the [three-router example](#find-a-child-across-three-routers),
a remote sender learns which parent can reach the child. In the
[sleepy-child example](#deliver-to-a-sleepy-child), the parent waits for
the child to wake and request its downlink. The [Matter continuity
study](../matter/continuity.md) follows a controller through a stale
address lookup, a retry and a change of parent.

## Discover a candidate

The child sends a Parent Request to the link-local all-routers group.
A Leader replies, but the reply can arrive after the child has started
another search. How does the child tell which request the Leader heard?

The child sends a new eight-byte challenge with each request. The
Leader echoes it in the response and supplies its own challenge for
a future Child ID Request. The child records a candidate only if the
echo matches the current search while its response window is open.
This first part of [TH1](../../doc/project/plans/thread.md#th1-establish-the-control-path)
stops before attachment.

### Run the three discovery cases

From the repository root with a release build, run the following in Bash.

```bash
source setenv
out=$(mktemp -d "$MIOT_ROOT/out/thread-XXXXXXXX")
cd examples/thread
for cfg in Discovery DifferentContext DelayedReply; do
    mkdir "$out/$cfg"
    miot --release -u Cmdenv -f omnetpp.ini -c "$cfg" -r 1 \
        --result-dir="$out/$cfg" > "$out/$cfg/log" 2>&1 || exit 1
done
grep -E 'Parent|MLE' "$out"/*/log | grep -E '\[(INFO|WARN)\]'
echo "$out"
```

[The configuration](omnetpp.ini) inherits the managed radio pair from
[the 6LoWPAN example](../lowpan/link.inc). Run 1 sends serialized frames.
Run 0 uses structured frames. Both use seed set 0, channel 15, PAN
`0x1234` and a 3 s observation interval. Node 0 is the child and node 1
is the Leader. The domain lists the two radios without static neighbor
mappings.

| Configuration | What happens by 3 s |
| --- | --- |
| `Discovery` | At 1 s the child sends a 36-byte MLE request. The Leader schedules its 78-byte MLE reply 20 ms after receipt. The child records one candidate at about 1.029344 s with locator 1024 (`0x0400`). |
| `DifferentContext` | The Leader uses a different simulated context. It rejects the request, sends no reply and the child's 750 ms search window expires. |
| `DelayedReply` | The child starts a second search after 50 ms. The Leader has room for one pending response and rejects the second request. Its first reply, delayed 60 ms from reception, reaches the child during the second search. The echoed challenge fails to match and both windows expire. |

Inspect `parentRequestsSent`, `expiredWindows`, `staleResponses`,
`parentCandidates` and, on success, `candidateRloc16` at the child.
At the Leader compare `parentResponsesSent` and `discoveryRejected`.
The locator belongs to the Leader. The child has no assigned short
address at this stage.

### Follow the discovery return path

[ThreadDiscovery](../../src/miot/routing/thread/ThreadDiscovery.cc)
joins `ff02::2` at the Leader's UDP socket on the selected interface.
Both roles use port 19788 and IPv6 Hop Limit 255. After accepting the
request, the Leader recovers the extended radio address from the
child's link-local interface identifier. It checks PAN membership
and installs a temporary 6LoWPAN mapping for that address. An explicit
unicast next hop lets the reply use that mapping on the same interface.
The mapping expires one configured response window after the scheduled
reply. This assumes a link-local address derived from the radio's
extended identifier.

The [codec](../../src/miot/routing/thread/ParentDiscovery.cc) models
the request and response fields for this one child and one Leader.
It follows [OpenThread's request](https://github.com/openthread/openthread/blob/fa9767c48286cbc10dd7560454ee86c4bc753ba7/src/core/thread/mle.cpp#L5071-L5097)
and [response](https://github.com/openthread/openthread/blob/fa9767c48286cbc10dd7560454ee86c4bc753ba7/src/core/thread/mle_ftd.cpp#L1901-L1934)
as implementation references. Version 5, a single Leader in partition
1, a 40 dB advertised margin and fixed connectivity are profile choices.
The margin is independent of the actual received signal. The example
uses readable fields, a four-byte simulation marker and a fixed key
sequence. It provides no encryption or authentication. The discovery-only cases leave the MAC security model disabled.

## Attach and exchange a probe

In `Attach`, the child starts at 1 s and waits for the full 750 ms
response window. It chooses the eligible router with the highest
advertised link margin. The minimum is 10 dB and a tie favors the lower
router locator. These are local ranking choices. The two-parent experiment
uses fixed margins so the later candidate wins reproducibly.

```mermaid
sequenceDiagram
    participant C as Child
    participant P as Parent
    C->>P: Parent Request with challenge A
    P-->>C: Parent Response with A and new challenge B
    C->>P: Child ID Request with B, timeout and endpoint IID
    P-->>C: Child ID Response with locator 0x0401
    C->>C: Set MAC short address and install IPv6 locator
    C->>P: Child Update with assigned locator
    P-->>C: Child Update Response
    C->>P: UDP probe from endpoint 1 to endpoint 2
    P-->>C: UDP echo with sequence 1
```

The [attachment module](../../src/miot/routing/thread/ThreadAttachment.cc)
registers one mesh-local endpoint identifier (ML-EID) per child. Its
interface identifier (IID) is sent with compression context 0. In this
example `fd12:3456:789a:1::1` identifies the child throughout the run.
The parent allocates the lowest available child ID. Router 1 and child
ID 1 give short address `0x0401` and the separate routing locator
`fd12:3456:789a:1:0:ff:fe00:401`. The child enters the attached state
only after its MAC confirms the address change. Busy submissions retry
with a new request ID.

The first update comes 10 ms after attachment. The parent then binds
the child's endpoint to the new short address. Later updates refresh
the 12 s registration every 6 s. The parent expires entries on its own
clock. In the maintenance-disabled cases the child sends only the first
update and retires its address one timeout later. The probe uses a
separate socket on port 30001. Its four bytes encode sequence 1. The
child blocks the probe while detached. The parent echoes it only for
a registered endpoint.

Run from the repository root with a release build.

```bash
source setenv
out=$(mktemp -d "$MIOT_ROOT/out/attachment-XXXXXXXX")
cd examples/thread
for cfg in Attach LostChildId StaleResponse DifferentMacKey TwoParents FullTable Expire Reuse; do
    mkdir "$out/$cfg"
    miot --release -u Cmdenv -f omnetpp.ini -c "$cfg" -r 1 \
        --result-dir="$out/$cfg" > "$out/$cfg/log" 2>&1 || exit 1
done
grep -E 'Selected parent|Child attached|Expired child|Child table full|sequence=1|Probe blocked' "$out"/*/log
echo "$out"
```

| Configuration | Observation in serialized run 1 with seed 0 |
| --- | --- |
| `Attach` | Attachment at 1.763920 s. The parent receives the 16 s probe and the child receives one echo. |
| `LostChildId` | The child discards the first complete Child ID response before setting the address. It repeats discovery, attaches at 3.260720 s and sends a probe 1 s later. The same parent entry remains live through 120 s. |
| `StaleResponse` | All three replies echo an incorrect challenge. The child sends no Child ID request. |
| `DifferentMacKey` | With different MAC key indices, three requests produce no Parent Response. |
| `TwoParents` | The 50 dB router replies later than the 40 dB Leader. The child selects router 2, takes `0x0801` and exchanges the probe with endpoint 3. |
| `FullTable` | A second child starts at 4 s. The single entry is occupied and only the first child exchanges a probe. |
| `Expire` | The first registration lapses without refresh. The child blocks its probe. |
| `Reuse` | With a 5 s timeout, endpoint 1 expires before endpoint 3 starts at 8 s. The parent allocates `0x0401` again. Only the replacement receives an echo. |

The network runs to 20 s except in `LostChildId`. Inspect `attachedAt`,
`childRloc16`, `childUpdates`, `echoesReceived`, `liveChildren` and
`probesReceived` alongside the order and addresses in the event log.

### Scope

The [OpenThread request](https://github.com/openthread/openthread/blob/fa9767c48286cbc10dd7560454ee86c4bc753ba7/src/core/thread/mle.cpp#L5175-L5236)
and [response](https://github.com/openthread/openthread/blob/fa9767c48286cbc10dd7560454ee86c4bc753ba7/src/core/thread/mle_ftd.cpp#L2918-L2967)
informed the field selection. This profile fixes the partition, prefix,
version, timestamp and key sequence. Network data is empty. The attachment
cases enable a separate MAC model with six auxiliary header bytes, a
four-byte simulation marker and counters per wire source address. It
provides no cryptographic protection. Expiry retires the counter for the
released short address.

The attachment examples use preconfigured radios and explicit next hops for
one-hop traffic. They omit dataset negotiation, router election,
general application forwarding and roaming. The
[readiness review](../../doc/project/plans/thread-review.md) records
the design gaps identified before implementation. This experiment makes
no claim of Thread conformance.

## Find a child across three routers

In [RouterLine](routing.ini), router 3 knows the child's mesh-local
endpoint address, but needs to discover which parent can reach it. It
holds the first datagram while it asks the network. The parent replies
with its own locator. Router 3 uses its learned path to that locator,
and the parent uses its child registration for the last radio hop.

```mermaid
sequenceDiagram
    participant R3 as Router 3
    participant R2 as Router 2
    participant R1 as Router 1
    participant C as Child
    R3->>R2: Address Query for endpoint 1
    R2->>R1: Relay the query on the same interface
    R1->>R2: Address Notification with parent 0x0400
    R2->>R3: Relay notification
    R3->>R2: Empty CoAP ACK
    R2->>R1: Relay ACK
    R3->>R2: Probe 1 toward 0x0400, mesh hops 8
    R2->>R1: Mesh hops 7
    R1->>C: Direct unicast to 0x0401, IPv6 Hop Limit 31
```

The diagram shows logical exchanges. The ACK and the released probe can
be in flight together. Each adjacent pair is 10 m apart. An 11 m range
limit prevents reception between the ends. The child starts at 2.2 s.
The first probe leaves the application at 4.4 s. The second uses a
cached mapping. The end-to-end IPv6 addresses remain
`fd12:3456:789a:1::4` and `fd12:3456:789a:1::1`.

### Read the traces

1. The [routers](../../src/miot/routing/thread/ThreadRouter.cc) exchange
   MLE Link Requests and Link Accepts. Router 1 reports inbound quality
   2 for router 2, and router 2 reports 3 for router 1. The weaker
   direction sets the link cost. The path from 3 to 1 costs 1 + 2 = 3.
   Link challenges repeat every 6 s. Links last 8 s and advertised paths
   last 5 s. Staggered replies separate transmitters that cannot hear
   each other.
2. Advertisements distribute costs and the example's Network Data.
   Routers install the stable mesh-local prefix in compression context
   0 and a temporary prefix in context 1. The leader changes the temporary
   prefix on its first advertisement after 5 s. At 11 s the routers
   report full version 3 and stable version 2. The child receives only
   stable version 2 in the attachment and update exchanges.
3. The [resolver](../../src/miot/routing/thread/ThreadResolver.cc)
   uses a separate CoAP endpoint on UDP port 61631. A non-confirmable
   POST to `ff03::2` at `/a/aq` asks for the endpoint. The parent sends
   a confirmable POST to `/a/an` with the target, child interface
   identifier, parent locator and last contact age. Target matching
   completes the lookup. The notification has its own message ID and
   receives an empty ACK. Each resolver handles one target with up to
   eight waiting packets, a 750 ms lookup deadline and a 4 s cache lifetime.
4. The [multicast relay](../../src/miot/linklayer/lowpan/LowpanIpv6.cc)
   sends each eligible query once per router. The IPv6 Hop-by-Hop MPL
   option uses the source address as seed. Each node remembers up to
   256 source and sequence pairs for 60 s. Link-local discovery remains
   on one hop. The relay omits Trickle retransmission and repair.
5. The [adaptation layer](../../src/miot/linklayer/lowpan/LowpanLayer.cc)
   selects a mesh header per packet. At router 2 the mesh hop count
   decreases while the IPv6 Hop Limit stays at 32. Router 1 reassembles
   the packet, routes it to the registered child and reduces the IPv6
   Hop Limit to 31. The final radio hop has no mesh header.

### Reproduce the controls

Run from the repository root with a release build. The
[checker](../../tests/check-thread-routing.py) selects serialized run 1
with seed 0. It prints a new directory containing each log and scalar file.

```bash
source setenv
python3 tests/check-thread-routing.py --mode release
```

| Configuration | Observation through 11 s |
| --- | --- |
| `RouterLine` | One query, one cache hit and two 12-byte probes at the child. |
| `ExpiredLookup` | A 500 ms cache lifetime forces a second lookup. Both probes arrive. |
| `UnknownEndpoint` | Endpoint 99 has no registration. The held datagram expires. |
| `AgedRoute` | Router 2 stops advertising after 2 s. Router 3 loses the route to router 1 and its lookup times out. |
| `OlderFirst`, `FresherFirst` | Router 1 reports age 20 s and router 2 reports 1 s. The second probe always uses router 2 directly and reaches its child. Only the first probe in `OlderFirst` goes toward router 1 and is lost. |
| `PayloadSweep` | All five payloads arrive once. The frame counts below show where each link starts fragmenting. |
| `ExtendedMeshBudget` | Setting 15 mesh hops adds one header byte. A 75-byte payload now needs two frames on the mesh path. |
| `MissingFragment` | The child suppresses the fragment at byte offset 120. One incomplete reassembly expires and no probe arrives at the application. |
| `ShortQueryBudget` | IPv6 Hop Limit 1 stops the multicast relay. The pending lookup times out. |
| `ShortMeshBudget` | Mesh hop count 1 prevents transit through router 2. |
| `ShortIpBudget` | The mesh can reach router 1, but IPv6 Hop Limit 1 prevents the final forwarding step. |

The frame budget is 106 bytes after the modeled MAC overhead. The
ordinary mesh header consumes five bytes. The encoded IPv6 and UDP
headers in the sweep consume 26 bytes, leaving 75 application bytes on
the mesh path and 80 on the direct hop. These limits depend on the
chosen addresses, compression contexts, security overhead and hop counts.

| UDP payload bytes | 75 | 76 | 80 | 81 | 220 |
| --- | ---: | ---: | ---: | ---: | ---: |
| Frames per mesh link | 1 | 2 | 2 | 2 | 3 |
| Frames on the final link | 1 | 1 | 1 | 2 | 3 |

The two freshness trials start with the child already attached to router
2 and inject both contact ages. The child stays in place. The routing
profile uses three fixed router IDs, configured directional quality,
two known prefix versions and a deterministic advertisement schedule.
Only the example's probe sender holds unresolved datagrams. The MLE
envelope retains simulated integrity. The
[OpenThread resolver](https://github.com/openthread/openthread/blob/main/src/core/thread/address_resolver.cpp)
and [MPL option format](https://www.rfc-editor.org/rfc/rfc7731.html#section-6.1)
are design references. The experiments establish local model behavior.

## Recover after a parent change

In [Reparent](recovery.ini), a child changes parent at the edge of a
three-router network. Router 3 can still reach both routers. The question
is how long it takes to reach the **same child** again.

Router 3 sends a non-confirmable CoAP GET to the child's `/parent`
resource at 9 s. This warms the cache and establishes that the child is
reachable. At 12 s the radio model switches the child's usable link from
router 1 to router 2. The client sends 60 more GETs at odd seconds from
13 through 131. Each has a distinct token. The child returns the parent
locator it sees when processing the request.

| Time in the seed-zero run | Observation |
| --- | --- |
| 9.142 s | The warm-up reply names router 1, locator `0x0400`. |
| 20.983 s | Three unsuccessful Child Update attempts trigger rediscovery. |
| 21.746 s | The child attaches to router 2. Its short address changes from `0x0401` to `0x0801`. |
| 33.022 s | After the old registration expires, the GET issued at 33 s elicits an ICMPv6 no-route error. Router 3 removes the stale mapping. |
| 35.116 s | The GET issued at 35 s has triggered a new lookup. Router 3 matches the reply through router 2. |

Recovery took **23.116 s from the cut**. A reply to a GET issued before
reattachment cannot count as recovery. At 132 s, 49 of 60 measured GETs
had replies and 11 were unanswered. Some requests can still be pending
at that cutoff. In `Unbroken` all 60 measured GETs had replies. Both
runs also answered the warm-up GET and admitted every request without
exhausting the CoAP request table.

### Why the old route matters

The child can retire its short address while its former parent still
has a registration. The adaptation layer drops a packet whose short
next hop is no longer assigned. Once the registration expires, the
former parent has no IPv6 route to the endpoint and sends Destination
Unreachable, code 0. The resolver checks the incoming interface, outer
locators and quoted IPv6 addresses before invalidating that endpoint.
It can cache several mappings while resolving one target at a time.

In `StaleMapping`, router 3 sends through the old binding at 45 s. Its
next GET at 47 s uses a fresh lookup. A different child still uses its
cached mapping to router 1. In `IdReuse`, another child has already
acquired `0x0401` when the stale GET goes out at 61 s. It serves only
the request addressed to its own endpoint. These tests use scheduled
changes in link availability and fixed router positions. Router 2 offsets
its advertisements by 100 ms to avoid a simultaneous start with the
periodic GETs.

Run the [four checks](../../tests/check-thread-recovery.py) from the
repository root. They use serialized run 1 with seed 0.

```bash
source setenv
python3 tests/check-thread-recovery.py --mode release
```

## Deliver to a sleepy child

A child that turns off its receiver between polls can miss a direct
transmission. In `SleepyDelivery`, the child advertises its receiver
mode while attaching. After the first direct update, it turns off the
idle receiver and polls its parent every second. The parent registers
the child's short address with the MAC, so it can buffer traffic for
that child even though it is not the PAN coordinator.

Run the [checker](../../tests/check-thread-sleepy.py) from the repository
root with a release build. It prints a directory under `out/` containing
the event log, scalars and vectors for each run. Run 0 uses structured
packets and run 1 uses serialized bytes. Both use seed 0.

```bash
source setenv
python3 tests/check-thread-sleepy.py --mode release
```

In [these configurations](omnetpp.ini), the first poll finds an empty
queue. The parent submits a UDP probe 100 ms later. With beacon order 15,
each unit of MAC persistence lasts 15.36 ms. The next poll reaches the
parent about 900 ms after submission, so the two lifetimes below put it
on opposite sides of the deadline. The bridge allows 3 s for delivery
in both cases, leaving the MAC deadline in control.

| Configuration | Time available | Observed outcome from submission |
| --- | ---: | --- |
| `SleepyDelivery` | 128 units, 1966.08 ms | The child received one probe after 905.824 ms. |
| `SleepyExpiry` | 32 units, 491.52 ms | The MAC expired the frame at 491.52 ms. No probe arrived. |
| `AlwaysListening` | Direct delivery | The child received one probe after 3.168 ms without polling. |

The direct control sends at the same offset from attachment as the
two queued cases. That offset and the two 100 µs outages below depend
on the seed. The checker verifies the event order in each run.

* In `SleepyMultiple`, two probes wait for separate polls while another
  child receives its direct probe. With the per-child limit reduced from
  eight to one in `SleepyCapacity`, only the first sleepy probe is admitted.
* In `SleepyConcurrent`, both children sleep and each can have one
  frame pending. The parent submits two probes for the child polling
  every 1.5 s and one for the child polling every second. One frame
  waits for each child, and the faster poller receives its echo first.
  In `SleepyConcurrentExpiry`, the same queues have only 80 persistence
  units (1.2288 s). The faster child still retrieves its frame, while
  the slower child's frame expires before it polls again.
* In `SleepyPollAckLoss`, the child misses the acknowledgment of its
  request but receives the data. Its MAC repeats the request and finds
  the queue empty. A poll can therefore report no data even when the
  application has just received a packet.
* In `SleepyDataAckLoss`, the parent misses the acknowledgment of its
  downlink. The frame reaches the child's PHY again at the next poll,
  while the application receives the probe only once.
* In `SleepyRemoval`, maintenance is disabled and the poll period is
  extended to 4 s. The parent retires the child after a 3 s timeout,
  aborting the queued transaction before its 4.608 s MAC lifetime ends.
* In `SleepyPollExhaustion`, a 150 ms outage spans the second poll.
  Four radio arrivals alternate with four acknowledgment timeouts and
  the child reports NO_ACK. The parent still holds the frame, so the
  next scheduled poll retrieves it before expiry.
* In `SleepyReuse`, a different sleepy child attaches with the retired
  child's short address. Its first poll finds an empty queue. When it
  sends its own probe, the parent queues a new echo for that endpoint.
  The child retrieves the echo before the old transaction would have
  expired, so expiry alone cannot explain the empty first poll.

The two concurrent cases stop at 5 s and the other runs at 7.5 s. They check simulated delivery and receiver
state, without measuring energy or establishing Thread conformance.
[Review 49](../../tests/reports/black-box/49/README.md) covers the first
eight scenarios. [Review 50](../../tests/reports/black-box/50/README.md)
adds poll exhaustion and locator reuse. [Review 53](../../tests/reports/black-box/53/README.md)
covers the two concurrent queues.

## Follow a transaction across a change of state

The [additional examples](services.ini) distinguish three events that
can be separated in time. A parent decides whether a frame is pending
when it processes a poll. Its MAC later reports the transaction outcome,
and the bridge uses the confirmation to release the corresponding
original packet. A child address alone cannot identify that packet
because another child may have acquired the address in the meantime.

| Configuration | What to look for |
| --- | --- |
| `SleepySimultaneousPolls` | Both children start a poll at the same instant, with one frame waiting for each. Channel access separates their requests and both make progress. |
| `SleepyRemovalInFlight` | A DATA signal reaches the old child before the registration expires, while the ACK arrives at the parent after expiry. The parent records one abort even though the transmission is already under way. |
| `SleepyReuseInFlight` | A replacement at the same short address finds an empty queue, submits its own probe and receives its own echo. |
| `SleepyDelayedCallback` | The adapter delays confirmations generated between 4 and 5 s by 1.6 s. The old abort reaches the bridge while the replacement's frame is waiting. Compare request IDs, bridge correlations and child leases. |
| `SleepyReparent` | The first parent queues a packet during a link outage. The second parent delivers a new packet to the same endpoint. The old registration times out later, aborting its queued packet. |
| `SleepyExpiryBefore`, `SleepyExpiryBoundary`, `SleepyExpiryAfter` | The second poll reaches the parent one microsecond before, exactly at or one microsecond after the 983.04 ms persistence interval ends. Only the early poll sees a pending frame. Even then there is too little time left to complete delivery. |

The timing offsets reproduce specific event orders at seed 0. For
example, the simultaneous polls exercise contention without forcing a
collision. The [checker](../../tests/check-thread-services.py) reads the
poll times and outcomes from each run, so a change in timing that removes
a boundary condition also fails the check.

## Use ordinary UDP applications

In `ThreadUdp`, an INET `UdpBasicApp` on router 3 sends two 12-byte
datagrams to the child's mesh-local endpoint, `fd12:3456:789a:1::1`.
The child runs INET's `UdpEchoApp`. Both use port 30001, the same port
used by the earlier examples for their own probes. To run this example
and the transaction checks above in both packet modes, use the following
command from the repository root.

```bash
source setenv
python3 tests/check-thread-services.py --mode release
```

[ThreadMle](../../src/miot/routing/thread/ThreadDiscovery.ned) occupies
`app[0]` and maintains the attachment and router tables.
[ThreadAddressService](../../src/miot/routing/thread/ThreadResolver.ned)
occupies `app[1]`. It intercepts locally generated mesh-local unicast
datagrams at IPv6's local output hook. On a child, it selects the
attached parent. On a router, it uses the local child table first.
For a remote child, IPv6 holds the first datagram while the router
multicasts an Address Query. Once the parent responds, the service sets
the interface and next hop and asks IPv6 to resume the datagram.
The second send uses the cached binding.

The example binds the sender to its routing locator so that the child
can return the echo through its parent and the routers' learned routes.
The application in `app[2]` supplies no next-hop tag. To see the cost of
sleeping, compare the echo times with `ThreadUdpSleepy`, where both
downlinks wait for polls. In `ThreadUdpUnknown`, the destination changes
to an unregistered endpoint. Each lookup expires after 750 ms without a
reply.

This profile supports one outstanding lookup with up to eight datagrams
for that target. The resolver drops an additional unresolved target or
an excess datagram and records `refusedDatagrams`. It leaves explicit
next hops, other interfaces and traffic outside the configured profile's
mesh-local prefix alone. The examples exercise router-to-child UDP and
the reply path through a router locator. They do not establish general
child-to-child resolution or application multicast support.

## Form a partition and replace a missing Leader

Run `miot --release -u Cmdenv -f formation.ini -c Formation -r 0` here,
then repeat with `-r 1` for serialized radio frames. The routers start
independently, each advertising its own partition ID, weight and Leader
router ID in the MLE Leader Data TLV. The middle router hears both ends
of the line. It adopts the stronger partition and advertises the selection
to the other end. In this example router 3 has weight 90 and the others
have weight 64. Compare `partitionId` and `leaderId` across nodes, then
check the UDP replies at node 3. A shared ID alone cannot demonstrate
that the child is reachable.

In `LostLeader`, router 3 stops advertising after 6 s. The other routers
check for expired Leader information at each advertisement opportunity.
When the lease expires they form new partitions. Router 1 wins the next
comparison with weight 80. The silent router remains active and still
believes it is Leader, so the final state has two partitions. This is
a control-plane failure experiment, not a radio outage.

`ActiveDataset` gives the routers a newer Active Timestamp than the
child. The Child ID Response carries the updated network name inside an
Active Operational Dataset TLV. The timestamp travels separately, as in
[OpenThread's MLE encoder](https://github.com/openthread/openthread/blob/fa9767c48286cbc10dd7560454ee86c4bc753ba7/src/core/thread/mle.cpp#L4026-L4063).
Inspect `activeSeconds` and `datasetUpdates` on the child. In
`StaleParent`, the parent declines to register a child whose timestamp
is newer than its own. This is a conservative local policy.

The optional `formPartitions` model keeps the three provisioned router
IDs, link-quality inputs, PAN, channel, mesh prefix and key context.
It ranks partitions by weight and then ID, accepts reports from a
Leader or its direct neighbor, and uses a seven-second default timeout.
These are bounded simulation choices. The dataset carries only an
ASCII network name and a whole-second timestamp. Router promotion,
full dataset reconciliation, commissioning, infrastructure border
routing and service discovery remain outside these experiments.

## Stage a dataset for an attaching child

In `PendingDataset`, router 1 starts with active timestamp 7 and name
`orchard`. It is provisioned with pending timestamp 9, a replacement active
timestamp of 8, name `grove`, and an eight-second delay. During attachment it
includes the pending timestamp and dataset in the Child ID Response. The
delay sent to the child is the remaining time rounded up to milliseconds;
radio delivery adds a further small delay. In both packet representations,
the parent activates at 8 s and the child at approximately 8.011 s. Compare `activeSeconds`,
`datasetUpdates` and the activation log entries at both nodes.

The [Thread 1.1.1 specification](https://hacksterio.s3.amazonaws.com/uploads/attachments/774805/final_3669thread_1_1_1_specification_UcxB2FRIR4.pdf#page=71)
describes the MLE Pending Operational Dataset and separate Pending Timestamp
TLVs. The [OpenThread dataset definitions](https://github.com/openthread/openthread/blob/main/include/openthread/dataset.h)
identify the Active Timestamp, Delay Timer and Network Name sub-TLVs. This
model carries only those three values and uses a fixed sub-TLV order. It is
not a complete operational dataset: it does not distribute changes among
routers, request missing datasets, persist state, or reconcile partitions.
The other routers in this example retain `orchard`; the name is descriptive
and changing it does not alter radio connectivity. The preconfigured pending
data is a simulation input, not a Commissioner transaction.

## Register and browse a service

`ServiceDiscovery` puts a provider on the child, a registrar on router 1,
and a browser on router 3. At 5 s the provider sends an unsigned DNS UPDATE
containing its AAAA record. The registrar checks that the address in the
record matches the UDP source and retains it for the record TTL. At 7 s the
browser queries the registrar for `_matter._tcp.default.service.arpa`.
The registrar answers with a configured instance's PTR, SRV and empty TXT
records and the registered AAAA record. The browser parses the records and
logs the address and port it discovered. Inspect `registrations`, `answers`,
`discoveries` and `rejected` to distinguish registration from discovery. In
both packet modes the registrar records one registration and one answer,
and the browser records one discovery without rejecting a message. In
`ServiceExpired`, registration succeeds but its one-second TTL expires
before the query, so the browser discovers nothing. `ServiceUnregistered`
also discovers nothing because its provider does not send before the run
ends. Both controls produce the same outcomes in each packet mode.

The UPDATE and DNS-SD message formats are based on [RFC 2136](https://www.rfc-editor.org/rfc/rfc2136.html)
and [RFC 6763](https://www.rfc-editor.org/rfc/rfc6763.html), respectively.
This is a narrow, unsigned exchange over unicast UDP port 5353: it supports
one configured instance, no name compression, no renewal, no conflict
resolution, and no negative answers. The registrar supplies the service
metadata from its configuration rather than receiving it in the update. It
does not implement [SRP's authenticated registration](https://www.rfc-editor.org/rfc/rfc9665.html)
in this profile. For multicast discovery and control, use the border
examples below.

## Connect a wired IPv6 host

`BorderUdp` connects router 1's Ethernet interface to a wired host. The
host sends UDP to the attached child, and the router forwards between
Ethernet and IEEE 802.15.4. The child echoes the datagrams along a static
route through its parent. `BorderService` instead has the child register at
the router's wired address and the wired host browse that registrar. Both
use [the explicit routes](border.xml), including a route on the wired host
for the mesh-local prefix. These configurations demonstrate packet forwarding
and a bounded service exchange; they do not implement Thread Border Router
prefix advertisement, discovery proxying, NAT64, or automatic infrastructure
route configuration. The mesh-local prefix is exposed to the wired host as
a local experiment choice. In both packet modes `BorderUdp` returns two
echoes, while `BorderService` records one registration and one discovery.

## Change an attached child's role

`RoleTransition` reserves locator `0x0c00` for node 0. After attaching as a
child, it changes its MAC short address at 8 s and becomes a router only
after the MAC confirms the change. It joins the router multicast groups,
starts link discovery and advertisements, and changes the address service's
multicast membership. At 18 s it gives up the router locator, leaves the
groups, and restarts child discovery, provided it has no registered children.
In both packet modes the router establishes a link and the child reattaches
at approximately 18.763 s, with `roleChanges = 2`. The old parent can retain
the former child registration until its normal timeout. In `RoleOccupied` and
`RoleDetached`, the promotion is skipped and `roleChanges` remains zero. In
`RoleHasChild`, the promoted router accepts a child and skips demotion, so
the count remains one. Both packet modes show these outcomes.

`AutoRole` replaces the fixed schedule with a local observation rule. The
node retains each directly heard router advertisement for five seconds,
checks the count every second and requires the applicable condition to hold
for two seconds. It promotes when fewer than two routers are heard and
demotes when at least two are heard, subject to the same locator and child
guards. The radio model blocks router 2 from 8 to 18 s, then restores it.
In both modes the count falls to one and triggers promotion; after the count
returns to two, the node demotes and reattaches at approximately 26.761 s.
The count boundaries and hold time prevent an immediate reversal when the
observations change briefly. They are local experiment parameters, not
the Thread-specified router selection policy.

The schedule and reserved router ID are experiment inputs. Alternatively,
`DynamicRouterId` enables `allocateRouterId`, which selects the lowest free ID
among the three supported by this routing profile. The selection includes
other Thread routers and address changes in progress in the same simulated
link domain, as well as uniquely registered short addresses. The domain lookup
does not detect multiple non-Thread interfaces already sharing an address.
The ID remains reserved until the MAC confirms its removal on demotion.
In `DynamicRouterIdExhausted`, all three IDs are occupied and the child
skips promotion. A fixed-locator promotion also checks for conflicts with
other Thread routers and in-progress address changes. Both approaches skip
promotion when the child is detached, and demotion while children remain.

In `DynamicRouterIdRace`, nodes 0 and 3 have both attached by 8 s. They
request the last ID at the same simulation time. The event for node 0 runs
first and takes ID 3. Node 3 stays a child. In `DynamicRouterIdReuse`, node
0 releases ID 3 at 18 s and node 3 takes it at 20 s. The ordering in this
example follows the event scheduler and does not model competing radio
requests.

The allocator uses global simulation state. The three IDs match this
example’s Route64 profile. Leader allocation messages, partition-specific
ownership, release delays, Thread upgrade and downgrade policy, child
transfer and sleepy role changes remain outside the model. The original Thread specification was not available for a
normative review of these procedures.

## Provision a waiting child

`ProvisionedAttach` starts a child with MLE discovery paused and simulation
context 99, while the parent uses context 1. At 300 ms the joiner sends a
link-local multicast request containing its configured identifier and a
fresh challenge. The commissioner matches the identifier and returns a
grant containing the challenge, simulation context, active timestamp and
network name. The joiner installs those values and starts MLE discovery;
attachment and the existing UDP probe then exercise the supplied context.
`UnknownJoiner` changes the identifier, so no grant is issued and the child
does not start discovery. Inspect `requests`, `grants`, `accepted`, and the
attachment scalars in both packet representations. In the seed-zero runs,
the provisioned child attaches at approximately 2.069 s in both modes; the
unknown joiner receives no grant and remains detached.

This is a fictional UDP provisioning protocol, not the Thread Mesh
Commissioning Protocol. The identifier and challenge provide correlation,
not authentication or confidentiality; there is no DTLS, credential
verification, Joiner Router encapsulation, persistent dataset, retries, or
network key exchange. The radios already share a PAN, channel, and simulated
MAC key. The experiment demonstrates the dependency between provisioning and
attachment without claiming secure commissioning or interoperability.

To run any of the later configurations in both packet representations, use
the appropriate INI file from this directory. For example:

```bash
miot --release -u Cmdenv -f routing.ini -c AutoRole -r 0
miot --release -u Cmdenv -f routing.ini -c AutoRole -r 1
miot --release -u Cmdenv -f services.ini -c ServiceDiscovery -r 1
miot --release -u Cmdenv -f border.ini -c BorderUdp -r 1
miot --release -u Cmdenv -f commissioning.ini -c ProvisionedAttach -r 1
```

## Discover a Thread light from Ethernet

Run `miot --release -u Cmdenv -f border.ini -c BorderMatter`. The provider
registers its mesh-local address with the border router. The wired browser
queries `_matter._tcp.local` at ff02::fb on UDP port 5353. The router
answers after a random delay of 20 to 120 ms with a PTR and associated
SRV, TXT and AAAA records. The browser checks the records and emits the
address to the controller on the same host. The controller starts with
an unspecified peer, so discovery is necessary before it can send a read.

| Configuration | Observations in both packet representations |
| --- | --- |
| `BorderMdns` | One registration and one discovery of light.local at fd12:3456:789a:1::1 on port 5540. |
| `BorderMdnsExpired` | A one-second lease expires before the browse. No answer or discovery is recorded. |
| `BorderMatter` | Read, Toggle and Read complete. The light changes state once. |
| `BorderMatterRetry` | Suppressing the first Toggle reply causes one retry and one duplicate at the light. The light finishes on. |
| `BorderMatterExpired` | The controller learns no address and completes no exchanges. The light stays off. |

The multicast query and reply use ID zero, hop limit 255 and an explicit
Ethernet interface. [RFC 6762 §§5–6 and 18](https://www.rfc-editor.org/rfc/rfc6762.html)
describe the general querying, response and message rules. These examples
use one known service type and instance, a single browser and one responder.
Name probing, conflict resolution, known-answer suppression, DNS compression,
authenticated SRP and Matter commissioning remain outside this exchange.
The [Matter endpoint](../matter/) uses preconfigured session identifiers.
