# Qualification 36 · 27 December 2026

**All 793 native fixtures passed in debug and release.** Independent
reviewers challenged 165 of the 1,319 claims about what the tests show.
Of 597 selected standards decisions, **546 have at least one direct
example without a review flag**. The others have either challenged examples
only (26) or no example (25). These numbers describe the selected
[register](../35/requirements.csv). They cannot measure compliance with an
entire standard.

[Browse the dashboard](https://mgonzalezlopezudc.github.io/MIoT/developers-guide/conformance.html)
or use the tables below. The [tested revision](revision.txt) is
[3c65689](https://github.com/mgonzalezlopezudc/MIoT/tree/3c65689e9af8d6fd3b5ed21e855dbb75867576a8).
The report and dashboard were added after the runs.

## What the tests show

Use [coverage.csv](coverage.csv) to locate a requirement, then follow
its IDs to the [claims](claims.csv) and [findings](findings.csv). A
claim can support several decisions. A challenge follows every direct
link conservatively, even when only part of the claim is disputed.
Related examples do not count as direct evidence.

| Direct evidence | Decisions | Interpretation |
| --- | ---: | --- |
| Unflagged | 520 | No linked examples drew a challenge |
| Mixed | 26 | At least one example remains unchallenged |
| All flagged | 26 | Reassess before relying on this result |
| None | 25 | Ten unsupported, twelve outside scope, two implementation leads and one unresolved distinction |

| Catalog | Decisions | Unflagged | Mixed | All flagged | None |
| --- | ---: | ---: | ---: | ---: | ---: |
| Bluetooth Core 5.4 | 14 | 14 | 0 | 0 | 0 |
| IEEE 802.15.4-2024 | 97 | 83 | 4 | 9 | 1 |
| LoRaWAN 1.0.4 | 11 | 11 | 0 | 0 | 0 |
| LwM2M 1.2.2 | 6 | 6 | 0 | 0 | 0 |
| MQTT-SN 1.2 | 21 | 17 | 4 | 0 | 0 |
| MQTT 3.1.1 | 139 | 125 | 0 | 4 | 10 |
| MQTT 5.0 | 33 | 33 | 0 | 0 | 0 |
| RFC 4944 | 20 | 16 | 2 | 1 | 1 |
| RFC 5246 | 1 | 0 | 0 | 1 | 0 |
| RFC 6282 | 26 | 16 | 4 | 5 | 1 |
| RFC 6347 | 3 | 3 | 0 | 0 | 0 |
| RFC 6520 | 1 | 1 | 0 | 0 | 0 |
| RFC 6690 | 3 | 3 | 0 | 0 | 0 |
| RFC 6775 | 22 | 16 | 2 | 3 | 1 |
| RFC 7252 | 26 | 22 | 3 | 1 | 0 |
| RFC 7641 | 7 | 7 | 0 | 0 | 0 |
| RFC 7959 | 7 | 7 | 0 | 0 | 0 |
| RFC 8025 | 7 | 6 | 0 | 0 | 1 |
| RFC 8066 | 7 | 4 | 0 | 0 | 3 |
| RFC 8200 | 33 | 31 | 0 | 1 | 1 |
| RFC 8446 | 11 | 9 | 2 | 0 | 0 |
| RFC 8505 | 19 | 16 | 0 | 1 | 2 |
| RFC 8899 | 2 | 2 | 0 | 0 | 0 |
| RFC 8930 | 9 | 6 | 0 | 0 | 3 |
| RFC 8931 | 18 | 17 | 0 | 0 | 1 |
| RFC 9147 | 16 | 12 | 4 | 0 | 0 |
| RFC 9175 | 2 | 1 | 1 | 0 | 0 |
| RPL | 16 | 16 | 0 | 0 | 0 |
| 6TiSCH | 13 | 13 | 0 | 0 | 0 |
| TSCH | 7 | 7 | 0 | 0 | 0 |

The [standards index](../../../../doc/project/evidence/conformance/README.md)
covers 74 reference inputs. It records 139 MQTT 3.1.1 identifiers in the
register, 252 printed MQTT 5.0 identifiers in a separate inventory and
13,451 modal occurrences in the other 72 inputs. Multiple occurrences may
refer to the same duty. Tables can impose duties without a modal verb.
For each lead, check the exact role, trigger and exceptions against the
original edition. A shared section number alone earns no credit.

## Where to start with the findings

The [findings](findings.csv) are ordered by the impact on the published
evidence. The priority describes the need to recheck a claim. It says
nothing about the severity of a possible model defect.

| Priority | Claims | Reason to investigate |
| --- | ---: | --- |
| P1 | 18 | At least one linked decision has no unchallenged example |
| P2 | 20 | Other examples remain for each affected decision |
| P3 | 5 | A standards claim has no direct register link |
| P4 | 122 | A regression check or its description is disputed |

Start with the 14 files at P1. Three examples illustrate different
ways a passing run can mislead.

* **Stimulus.** [Ieee802154ReceiveSecurity](../../../protocol/ieee802154/Ieee802154ReceiveSecurity.test)
  requests an acknowledgment. [ReceiveCases.h](../../../protocol/ieee802154/fixtures/ReceiveCases.h)
  changes the destination for cases 15, 16 and 31 while retaining that bit.
  IEEE Std 802.15.4-2024 §6.6.3.1 calls for the bit to be clear for group
  and broadcast transmission. Test these destinations with the bit clear
  before using these observations to establish ordinary receiver acceptance.
* **Attribution.** [LowpanIphcReceiveMatrix](../../../module/LowpanIphcReceiveMatrix.test)
  expects identical output bytes for adjacent inputs with and without
  a context identifier extension. Losing one input and duplicating its
  neighbor can produce the expected sequence. Correlate each submission
  with its delivery or give adjacent packets distinguishable payloads.
* **Portability.** [Rfc6347ResumptionSessionId](../../../protocol/dtls/Rfc6347ResumptionSessionId.test)
  waits for separate arrivals. Check whether a peer combining records
  into one datagram would fail that expectation even if the handshake
  messages are correct. See [RFC 6347 §4.1.1](https://www.rfc-editor.org/rfc/rfc6347.html#section-4.1.1).

Some challenges concern outdated descriptions. In particular,
[review 30](../30/README.md) enabled probe assertions in release runs.
A claim that still says a comparison requires debug can understate what
the runner checks. Retain the finding until the claim and source have
been reconciled. A change to either requires a fresh review under the
[per-file workflow](../../../quality/README.md#review-a-change).

## How the independent review was conducted

The [audit](audit.csv) covers all 910 files in the inventory, including
helpers, verification scripts and the register. It gives the file hash,
combined source and claim fingerprint, review assignment, observation,
limit and challenged claim IDs. There are 613 claims classified as
supported and 706 as regression in the frozen inventory. Reviewers flagged
43 supported claims and 122 regressions across 160 files. The audit
preserves the original classifications so that readers can compare
each finding with the original claim.

* Reviewers derived the stimuli, active settings, observations and failure
  conditions from test sources and permitted helpers before comparing
  claims. They could consult the applicable specifications. The model
  source and earlier verdicts were withheld. The static review and the
  execution results are independent lines of evidence.
* The 38 batch assignments used Sol Medium on sources pinned to
  [287a498](https://github.com/mgonzalezlopezudc/MIoT/tree/287a49882e199c65a722681ba206932f395623ae).
  The final inventory uses 884 unchanged files from these batches.
  Three helpers whose claims became visible too early were assigned
  again to a fresh reviewer. Only the second assessments count.
* The other 26 final files have individual reviews from
  [review 34](../34/reviews.csv) and [review 35](../35/reviews.csv),
  including the newer register assessment. Six used Terra High and
  twenty used Sol Medium. The [six resolved findings](resolved.csv)
  concern the original DTLS fixtures. Their replacements received
  individual review and were exercised in both builds.
* The audit includes all 374 files that relied on the original baseline
  at [review 32](../32/README.md). Eleven have since received individual
  reviews. The other 363 were included in the independent batches.
  The audit neither extends the baseline nor grants approval for edits.

## What ran

OMNeT++ 6.5.0 (build `261029-ccd51e11a4`) and INET 4.8.0
(`d32fbda99f`, OSG enabled) ran the [native suite](native.csv).
Every invocation returned success and reported exactly one passing
fixture with zero failures, errors, expected failures or skips. This
counts fixture invocations. A single fixture can exercise many runs.

| Suite | Debug | Release |
| --- | ---: | ---: |
| Module | 135 | 135 |
| Protocol | 584 | 584 |
| Serializer | 2 | 2 |
| Unit | 72 | 72 |
| Total | 793 | 793 |

[Scenarios and controls](scenarios.csv) record the other observations.
The groups overlap. For example, the managed PAN appears in the example
runs and has a separate scalar check.

* Each build passed 20 example cases, five protocol groups, four BLE
  groups, 55 LoRaWAN cases and three uplink checks. The six LoRaWAN
  field runs passed their verifier. All 16 DTLS scenarios passed with
  native records and again with serialized records in each build.
* In each build the managed PAN checker accepted twelve scalars from
  two runs. Four regenerated captures matched the stored bytes. Scapy
  independently decoded the two M1 captures with and without the FCS.
* Twelve showcase configurations across six protocols completed 14 runs
  per build. Poll and ReservedSlots have two runs each. These checks
  establish normal termination only. The release application gallery
  separately matched all 26 replay traces.
* The [reference generators](../../../interop/README.md) reproduced all
  [nine digests](../34/packets.sha256). The [ten comparisons](../34/peers.csv)
  cover selected fields. They establish neither live peer interoperability
  nor security properties.
* The release checks detected seven corrupt application results and
  rejected a deliberately wrong probe assertion. All seven scheduled
  [mutations](../../../runner/check_mutations.py) triggered their intended
  failures. No mutation survived. These faults challenge the observation
  paths in temporary probes. They do not measure production code coverage.

[Review 34](../34/README.md) records the IPv6 and 6P corrections,
the earlier red runs and the targeted release controls. [Review 35](../35/README.md)
records the MQTT 5 flag correction for both endpoints. The new review
flags require investigation before drawing further conclusions about
the models.
