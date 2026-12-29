# Review 58 · Observe and protocol boundaries

At revision `b4cb46206c2a4be30d28d692edf700a6a2a9e657`, [14 native
fixtures and two Python checks](checks.csv) passed in both release and debug
using OMNeT++ 6.5.0 and INET 4.8.0. These targeted runs extend [review
57](../57/README.md). Its full-suite results apply to the earlier inputs.

## What changed on the wire

The optional CoAP policy replaces an outstanding notification at a retry
when a newer representation is available. The peer observes a new message
ID and the original backoff schedule. A delayed ACK for the old ID leaves
the new exchange active. Separate regressions distinguish a delayed reset
within the same observation from a reset after the client registers again.
All three new native cases failed before their respective changes.

The proxy receives two uploads with the same tag and forwards different
tag sequences for each. When the six captured requests were replayed over
loopback, aiocoap 0.4.18 produced four Continue responses and reconstructed
the two original bodies of 178 and 173 bytes. The external responses did
not drive the simulation. See the [release output](release.txt), [debug
output](debug.txt) and [library hashes](libraries.sha256).

## How far the evidence goes

Six [independent reviews](reviews.csv) cover the five new test files and
the requirement register. Each reviewer examined the stimulus and observable
results before assessing the [claims](claims.csv). The register review
also checked the two new direct mappings against RFC 7641 and RFC 9175.

The [snapshot](requirements.csv) gives direct examples for 583 of 610
entries, up from 581. Of the remaining 27, twelve are excluded, ten are
unsupported, two cover implementation choices and three have partial evidence.

* BLE setup reaches the extended response timeout after a pending response.
  Expiry during reconfiguration still needs a separate case.
* HaLow stations follow page and group bounds in the modeled beacon.
  Its private encoding leaves the standard RAW Parameter Set unverified.
* RPL traces separate parent loss, new parent installation and the first
  recovered delivery. Receiving control traffic in both directions on one
  link leaves the policy for asymmetric links open.
