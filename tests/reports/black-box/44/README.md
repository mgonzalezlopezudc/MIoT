# Review 44 · Remaining regression findings

These [19 corrections](dispositions.csv) complete the follow-up to
[qualification 36](../36/README.md). All [19 fixtures](native.csv) passed
in debug and release. The [claims](claims.csv) and [reviews](reviews.csv)
describe the final checks. Six [register](requirements.csv) entries
reference files whose fingerprints changed. Their direct claim IDs remain
the same. The Block1 case also checks the size the server offered
in its Continue response. RFC 7959 §2.5 recommends using the smaller size.
Section 3.2, Figure 9 explains why changing size requires a corresponding
change in the block number. The second PUT carries block number 2 at
32 bytes, so it starts at byte 64.

## What changed

* The MQTT restart test distinguishes a publisher connecting after a
  restart from one sending at the instant it stops. Two MQTT-SN probes
  check IPv6 addressing on the PUBLISH packets that carry the binary
  payloads. An IPv6 CONNACK alone cannot establish that data path.
* The gateway rediscovery case checks for a search and an advertisement
  before reconnecting. It uses one gateway, so it leaves selection
  between competing gateways open.
* CoAP checks distinguish two observers, a cached response, the request
  for a later block and a request that starts a new representation.
  The protected cache check extends the observation past the call that
  returns the cached value.
* IEEE 802.15.4 timing checks compare the transmitted packets with the
  reserved intervals, beacon reception and deadline boundaries.
  Observing the beacon at the receiver cannot establish how the device
  processed it.

## Following an original finding

The [resolution table](resolution.csv) has one row per original finding.
Look up the claim ID in the indicated report's `claims.csv` and the file
in its `reviews.csv`. The digest covers that source and all its claims
at the time of the correction. Review 37 covers the 18 highest-priority
findings. Reviews 39 through 44 cover the other 147. Review 38 records
the separate production mutation experiment.

A resolution can add a missing observation or narrow the claim to the
observable behavior. For example, an ACK seen after a second copy arrives
does not identify the copy that caused the ACK. The original measurements
and challenges remain in review 36. This table tracks corrections and
makes no new suite-wide measurement.

To repeat these 19 runs, build both modes and source `setenv`. For each
path in `native.csv`, run `MODE=debug tests/run-test path` and
`MODE=release tests/run-test path`. Run `make check-python` to validate
the inventory and register.
