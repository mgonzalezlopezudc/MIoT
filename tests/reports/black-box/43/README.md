# Review 43 · DTLS regression evidence

All [45 fixtures](native.csv) passed in debug and release. This follow-up
addresses 45 priority-four [findings](dispositions.csv) from [review
36](../36/README.md). See the [complete claims](claims.csv) and
[reviews](reviews.csv) for the observation windows and limits.

## What a successful reconnect shows

Seeing a full handshake after a restart says little about ticket reuse
unless the client actually offered a ticket. The server restart probes
now compare the incoming identifier with the bytes of the ticket observed
on the preceding opening. The applications report no resumption. These
observations alone cannot establish why the server declined.

A separate DTLS 1.2 control first reconnects with the original session ID
and an empty ticket extension. It must resume. With the same ID and a
one-byte invalid ticket, the next exchange must complete without resuming.
The expiry control compares a live offer at 50 ms with a retry after 1.1 s.
In the latter case the client omits the expired ID, so the server never
has to decide whether to accept it.

## Correlating events

* A delayed response must reach the server from the candidate port with
  a lower record number than the intervening data. The test translates
  the opening handshake and uses the client's actual port after migration.
  A delayed packet bypasses later translation rules.
* After a late record arrives on the previous path, a return marker
  checks the server's actual destination. A path-change callback alone
  could miss a silent reversion.
* With the first heartbeat reply dropped, the next request must have a
  different nonempty payload. The reply must echo it before the matched
  success signal. The final guard ends at the simulation limit if that
  comes first.
* The empty KeyUpdate fragment must receive no matching acknowledgement.
  The intact retry must reach the receiver with a distinct record number
  and receive a matching acknowledgement.
* The queue probes check application handoff during the wait and order
  the refusal callbacks around separate sends. Where the application
  API does not expose a request ID, the distinction is temporal.

## Limits

Aggregate service samples cannot identify individual jobs. A failed
connection does not reveal the number of half-open sessions. Observing
an ICMP error at a router leaves the quoted packet and its arrival at
the client unchecked. These cases retain narrower local regression
claims. No new standards decision depends on them.

The comparison revision is `b0a5cf0`. After building both modes and
sourcing `setenv`, run each listed file with `MODE=debug tests/run-test path`
and `MODE=release tests/run-test path`, then run `make check-python`.
