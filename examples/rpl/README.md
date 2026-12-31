# Follow a reading through an RPL network

Run `Diamond` to see a sensor replace a failed route. Run `Storing` and
`NonStoring` to see how a gateway learns a route back to a sensor.
The examples use the native IEEE 802.15.4 MAC, one radio network,
6LoWPAN IPHC and computed UDP and ICMPv6 checksums.

From the MIoT project root, after building the debug library, run

```bash
source setenv
cd examples/rpl
out=$(mktemp -d "$MIOT_ROOT/out/rpl.XXXXXX")
miot --debug -u Cmdenv -f omnetpp.ini -c Diamond -r 0 --result-dir="$out" \
    --cmdenv-express-mode=false '--cmdenv-log-prefix=[%l] event=%e time=%t module=%M ' \
    > "$out/events.log" 2>&1
grep -E 'RPL parent|RPL route|Delivered reading=' "$out/events.log"
grep 'scalar RplNetwork.monitor' "$out"/*.sca
```

Choose `--release` for a release build. Use a fresh result directory when
changing the configuration, build or seeds. To repeat the diamond over
five seed sets, replace `-r 0` with `--repeat=5 '--seed-set=${repetition}'`.
The radio and RPL use random streams 0 and 1 respectively.

## Which route recovered?

```mermaid
flowchart BT
    S["3 · Sensor"] -->|"Fails at 7 s"| A["1 · Relay A"]
    S -->|"Alternate"| B["2 · Relay B"]
    A --> G["0 · Gateway"]
    B --> G
```

[The address configuration](addresses.xml) assigns global IPv6 addresses
without routes. [The PAN bindings](domain.xml) let the adapter resolve
link-local next hops to radio addresses. They convey no reachability.
The path loss model blocks links longer than 11 m, so the two diagonals
are unusable. Before 7 s it also blocks S–B for the first 40 ms of every
second. B starts its routing process at 600 ms. At 7 s S–A fails in both
directions and S–B stays usable. These timings are repeatable experiment
settings. Backoff in whole symbols can produce simultaneous transmissions.
The radio medium models their interference without stopping the run.

S offers a 32-byte UDP reading every 250 ms from 3 s up to 14 s,
excluding the end time. The observer correlates the single source's
sequence numbers with admission to each relay's adaptation layer and
arrival at the gateway application. It distinguishes missing readings,
unexpired readings at the run limit, duplicates and arrivals later than
250 ms. A reading sent before the break cannot end an outage. A complete
recovery in `Diamond` requires a reading generated after the break,
forwarded through B and delivered to G. Check initial delivery through A
separately. A switch may occur without a missed deadline.

In the debug run with seed set 0, the sensor first missed an ACK at
7.005296 s. Reading 16 was lost. Reading 17 was generated at 7.25 s
and delivered through B at 7.262256 s. The resulting 262 ms recovery
includes the wait for the next reading. The sink received 16 readings
through A and 27 through B. In `Fixed` it received only the 16 through A.
The fixed route experiment uses [explicit host routes](fixed.xml).
Across seed sets 0 through 4, every diamond run lost one reading,
delivered 27 unique readings through B and recorded no duplicates.
Recovery ranged from 259.696 to 262.256 ms. Five runs characterize this
particular fault schedule only.

| Configuration | Change to the experiment |
| --- | --- |
| `NoFault` | Keep A usable throughout. |
| `Fluctuation` | Keep both links operational with periodic fades on B for the entire run. |
| `Partition` | Cut both sensor links from 7 to 10 s. Count a restored path via either relay. |
| `Fixed` | Disable RPL and keep the original route through A. |
| `OF0` | Repeat the break with Objective Function Zero. |
| `VersionRepair` | Keep the links up and advance the root's version from 255 to 0 at 7 s. |
| `Suppression` | Use a Trickle redundancy constant of one with the links up. |

## Two roots on one channel

