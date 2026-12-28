# Qualification 47 · 28 December 2026

**All 803 native fixtures passed in debug and release.** Independent
reviewers challenged 130 of 1,338 claims in the same revision. Of the 604
selected standards decisions, **540 retain an unchallenged example**.
All examples are challenged for 40 decisions. The other 24 lack a
direct example. These counts apply to the [selected register](../45/requirements.csv).
They cannot measure compliance with an entire standard.

[Browse the dashboard](https://mgonzalezlopezudc.github.io/MIoT/developers-guide/conformance.html)
or open the [tested revision](https://github.com/mgonzalezlopezudc/MIoT/tree/eed9b6b187d54c3cdead46f5d4d55e624860c1b1).
The [revision file](revision.txt) identifies the inputs. Later changes,
including the MQTT inventory correction in review 48, are outside this run.

## How to use the results

Start with a requirement in [coverage.csv](coverage.csv). Follow each
example ID to the [claim](claims.csv) and any [finding](findings.csv).
The [audit](audit.csv) gives the stimulus, observation and limit by file.
A challenge follows every direct link to that claim. Related examples
are leads only. A passing run can coexist with a weak observation.

For example, the indirect transmission check sends a second poll at
the same time in both loss cases. A timer that retransmits then could
produce the same observation. Delay the poll in one run and omit it in
another to distinguish those explanations. The finding identifies a
test limitation. It does not show which mechanism the model uses.

| Direct evidence | Decisions | Interpretation |
| --- | ---: | --- |
| Unflagged | 513 | Every linked example survived this review |
| Mixed | 27 | At least one example survived and at least one drew a challenge |
| All flagged | 40 | Recheck every direct example before relying on this result |
| None | 24 | Twelve outside the profile, ten unsupported and two internal implementation questions |

| Catalog | Decisions | Unflagged | Mixed | All flagged | None |
| --- | ---: | ---: | ---: | ---: | ---: |
| Bluetooth Core 5.4 | 14 | 14 | 0 | 0 | 0 |
| IEEE 802.15.4-2024 | 97 | 80 | 3 | 13 | 1 |
| LoRaWAN 1.0.4 | 11 | 10 | 0 | 1 | 0 |
| LwM2M 1.2.2 | 7 | 6 | 0 | 1 | 0 |
| MQTT-SN 1.2 | 21 | 17 | 4 | 0 | 0 |
| MQTT 3.1.1 | 139 | 125 | 0 | 4 | 10 |
| MQTT 5.0 | 38 | 38 | 0 | 0 | 0 |
| RFC 4944 | 20 | 18 | 1 | 0 | 1 |
| RFC 5246 | 1 | 1 | 0 | 0 | 0 |
| RFC 6282 | 26 | 19 | 5 | 1 | 1 |
| RFC 6347 | 3 | 3 | 0 | 0 | 0 |
| RFC 6520 | 1 | 1 | 0 | 0 | 0 |
| RFC 6690 | 3 | 3 | 0 | 0 | 0 |
| RFC 6775 | 22 | 15 | 0 | 6 | 1 |
| RFC 7252 | 26 | 18 | 3 | 5 | 0 |
| RFC 7641 | 7 | 5 | 1 | 1 | 0 |
| RFC 7959 | 7 | 4 | 1 | 2 | 0 |
| RFC 8025 | 7 | 7 | 0 | 0 | 0 |
| RFC 8066 | 7 | 4 | 0 | 0 | 3 |
| RFC 8200 | 33 | 28 | 0 | 4 | 1 |
| RFC 8446 | 11 | 9 | 2 | 0 | 0 |
| RFC 8505 | 19 | 17 | 0 | 0 | 2 |
| RFC 8899 | 2 | 2 | 0 | 0 | 0 |
| RFC 8930 | 9 | 5 | 0 | 1 | 3 |
| RFC 8931 | 18 | 17 | 0 | 0 | 1 |
| RFC 9147 | 17 | 10 | 7 | 0 | 0 |
| RFC 9175 | 2 | 2 | 0 | 0 | 0 |
| RPL | 16 | 16 | 0 | 0 | 0 |
| 6TiSCH | 13 | 12 | 0 | 1 | 0 |
| TSCH | 7 | 7 | 0 | 0 | 0 |

## What changed since qualification 36

The [earlier review](../36/README.md) raised 165 challenges. The
[resolution table](../44/resolution.csv) records a follow-up for each.
The [comparison](comparison.csv) pairs each original concern with the
revised evidence and any new finding on that ID. Of those 165 IDs, 149
had no new challenge. Reviewers raised concerns on 16 again and on 114
additional IDs. Changing the fixtures and reviewer assignments makes
the totals unsuitable as a rate of model improvement.

For example, the earlier review of `gk-I-realignment` questioned the
length of the coordinator command. The new review questions a different
observation. A data transmission could fill the slot intended to
demonstrate beacon timing. Match the timestamp and frame identity in
the same observation. For `mqtt-092`, the added guard checks the short
PINGRESP encoding. A valid extended encoding could still escape it.

## Priorities for the 120 affected files

| Priority | Claims | Reason to revisit |
| --- | ---: | --- |
| P1 | 33 | At least one linked decision lacks an unchallenged example |
| P2 | 18 | All affected decisions retain another unchallenged example |
| P3 | 10 | A standards claim has no direct register link |
| P4 | 69 | A regression check or description is disputed |

Start with the 28 files at P1. Three kinds of correction recur.

* Correlate observations. For `gk-H-disconnect`, observe the connection
  until shutdown and then match both DISCONNECT and closure on that connection.
* Admit permitted alternatives. For `radio-064`, an unmatched
  non-confirmable CoAP response may be silently rejected. Requiring a
  Reset makes a local choice look mandatory.
* Test the asserted boundary. For `gk-J-withdraw`, follow a context-table
  expiry with packets that would depend on the expired context. A getter
  cannot establish what the compressor or decompressor will do.

Each correction needs a [fresh per-file review](../../../quality/README.md).
The [standards index](../../../../doc/project/evidence/conformance/README.md)
helps locate the relevant edition and surrounding conditions. Its clause
matches confer no credit.

## Review method

Forty-two fresh Sol Medium reviewers (`gpt-6.2-sol`) received disjoint
batches at the same revision. Reviewers first derived observations and
limits from the test inputs, their test-side dependencies and original
standards. They then compared every claim with those notes. The review
excluded model source and earlier verdicts. The register batch checked
identifier preservation and direct evidence fingerprints.

All 923 paths, including the 374 files in the review 32 baseline cohort,
appear exactly once. The audit records raw file hashes and combined
source and claim fingerprints. Every claim ID belongs to one file.
The suite review gives no per-file approval for future changes.

## Execution evidence

OMNeT++ 6.5.0 (build `261029-ccd51e11a4`) and INET 4.8.0
(`d32fbda99f`, OSG enabled) ran the [native suite](native.csv).
Every invocation returned success and reported one passing fixture
with zero failures, errors, expected failures or skips. One fixture
can select multiple simulations.

| Suite | Debug | Release |
| --- | ---: | ---: |
| Module | 135 | 135 |
| Protocol | 584 | 584 |
| Serializer | 2 | 2 |
| Unit | 82 | 82 |
| Total | 803 | 803 |

The [scenario and control results](scenarios.csv) overlap. For example,
the managed PAN appears in the example runs and a separate scalar check.

* Each build passed 20 example cases, five protocol groups, four BLE
  groups, 55 LoRaWAN cases and three uplink checks. The LoRaWAN showcase
  check covers six runs. All 16 DTLS scenarios passed in each build
  with native and serialized records.
* Twelve showcase configurations completed 14 runs per build. This
  checks normal termination. The release gallery also matched all 26
  replay traces. Both managed PAN cases passed their scalar checks.
* All four generated captures matched their originals. Scapy decoded
  both MAC vectors. The reference generators reproduced the [nine
  packet digests](../34/packets.sha256). The [peer inventory](peers.csv)
  separates ten offline comparisons from three [loopback checks](../46/README.md)
  with Mosquitto, Paho, aiocoap and OpenSSL. Python owns the live sockets.
  These exchanges exercise codecs and stop short of session or security
  interoperability.
* Release checks detected seven corrupt application results and a wrong
  assertion. All seven [temporary probe faults](../../../runner/check_mutations.py)
  and all seven [production faults](../../../runner/check_model_mutations.py)
  triggered their expected failures. See [review 38](../38/README.md) for
  the isolated builds and fault locations. These are selected controls.
