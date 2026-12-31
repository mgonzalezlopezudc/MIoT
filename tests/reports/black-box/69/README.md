# Review 69 · DTLS point formats and RPL Hop Limit

The DTLS 1.2 certificate server distinguishes an absent point-format list
from one that excludes uncompressed points. The RPL relay reports Hop
Limit exhaustion for unicast UDP and Echo Request inputs while suppressing
diagnostics for three other inputs. These observations add one [register
topic](requirements.csv) and a second example for the existing Hop Limit
topic. At this review, 607 of 631 topics had direct examples.

## DTLS 1.2

The [point-format fixture](../../../protocol/dtls/Rfc8422PointFormats.test)
starts from a client offering group 23 (secp256r1) and uncompressed format
0. A tap changes the first ClientHello. The server requires no cookie in
these runs, so the first offer reaches the negotiation decision.

| Run | Point formats received by the server | Observed result |
| --- | --- | --- |
| 0 | Only 1 | The server emits fatal alert 47. Its driver has recorded no acceptance or establishment when sampled. |
| 1 | 1 followed by 0 | The first ServerHello lists only 0. Both drivers report establishment. |
| 2 | Extension absent | The first ServerHello omits the extension. Both drivers report establishment. |

[Section 5.1.2](../../../../doc/project/evidence/standard/rfc/rfc8422/catalog.md#rfc8422-point-formats)
requires the alert in run 0 because the client offers a defined group and
omits zero from a transmitted list. Run 1 includes a deprecated format,
and the tap changes the message after the client generates it. Successful
completion in these simulations establishes no transcript integrity or
interoperability with an external peer.

The [error fixture](../../../protocol/dtls/Rfc8422PointFormatErrors.test)
keeps the extension size fixed. In runs 0 and 1 the list declares two
formats but carries one. The receiver of the edited ClientHello or
ServerHello emits fatal alert 50. In run 2 the client emits fatal alert
47 for a server list containing only 1. The specific client alert is a
model choice. The observation ends at the emitting module.

## RPL transit

The [relay fixture](../../../protocol/rpl/RplHopLimit.test) calls the
routing decision directly at 3 s. For an active type 3 route the relay
rejects unicast UDP at Hop Limits 0 and 1 and selects the next hop at 2.
A unicast Echo Request with Hop Limit 1 also elicits Time Exceeded.
The observer sees exactly three Type 3 Code 0 handoffs to IPv6 by 4 s,
each with a distinct 72-byte quote and the requested relay and root
addresses.

No additional error appears for Destination Unreachable, a synthetic
Redirect or a UDP packet tagged as a link-layer broadcast. The Redirect
tests classification by type. Its global source and Hop Limit 1 cannot
form a valid Neighbor Discovery Redirect. Neither this fixture nor the
[earlier relay fixture](../68/README.md) observes the subsequent Hop
Limit decrement or return delivery.

## Evidence and reproduction

The [input hashes](inputs.sha256) identify the local candidate based on
`212e6413`. The [reviews](reviews.csv) cover the three new fixtures and
the register. The [claims](claims.csv) distinguish standards examples
from regression observations. The [run records](checks.csv) identify
the fixture and log for each build mode. The full register digest covers
the 630 rows at that revision with the two rows in this report applied
by requirement ID. Later additions belong to subsequent reviews.

Use OMNeT++ 6.5.0 and INET 4.8.0 at `d32fbda99f`. From the project root
build each mode and run the fixtures with the corresponding library.

```bash
source setenv
for mode in debug release; do
    make MODE="$mode" -j2
    MODE="$mode" tests/run-test tests/protocol/rpl/{RplRankAndSourceRoute,RplHopLimit}.test \
        tests/protocol/dtls/Rfc8422Point{Formats,FormatErrors}.test
done
```

All use General and seed set 0. The relay fixtures have a four-second
limit with runs 0–3 for the rank fixture and run 0 for suppression.
Each DTLS fixture selects runs 0–2 with a six-second limit. The runner
checks each selected protocol verdict individually.
