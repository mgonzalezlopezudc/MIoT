# Discover a Thread parent and attach a child

Use `Discovery` to see how a child identifies a candidate, or jump to
[`Attach`](#attach-and-exchange-a-probe) to follow the address change
and a UDP round trip.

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

These examples use preconfigured radios and explicit next hops for
one-hop traffic. They omit dataset negotiation, router election,
general application forwarding, roaming and sleepy children. The
[readiness review](../../doc/project/plans/thread-review.md) records
the design gaps identified before implementation. This experiment makes
no claim of Thread conformance.
