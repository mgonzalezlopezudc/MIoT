# Discover a Thread parent candidate

The child sends a Parent Request to the link-local all-routers group.
A Leader replies, but the reply can arrive after the child has started
another search. How does the child tell which request the Leader heard?

The child sends a new eight-byte challenge with each request. The
Leader echoes it in the response and supplies its own challenge for
a future Child ID Request. The child records a candidate only if the
echo matches the current search while its response window is open.
This first part of [TH1](../../doc/project/plans/thread.md#th1-establish-the-control-path)
stops before attachment.

## Run the three cases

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

## Follow the return path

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
sequence. It provides no encryption or authentication. The MAC runs
without Thread link security.

The [readiness review](../../doc/project/plans/thread-review.md)
describes the remaining integration work. The example does not select
among competing parents, exchange Child ID messages, install child
routes or establish Thread conformance.
