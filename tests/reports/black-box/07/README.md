# IEEE 802.15.4 and 6LoWPAN checks · 26 December 2026

**All 15 revised fixtures passed in debug and release.** They now distinguish
cases that previously produced the same totals. For example, two copies
of a single reassembled packet could satisfy the old two-packet check.
The [new fragment test](../../../module/LowpanPeerReceive.test) requires
one exact datagram for each tag, including a distinct final fragment.

The [15 independent reviews](reviews.csv) cover the final sources and
[27 claims](evidence.csv). Eighteen claims check standards requirements
and nine check local behavior. The previous versions had 13 weak claims.
Each reviewer derived the behavior from one fixture, its test helpers
and the relevant specifications before checking the claims. The
[run results](affected.csv) record execution separately.

## Finding a standards example

Search the [matrix](requirements.csv) by topic. The examples column
gives claim IDs. Look up revised IDs in [this review](evidence.csv)
and unchanged IDs in [review 03](../03/evidence.csv). A related test
provides a lead. An example demonstrates a particular case within a
catalog entry. Neither the catalog nor a passing test certifies a protocol.

| Catalog | Examples in review 03 | Examples now | Related only | Unlinked | Total |
| --- | ---: | ---: | ---: | ---: | ---: |
| IEEE 802.15.4-2024 | 22 | 34 | 38 | 25 | 97 |
| [RFC 4944](https://www.rfc-editor.org/rfc/rfc4944) | 13 | 13 | 4 | 3 | 20 |
| [RFC 6282](https://www.rfc-editor.org/rfc/rfc6282) | 14 | 17 | 2 | 7 | 26 |
| [RFC 8200](https://www.rfc-editor.org/rfc/rfc8200) | 2 | 2 | 6 | 24 | 32 |

The four catalogs retain the scope and identifiers of review 03.
Two additional checks cover Ethernet duplicate address detection
([RFC 4862 §5.4.2](https://www.rfc-editor.org/rfc/rfc4862#section-5.4.2))
and malformed neighbor discovery messages
([RFC 6775 §8.2.1](https://www.rfc-editor.org/rfc/rfc6775#section-8.2.1)
and [RFC 4861 §7.1.1](https://www.rfc-editor.org/rfc/rfc4861#section-7.1.1)).
Their exact rules fall outside these matrix rows.

## What the tests distinguish

- **Frame bytes.** The [unslotted transfer](../../../protocol/ieee802154/Ieee802154UnslottedAccess.test)
  compares all 27 octets at both MAC boundaries before using the decoder.
  With LegacyTx set, the control bytes `41 dc` select version 1 with
  two extended addresses, a present sequence number and no information
  elements. The frame carries one PAN ID and ends in FCS bytes `1b 15`
  (IEEE 802.15.4-2024 §§7.2.2, 7.2.11 and 8.3.4).
  The [codec matrix](../../../unit/Ieee802154FrameWire_1.test) also checks
  single addresses and unequal PANs with a supplied compression bit.
  Its addressless DATA cases exercise the codec only.
- **Retries and broadcasts.** The [slotted test](../../../protocol/ieee802154/Ieee802154SlottedRetry.test)
  uses actual beacon transmissions to bound each contention access period.
  Each exchange must leave room for a 640 µs interframe space after ACK
  transmission. It does not measure ACK arrival or prove that deferral
  was necessary. The [broadcast fixture](../../../protocol/ieee802154/Ieee802154Broadcast.test)
  checks advertised data, acknowledgment requests and the three ordered
  payloads. A successful beacon alone does not establish delivery.
- **Native and compatibility links.** The [native UDP fixture](../../../module/LowpanNativeUdp.test)
  checks short destination `ffff` and PAN `1234` on multicast frames.
  The compatibility fixtures observe a queue request and a separate
  INET alias. The [UDP codec vectors](../../../unit/LowpanUdpNhc.test)
  cover all four port encodings. The codec receives the length as an
  argument, so lower-layer length inference remains a related topic.
- **Individual outcomes.** Each [native input](../../../module/LowpanNativeReceive.test)
  and [neighbor discovery message](../../../protocol/6lowpan/LowpanNdWireValidation.test)
  needs its own outcome. The latter compares only the IPv6 payload,
  excluding Ethernet padding. The retry fixtures require observed
  ACK substitutions at the sending MAC and an outcome per attempt.
  The [two-flow route](../../../module/LowpanNativeTwoFlows.test) checks
  each port pair at each hop and each sink separately.

## Run results

The input revision was `f6f5d5fd3dd117c46e695d801360ad6d4e267ffa` with
the [listed fixture revisions](affected.csv), OMNeT++ 6.5.0 and INET
4.8.0. The source hashes identify the exact tested bytes. Review
fingerprints also cover the claims. The focused run exercised 57 cases
per build, including 28 broadcast cases and six slotted cases. The
[earlier full debug run](../05/README.md#run-results) predates these changes.

After [building both modes](../../../../README.md#build-on-linux), run
from the repository root.

```bash
for mode in debug release; do
    tail -n +2 tests/reports/black-box/07/affected.csv | cut -d, -f1 | MODE="$mode" xargs -n1 tests/run-test
done
```

## Negative controls

Each temporary release fixture changed one stimulus, observation or
expected value. All 15 failed at the intended check. These controls
demonstrate that the comparisons execute in release. They do not measure
how often model defects would be detected.

| Fixture | Change rejected |
| --- | --- |
| Ieee802154Broadcast | Shift the expected payload number by one. |
| Ieee802154SlottedRetry | Move the recorded ACK end 16 ms later. |
| Ieee802154UnslottedAccess | Expect payload ending in `ee` with its corresponding FCS `92 04`. |
| Ieee802154FrameWire_1 | Reverse the two expected source PAN octets. |
| LowpanNativeReceive | Damage the repeated frame’s FCS. |
| LowpanNativeRetry | Substitute a sequence number two steps ahead instead of one. |
| LowpanNativeRetryExhaustion | Omit the substitution signal while still injecting the replacement. |
| LowpanNativeUdp | Expect the unicast address on a multicast radio packet. |
| LowpanUdpNhc, module | Expect the unicast address on a multicast queue request. |
| LowpanUncompressedUdp | Expect the unicast INET alias for multicast. |
| LowpanUdpNhc, unit | Exchange the expected compressed port nibbles. |
| LowpanNativeTwoFlows | Count both destination completions under one source port. |
| LowpanPeerReceive | Keep both tags but send the original payload twice. |
| LowpanMixedNeighbourDiscovery | Attribute both start events to one node. |
| LowpanNdWireValidation | Swap the expected drop layers for inputs 2 and 6. |
