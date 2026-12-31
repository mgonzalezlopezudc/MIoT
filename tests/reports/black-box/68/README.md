# Review 68 · RPL rank and source routing

**Six RPL topics now have direct examples.** The [fixture](../../../protocol/rpl/RplRankAndSourceRoute.test)
passed all four runs in [debug and release](checks.csv). The [register](../../../STANDARDS.md)
has 606 entries with examples out of 630. The 24 earlier entries without
direct examples retain their original scope.

## What the relay sees

Three routers form a chain. The root has rank 256. At 3 s, the
relay and child have the following ranks in the four runs.

| Run | Relay factor | Relay rank | Child rank |
| ---: | ---: | ---: | ---: |
| 0 | 1 | 512 | 768 |
| 1 | 2 | 768 | 1,024 |
| 2 | 3 | 1,024 | 1,280 |
| 3 | 4 | 1,280 | 1,536 |

The increments fit Objective Function Zero (OF0) with a unit step, zero
stretch and a minimum increment of 256. RFC 6552 §4.1 recommends operator
control of the factor. The measurements leave the estimator and alternative
parent selection untested. Starting the child at 600 ms separates its
first advertisements from the relay's initial exchanges.

At 3 s the fixture also calls the relay's receive function nine times.
Each packet contains a type 3 routing header with three one-byte address
suffixes and five padding bytes. The fixture checks the entire routing
header, destination and next hop after every acceptance.

| Input | Routing decision and error observed at the relay's IPv6 input |
| --- | --- |
| Segments Left 3, 2 or 1 | Each selects a different slot. The relay substitutes its old destination in that slot and decrements the count. The latter two inputs contain one local alias and two adjacent local aliases, respectively. |
| Segments Left 4 | Rejected. Parameter Problem code 0 points to byte 51, the count. |
| Excessive count tagged as a link broadcast | Rejected. No additional error appears through 4 s. The last suffix differs from the unicast case. |
| Two different local aliases separated by the child's address | Rejected. Parameter Problem code 0 points to byte 58, the second local suffix. |
| Hop Limit 0, 1 or 2 on the same transit route | Zero and one each produce Time Exceeded code 0 and rejection. Two permits the swap. |

Under RFC 6554 §4.2 a separated pair requires discard and the diagnostic
is recommended. The loop pointer is a model choice. The adjacent pair
tests a receiver condition. RFC 6554 §3 forbids an originator from
specifying a path that visits a node twice.

The four replies must each quote their exact 72-byte input and carry
the relay and root addresses. The observer checks type, code and all
four pointer or unused bytes. It omits the checksum. These
[claims](claims.csv) stop at the relay. The fixture bypasses link
reception and does not check the subsequent IPv6 Hop Limit decrement.

## Return path and limits

In a separate debug trace the root's ICMPv6 module received four errors
per run. INET 4.8 read the quoted Hop-by-Hop header's protocol number
zero as the transport selector and discarded the indications. The
stimuli have no originating socket. Testing notification under RFC 4443
§§3.3–3.4 requires a real sender and an identifiable flow. The existing
Destination Unreachable code 7 path handles its UDP quote separately.

## Reproduction

The [input hashes](inputs.sha256) identify the local candidate based
on `d775d3abef34e94eaa7c0fb7fe39e677d46c8c3b`. The two independent
[reviews](reviews.csv) checked the fixture and the [six register
additions](requirements.csv) separately against the cited clauses.
Execution used OMNeT++ 6.5.0 and INET 4.8.0 at `d32fbda99f`.
With the corresponding MIoT libraries built, run from the project root.

```sh
MODE=debug tests/run-test tests/protocol/rpl/RplRankAndSourceRoute.test
MODE=release tests/run-test tests/protocol/rpl/RplRankAndSourceRoute.test
```

General runs 0 through 3 use seed set 0 and a four-second limit. Each
must print its completion marker exactly once. For the existing
[examples](../../../../examples/rpl/README.md), run 0 with seed set 0
and a 14-second limit completed four requests in each of `NonStoring`,
`CompactRh3` and `Compressed` in both builds. `SourceRouteError`
completed none, with 20 code 7 reports at the root including three
quoting UDP. Overriding the relay factor with 0 or 5 in `NonStoring`
failed during initialization with the expected range diagnostic in both builds.