`TwoRoots` places roots at nodes 0 and 3, with nodes 1 and 2 between
them. Both roots advertise instance 0. Each intermediate node sets
`dodagId` to its chosen root's global address and sends UDP readings to
that root. The filter keeps advertisements from the other DODAG from
claiming the node before its selected root is heard. Run the example
with `-c TwoRoots` and inspect the parent changes and both sinks' packet
counts. Without `dodagId`, a node joins the first acceptable DODAG it
hears. If all of that DODAG's neighbors expire and no parent remains,
the node discards its old routes and solicits a new DODAG. `RootFailover`
illustrates this policy: node 1 starts near root 0, the link to root 0 fails
at 7 s, and node 2 advertises root 3's DODAG. After neighbor expiry,
node 1 can join root 3 and its UDP readings can reach that root. A configured
`dodagId` remains pinned through an outage.

DODAG selection is implementation and objective-function dependent under
[RFC 6550 §8.4](https://www.rfc-editor.org/rfc/rfc6550.html#section-8.4).
While attached, the node retains compatible advertisements from other DODAGs
for up to the parent lifetime. On expiry it chooses the lowest advertised
rank, breaking ties by DODAG and neighbor address. Advertisements with infinite
rank or incompatible configuration are excluded. The bounded candidate table
holds at most `maxNeighbors` senders. This policy and the expiry trigger are
local choices. Advertised rank alone cannot establish cross-DODAG link quality.
MRHOF still requires an acknowledged probe before selecting a parent.
`RankedRootFailover` adds a third root. Node 1 hears root 3 through node 2
and root 4 directly, then root 0 crashes at 7 s. Inspect node 1's alternative
advertisements and selection in the event log to compare their ranks and check
that it chooses root 4. `RootFailover` models loss of a link to a root;
`RootCrash` instead crashes node 0 at 7 s and leaves the radio links intact,
exercising recovery from a root lifecycle event. Neither scenario establishes recovery in topologies with
stale descendant routes.

### When advertisements survive a broken return path

A sensor can still hear a root's DODAG Information Objects (DIOs) when
the root can no longer acknowledge the sensor. Those advertisements
keep the neighbor entry fresh. If every retained neighbor has missed
four consecutive acknowledgments and remains unreachable for a full
parent lifetime, an unpinned node without a parent can switch to a
cached alternative at its next maintenance check. An acknowledgment
during that interval clears the failure streak. With no alternative,
the node continues probing while it hears advertisements.

Run `python3 tests/check-rpl-asymmetric.py --mode release` from the
repository root. The check raises root 4's receive threshold to −30 dBm
and addresses readings to root 3. After the original root crashes,
node 1 still receives DIOs from root 4. Both objective functions select
root 3 through node 2 at about 16.07 s and deliver 15 packets before
20 s. MRHOF waits for a link acknowledgment before installing the relay.
OF0 may install a parent from a DIO alone, so the two policies give
different assurances about initial reachability.

### When the same relay advertises a different root

The [recovery check](../../tests/check-rpl-asymmetric.py) also runs a pair
of `RootCrash` variations. Child 2 initially reaches root 0 through relay 1.
The child loses its link to the relay from 6.9 to 11.15 s, so it misses
the withdrawal following root 0's crash at 7 s. When the relay selects
root 3 at 11.071 s, the child's 16 s parent
lifetime has yet to expire. Waiting for that entry to age out would waste the next six
seconds of application traffic.

At 11.197 s the child receives the relay's first post-crash DIO and
drops it as a parent in the old graph. With automatic selection it
chooses the new graph through the same relay at 12.114 s. Root 3 then
receives readings 0 through 23 in order. With `dodagId` pinned to root
0, the child still drops the old parent and root 3 receives none.

[RFC 6550 §8.2.2.1](https://www.rfc-editor.org/rfc/rfc6550.html#section-8.2.2.1)
requires the parent set to share a graph version, including the graph
identifier. [Section 8.2.2.7](https://www.rfc-editor.org/rfc/rfc6550.html#section-8.2.2.7)
recommends staying with the original graph through another parent if
possible and permits following a departing parent. This topology has no
surviving parent in the original graph. The 6 s maintenance interval
and the pinning policy are local settings.

### Concurrent instances

`ConcurrentInstances` uses the same topology with two instances on each
node. Instance 0 leads to node 0 and instance 1 to node 3. Data uses the
instance associated with its root destination; incoming RPL Packet
Information identifies the instance at each relay. Concurrent instances use
distinct instance IDs and root destinations. `ConcurrentDownward` adds
storing-mode downward routes to the same topology. Every node sets
`ipv6.rplDownwardOwner` to the instance responsible for advertising its own
address, so a destination has one owner even though routers participate in
both instances. The two roots send to targets across an intermediate router
whose own address belongs to the other instance. Conflicting target claims
are rejected because the IPv6 routing table has no selector for choosing
between overlapping instance-specific routes. This bounded profile does not
support concurrent multicast or proxy leaf registrations, and it does not
provide traffic-class selection between multiple routes to the same target.

`MulticastTree` configures mode 3 and the same realm-local group on all
routers. A listener advertises the group to its preferred parent with a DAO;
intermediate routers retain a separate expiring branch for each child and
advertise the aggregated interest upstream. The source sends UDP from node 0
to the listener at node 3. Each router copies the packet to interested child
branches and, for traffic sourced below the root, to its preferred parent;
the ingress branch is excluded. This follows the tree construction described
in [RFC 6550 §12](https://www.rfc-editor.org/rfc/rfc6550.html#section-12),
within a bounded profile: one configured group, one preferred parent, no
external multicast forwarding and no alternate-parent retry. Membership is
sampled at the maintenance interval, so joins and leaves take effect after
that delay. Set the same `rpl.multicastGroup` on every router and join it on
listeners; only realm-local `ff03::/16` groups are accepted.

`MulticastFlood` sends UDP from node 3 to a realm-local multicast group
joined by node 0. Relays forward once per source and MPL sequence number,
regardless of group membership; only subscribers deliver locally. Set the
same `ipv6.ipv6.rplMplGroup` on every participating router, and choose a
realm-local `ff03::/16` group. This opt-in profile uses the MPL option with
an implicit IPv6 source seed and one transmission per relay. It has a
256-entry duplicate cache with 60-second retention, so a source must not
wrap its eight-bit sequence while a previous value remains cached. It is
a bounded flood using the option format in [RFC 7731 §6.1](https://www.rfc-editor.org/rfc/rfc7731.html#section-6.1),
not RPL's multicast DAO tree or a full MPL implementation. It does not
prune branches without listeners or implement MPL's Trickle retransmissions
and seed sequence window.

## How a request reaches the sensor

The chain places the same four routers 10 m apart. The only radio path is
0–1–2–3. In `Chain`, mode 0, RPL installs a host route toward the root at
each non-root node. No node sends a Destination Advertisement Object (DAO).
The sender inserts RPL Packet Information (RPI) after transport checksum
calculation. The first RPI carries sender rank zero. Each forwarding
router writes its integral graph rank. An inconsistent direction sets the
Rank-Error bit. A second inconsistency on that same packet causes a drop.

```mermaid
sequenceDiagram
    participant G as Gateway 0
    participant A as Relay 1
    participant B as Relay 2
    participant S as Sensor 3
    alt Storing mode 2
        S->>B: Link-local DAO for S
        B->>A: New DAO for S
        A->>G: New DAO for S
        G->>A: GET for S
        A->>B: Look up S
        B->>S: Look up S
    else Non-storing mode 1
        S->>G: Routed DAO naming B as parent
        G->>A: GET with a source route through B to S
        A->>B: Advance the route
        B->>S: Advance the final segment
    end
    S->>B: CoAP response
    B->>A: Follow preferred parent
    A->>G: Follow preferred parent
```

The diagram omits acknowledgements and DAOs for the relays' own
addresses. Those advertisements matter. In mode 1 the root refuses an
incomplete or cyclic parent chain. The example uses a common global /64
and the same interface identifier as the link-local address on each router.
This maps identities without consulting the radio topology.

| Configuration | What to inspect |
| --- | --- |
| `Storing` | The gateway and relays learn 3, 2 and 1 downward targets respectively. |
| `StoringRepair` | Repeat the GETs on the diamond while S changes parent. Follow the gateway's route to S as the next hop changes from A to B. |
| `NonStoring` | The gateway learns 3 targets and the relays learn none. Watch `RH3 segmentsLeft` on each hop. |
| `CompactRh3` | Omit 15 leading octets of intermediate addresses and 8 of the final address in Routing Header Type 3 (RH3). The vector needs padding. |
| `Compressed` | Propagate the compression flag and option type 0x23 in the graph configuration. Watch `6LoRH decoded hops` decrease from 2 to 1 to 0. |
| `FragmentedChain`, `CompressedChain` | Send 192-byte readings with hop-by-hop reassembly. Only the latter uses 6LoRH, retaining RPI type 0x63. |

Each read configuration above issues four CoAP GETs for `/sensors/temp`.
Check `requestCompleted:sum` at node 0 and `requestHandled:sum` at node 3.
They were both 4 in the seed-0 debug runs. Packet counts can be higher
when a confirmable request is retried. In `StoringRepair` the sensor
changed parent at 7.037 s and the gateway replaced its route to S at
7.068 s. This run exercises a new DAO through B. It does not isolate a
returned forwarding error or prove that A received a No-Path withdrawal.

### Check the transport checksum

The first hop of a source route can differ from the UDP destination.
To see this in the packet bytes, add these arguments to the command
above for `NonStoring`, `Storing` or `Compressed`.

```bash
'--*.node[*].numPcapRecorders=1' \
'--*.node[*].pcapRecorder[*].sendingSignalNames="datagramAccepted"' \
'--*.node[*].pcapRecorder[*].receivingSignalNames=""' \
'--*.node[*].pcapRecorder[*].dumpProtocols="ipv6"' \
'--*.node[*].pcapRecorder[*].fileFormat="pcap"'
```

These captures show IPv6 at the adaptation layer before compression.
In the first `NonStoring` GET at 3 s, the destination in the IPv6
header ends in `6602`. Two segments remain and the final address in
the Type 3 routing header ends in `6604`. Use that final address in
the UDP pseudo-header. The checksum is `0xa47e`, the same as for the
first GET in `Storing`, where the destination already ends in `6604`.

In release run 0, recomputing checksums from the four nodes' captured
datagrams gave valid results for 200 ICMPv6 and 28 UDP records in
`NonStoring`, 194 and 24 in `Storing`, and 200 and 24 in `Compressed`.
These are per-hop counts. In `NonStoring` the root repeats the last GET
with message ID `0x52fe` at 11.882 s. The first reply at 9.031 s
appears only in the sensor's outgoing capture.

### Follow the counters through wrap

RPL counters start in the range 128–255 and cycle through 0–127 after
the first wrap. For a graph repair at the second boundary, add
`'--*.node[0].ipv6.rpl.initialVersion=127'` to `VersionRepair`.
All four nodes logged `RPL version 127 -> 0` by 7.243 s with seed 0.
The numerical gap exceeds the comparison window of 16. The model
recognizes the observed increment under [RFC 6550 §7.2, rule 4](https://www.rfc-editor.org/rfc/rfc6550.html#section-7.2).
If a value is skipped across that boundary the model retains the
incumbent for an incomparable pair.

To run through both counter wraps before sending the GETs, add these
options to `Storing` or `NonStoring` in the command above.

```bash
--sim-time-limit=155s '--*.node[*].ipv6.rpl.lifetime=3' '--*.node[0].app[0].startTime=148s'
```

In the seed-0 storing run, sensor 3 logged `sequence=0 path=126` at
142.138 s and `sequence=2 path=0` at 144.138 s. The first number pairs
the DAO with its acknowledgement. The second tracks freshness of the
route to the sensor. In both modes the gateway retained three targets
at the end and all four reads completed.

### Which hop failed?

Run `SourceRouteError` with the command above and search the event log for
`Received source route error`. Compared with `NonStoring`,
[one binding is missing](missing-hop.xml). Relay 1 cannot resolve relay 2
as an on-link next hop. The reverse binding remains, so the root still
learns all three targets from their upward advertisements.

Relay 1 advances RH3, drops the datagram and returns ICMPv6 Destination
Unreachable, code 7. The quoted IPv6 destination ends in `6603` (relay 2).
For a GET, `segmentsLeft=1` means the sensor remains in the route.
This follows [RFC 6550 §11.2.2.3](https://www.rfc-editor.org/rfc/rfc6550.html#section-11.2.2.3)
and [RFC 6554 §4.2](https://www.rfc-editor.org/rfc/rfc6554.html#section-4.2).
The model shares a budget of four errors per RPL instance in a rolling
second across all three route diagnostics, a local choice for [ICMPv6 rate limiting](https://www.rfc-editor.org/rfc/rfc4443.html#section-2.4).
The failure occurs before transmission. Radio ACK loss after a successful
address lookup does not trigger this error.

In the 14-second seed-0 run, the root received 20 errors. Only three
quoted UDP (`protocol=17`), as recorded by `UDP source route errors received`.
The other 17 quoted ICMPv6 control packets. CoAP allowed one outstanding
confirmable request, so the first GET and its two retries account for
all three UDP transmissions. None of the four requests completed.
Search for `type=1 code=7` and `UDP error indication received` to follow
each report to the CoAP client. To identify the socket, the root
recovers the original destination ending in `6604` from RH3
([RFC 4443 §3.1](https://www.rfc-editor.org/rfc/rfc4443.html#section-3.1)).

### What if the source route itself is wrong?

The [relay fixture](../../tests/reports/black-box/68/README.md) supplies
a compact type 3 routing header (RH3) with three entries. A Segments
Left value of four cannot select a next hop. The relay rejects the packet
and sends an eligible source ICMPv6 Parameter Problem, code 0. Its pointer
is 51 because the count follows the 40-byte IPv6 header, the eight-byte
RPL hop-by-hop header and three bytes of RH3.

The relay also checks which addresses belong to its own interfaces. Two
local addresses separated by a nonlocal one require a discard, even if
the local addresses differ. The diagnostic is recommended in this case.
MIoT points to the first transmitted byte of the second local entry.
For a transit packet with Hop Limit zero or one, the relay instead reports
Time Exceeded, code 0. Both diagnostics quote the original packet. The
code 7 case above quotes the packet after consuming the failed segment.

### Where does fragmentation begin?

For the same chain, vary the UDP payload and inspect `fragmentSent:count`
on each node's `wlan[0].lowpan`. To observe just the first reading, add
`--sim-time-limit=3.24s '--*.node[3].app[0].messageLength=61B'` to
a `Chain` or `CompressedChain` run. A zero count means the reading fit
in one radio frame. A count of two means it needed two fragments.

| First payload that needed two fragments, seed 0 | Sensor | Relay 2 | Relay 1 |
| --- | ---: | ---: | ---: |
| `Chain` | 58 B | 58 B | 58 B |
| `CompressedChain` | 62 B | 61 B | 61 B |

The compressed RPI elides the low octet of sender rank zero at the
source. Each relay needs that octet to carry its nonzero integral rank.
Consequently a 61-byte reading fits at the sensor and fragments at
both relays. The gateway received one reading in each of the 24 debug
runs over payloads of 48, 52, 54 through 62 and 64 bytes.
These thresholds depend on the addresses, ports and MAC framing here.

## Configure another network

Select `LowpanIpv6NetworkLayer`, set `ipv6.enableRpl = true`, enable
IPv6 forwarding on routers and set `ipv6.rpl.root = true` only at the
gateway. Configure the same mode, instance, objective, lifetime and
Trickle parameters on the participating routers. Provide a usable
link-local and global address at startup. The root advertises the
lifetime unit and the independent `useRpi23` and `use6LoRH` choices.
Use IPHC with hop-by-hop reassembly for 6LoRH.

The default minimum Trickle interval is 2⁷ ms. Three doublings cap it
at 1024 ms. A redundancy constant of zero disables suppression.
Routers probe lower-ranked neighbors with unicast solicitations. An
unanswered link is invalidated after four consecutive missing ACKs.
A subsequent ACK starts a new measurement window. Neighbors age out
after four seconds without an advertisement, checked at probe time.

The link estimate uses up to 16 actual unicast transmissions per
neighbor, including retries. Channel assessments and queue expiry
do not count as transmissions. For example, four attempts with three
ACKs cost 171 in units of 1/128 transmission. MRHOF adds that cost to
the parent's advertised rank and retains a usable current parent for
improvements below 192 units. An unmeasured link is ineligible.
OF0 starts unmeasured links at one transmission, then rounds
`3 × ETX − 2` to a step in 1 through 9. The increment is
`256 × rankFactor × step`, with zero stretch. Set
`*.node[1].ipv6.rpl.rankFactor = 2` to double the increment on every
link considered by that instance. With a parent at rank 256 and a unit
step, this changes the relay rank from 512 to 768.
[RFC 6552 §4.1](https://www.rfc-editor.org/rfc/rfc6552.html#section-4.1)
recommends configurability and limits the factor to 1 through 4.
It defaults to 1 and has no effect on MRHOF.

These are model choices for a single preferred parent. Watch the
`rank` vector, per-code counters, ICMPv6 control bytes and
`parentChanged` signal for each node. A send counter records a handoff
to ICMPv6, which can precede a radio failure.

The profile covers one interface per router, one selected root per instance,
a single /128 target per DAO, unicast UDP applications and
non-secure control traffic. It does not cover arbitrary RPL option
combinations, overlapping concurrent downward destinations, external Internet
traffic, arbitrary tunneling or full RFC interoperability. The
experiments demonstrate specific forwarding paths and failure schedules.
They do not establish scalability or mobile-network performance.
See the [implementation plan](../../doc/project/plans/rpl.md) for the
standards references and additional negative and boundary cases.

## Reach a leaf that does not run RPL

From this directory use `-f leaf.ini -c Leaf` with the command above.
Node 3 has RPL disabled. It asks node 2 to register its IPv6 address
and advertise a route on its behalf. The border router on node 0
also serves as the registration authority. For this single-interface
profile enable both `extendedRegistration` and `rplRegistration` on
the host and its adjacent router.

```mermaid
sequenceDiagram
    participant H as Leaf 3
    participant R as Router 2
    participant B as Root and border router 0
    H->>R: NS with EARO, T and R set
    R->>B: Validate address (EDAR)
    B-->>R: Return address status (EDAC)
    R->>B: Advertise target and lifetime (DAO via router 1)
    B-->>R: Return route status (DAO-ACK)
    R-->>H: NA with address status and reachability
    B->>H: CoAP GET over the learned route
    H-->>B: CoAP response
```

Look at both fields in the neighbor advertisement (NA). A successful
address registration can still leave the reachability bit R clear.
In `LeafNoRoute`, five minutes cannot fit in the 254 finite one-second
units available to the route. Registration succeeds but R is clear and
none of the four requests completes. In `Leaf` all four complete.
The root advertises proxy support and handles the two refreshes through
the RPL target option. In `LeafNoProxy` the router repeats the address
validation exchange itself. All four requests still complete. These
22-second runs cover one host at one attachment point. They do not
exercise a change of registrar.

## How long does the replacement root wait for data?

Run `python3 examples/rpl/recovery_study.py` from the MIoT root after
sourcing `setenv` and building release mode. Add `--fast` to read supported
indexed vector files directly when intermediate `samples.csv` files are not
needed. Unsupported files fall back to Scavetool and retain the CSV export.
The script runs
`RankedRootFailover` twice per seed for seeds 0 through 11. The only
parameter changed within a pair is node 1’s parent lifetime, either 2 s
or the default 4 s. The [saved measurements](recovery-pairs.csv) identify
all 24 runs. Each run has a fresh result directory.

Node 1 sends 32 bytes every 250 ms from 3 s through 19.75 s. All 68
transmission times and sizes must match this schedule in both runs.
Traffic is already addressed to node 4 before the crash at 7 s, although
node 1 initially belongs to node 0’s routing graph. Consequently, the first
arrival at node 4 measures the time to reach that destination after the
crash. It does not measure a gap between successful deliveries to the same
destination. No packets arrived at node 4 before 7 s in these runs.

| Parent lifetime | First finite rank after loss, simulation time | First receipt after 7 s, mean elapsed time | Receipts from 7 s to 20 s |
| --- | ---: | ---: | ---: |
| 2 s | 9.024–9.136 s | 2.2548 s | 43 in every run |
| 4 s | 11.024–11.136 s | 4.2550 s | 35 in every run |

The rank vector first reaches 65535 (infinite rank) between 7.035 and
7.149 s. The next finite rank occurs two seconds earlier with the shorter
lifetime in every pair. The first receipt advances by 2.0003 s on average
with a paired 95% Student t interval of 1.9996–2.0009 s. The difference
of eight receipts in each pair corresponds to eight 250 ms send intervals.
The interval describes seed variation under a fixed crash schedule and
geometry. It does not capture uncertainty about traffic, interference or
the risk of prematurely expiring a reachable parent on a lossy link.
