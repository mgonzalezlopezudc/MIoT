# MIoT test status

[Review 74](reports/black-box/74/README.md) checks DTLS cookie retries,
fragmented negotiation, indexed MAC attribute writes and legacy HC1.
It records direct examples for 624 of 639 [registered topics](STANDARDS.md).
The [individual decisions](../doc/project/evidence/conformance/decisions.md)
describe the conditions under which each assessed result holds.

[Review 73](reports/black-box/73/README.md) checks MQTT 3.1.1 broker
failures, IPv6 fragmentation and 6LoWPAN registration and forwarding.
At that review, 621 of 638 [registered topics](STANDARDS.md) had direct
examples. The [individual decisions](../doc/project/evidence/conformance/decisions.md)
record the scope and limits of selected results.

[Review 72](reports/black-box/72/README.md) checks SCHC multicast
reception without feedback and a change of device address after
LoRaWAN activation. At that review, 614 of 638
[registered topics](STANDARDS.md) had direct examples.

[Review 71](reports/black-box/71/README.md) checks DTLS 1.2 initial signaling
and multicast DNS response IDs. At publication, 610 of 634
[registered topics](STANDARDS.md) had direct examples.

[Review 70](reports/black-box/70/README.md) checks the RFC 9011 device
identifier and a live UDP echo in both builds. At that review,
608 of 632 [registered topics](STANDARDS.md) had direct examples.

[Review 69](reports/black-box/69/README.md) checks DTLS 1.2 point formats
and RPL Hop Limit handling in both builds. At that review, 607 of 631
topics had direct examples.

[Review 68](reports/black-box/68/README.md) checks OF0 rank and compact
source routes at a relay in both builds.

[Review 67](reports/black-box/67/README.md) adds four RFC 9176 examples
from one resource directory fixture. Both builds passed.

[Review 66](reports/black-box/66/README.md) rechecks the remaining
35 findings from review 61. The [topic decisions](reports/black-box/66/topics.csv)
explain three new direct examples and the 24 remaining gaps.

[Review 65](reports/black-box/65/README.md) aligns the release fault
check with the sequence number of the second 6P request.

[Review 64](reports/black-box/64/README.md) revisits 6P concurrency,
MQTT-SN retries, MQTT disconnect roles and DTLS ordering.
[Review 63](reports/black-box/63/README.md) covers MQTT subscription order,
beacon and scan timing, and 6LoWPAN reception. [Review 62](reports/black-box/62/README.md)
records the BLE disconnect fix and CoAP follow-up. The last [full
qualification](reports/black-box/61/README.md) challenged 53 claims across
963 files. See the [assessment](../doc/project/evidence/conformance/campaigns/assessment-61/README.md)
for current decisions and remaining limits.

[Review 60](reports/black-box/60/README.md) follows large SCHC echoes,
Matter retries during a Thread parent change and six aiocoap replies.
The [reviewed claims](reports/black-box/60/claims.csv) also cover BLE
request timing and channel selection, RPL relay migration and HaLow
ACK timing. The [poll study](../examples/energy/calibration/thread-poll.md)
compares the simulated radio with published hardware measurements.

[Review 59](reports/black-box/59/README.md) traces RPL recovery over an
asymmetric radio link and distinguishes BLE reconfiguration responses by
identifier. Both topics retain partial coverage in the [register](reports/black-box/59/requirements.csv).

[Review 58](reports/black-box/58/README.md) adds two direct CoAP examples,
bringing the total to [583 of 610](reports/black-box/58/requirements.csv).
Its [targeted checks](reports/black-box/58/checks.csv) passed in both builds.

[Review 57](reports/black-box/57/README.md) follows up on the remaining
[68 findings](reports/black-box/57/resolution.csv) from qualification 55.
All [805 native fixtures](reports/black-box/57/native.csv) passed both
builds during integration. The [coverage register](reports/black-box/57/requirements.csv)
links 581 of 610 selected requirements to direct examples. The
[gap analysis](reports/black-box/57/gaps.csv) explains the remaining 29.

[Review 56](reports/black-box/56/README.md) revisits nine findings from
[qualification 55](reports/black-box/55/README.md), including the five
IDs also challenged in qualification 52. The [five revised native fixtures](reports/black-box/56/native.csv)
passed in both builds. The [follow-up controls](reports/black-box/56/checks.csv)
cover 44 Thread replays and 14 detected faults.

[Qualification 55](reports/black-box/55/README.md) covers revision
`997ad463`. All [805 native fixtures](reports/black-box/55/native.csv)
passed in both builds. Of 1,422 claims, [77 drew challenges](reports/black-box/55/findings.csv).
Among the 606 selected requirements, [558 have an unchallenged example](reports/black-box/55/coverage.csv),
23 have only challenged examples and 25 lack a direct example.
The two mutation jobs required the corrections in review 56.

[Review 54](reports/black-box/54/README.md) revisits the remaining
[43 findings](reports/black-box/54/resolution.csv) from qualification 52.
All [41 targeted native fixtures](reports/black-box/54/native.csv) passed
in debug and release, alongside [258 scenario runs](reports/black-box/54/scenarios.csv)
covering Thread, SCHC and energy.

[Review 53](reports/black-box/53/README.md) addresses all 16 priority-one
findings from qualification 52 and one additional GTS finding. The
[16 targeted fixtures](reports/black-box/53/native.csv) passed in both
builds. All [48 Thread runs](reports/black-box/53/scenarios.csv) passed,
including concurrent queues and expiry for two sleepy children.

[Qualification 52](reports/black-box/52/README.md) covers revision
`68a1675`. All [805 native fixtures](reports/black-box/52/native.csv)
passed in debug and release. Independent reviewers challenged
[60 of 1,403 claims](reports/black-box/52/findings.csv). Of the
606 selected requirements, [557 retain an unchallenged example](reports/black-box/52/coverage.csv),
24 have only challenged examples and 25 lack a direct example.

[Review 51](reports/black-box/51/README.md) follows up on all 97 lower-priority
findings from qualification 47. All [805 native fixtures](reports/black-box/51/native.csv)
passed locally in debug and release, and the 74 affected fixtures passed
again after revision. Independent reviewers checked 95 files, including
the register. The release control verified that test probe assertions
remain active in both builds.

[Review 50](reports/black-box/50/README.md) addresses the remaining 22
priority-one findings from qualification 47. All 19 targeted fixtures and
40 Thread runs passed. The [register](STANDARDS.md) has direct examples
for 581 of 606 decisions. The optional Observe transmission policy has
partial coverage.

[Review 49](reports/black-box/49/README.md) addresses 11 priority-one
IEEE 802.15.4 findings from qualification 47. Nine revised fixtures and
the Thread MLE control passed both builds. Eight Thread scenarios cover
sleepy-child polling and its controls in both radio representations.

[Review 48](reports/black-box/48/README.md) adds two MQTT 3.1.1 identifiers
missed by the original scan. That review recorded 606 decisions, including
582 with direct examples. Both additions passed in debug and release.

[Qualification 47](reports/black-box/47/README.md) reviewed 1,338 claims
across all 923 files at `eed9b6b`. All 803 native fixtures passed both
builds. Reviewers challenged [130 claims](reports/black-box/47/findings.csv).
Of 604 decisions, [540 retained an unchallenged example](reports/black-box/47/coverage.csv).

Use the [standards register](STANDARDS.md) for current examples and the
[dashboard](https://mgonzalezlopezudc.github.io/MIoT/developers-guide/conformance.html)
for the latest complete audit. A supported claim in the current inventory
can still have an [independent challenge](reports/black-box/47/findings.csv)
in the pinned audit. Compare the file revision and the specific observation
before relying on the result.

<details>
<summary>Earlier reviews and counts at the time of each review</summary>

[Review 46](reports/black-box/46/README.md) records loopback exchanges with
Mosquitto, Paho, aiocoap and OpenSSL in both builds.

[Review 45](reports/black-box/45/README.md) adds boundary tests across ten
fixtures. The register now has 604 decisions, 580 with at least one direct example.

[Review 44](reports/black-box/44/README.md) records the final 19 corrections.
The [resolution table](reports/black-box/44/resolution.csv) links all 165
findings from qualification 36 to their follow-up reviews.

[Review 43](reports/black-box/43/README.md) covers 45 DTLS findings.
All 45 fixtures passed both builds, leaving 19 priority-four findings.

[Review 42](reports/black-box/42/README.md) corrects 28 findings about
release checks. All passed both builds, leaving 64 priority-four findings.

[Review 41](reports/black-box/41/README.md) covers six unit test findings.
All six fixtures passed both builds, leaving 92 priority-four findings.

[Review 40](reports/black-box/40/README.md) addresses 20 more regression
findings across 17 native fixtures and two scenario checkers. All passed
both builds. At that point 98 priority-four findings remained.

[Review 39](reports/black-box/39/README.md) addresses 29 findings,
including all remaining priority-two and priority-three cases. All 29
fixtures passed in both builds. At that point 118 priority-four findings remained.

[Review 38](reports/black-box/38/README.md) records seven detected
production faults and the controls for missing links and shared inputs.

[Review 37](reports/black-box/37/README.md) resolves the 18 priority-one
findings from qualification 36. All 14 revised fixtures passed in debug
and release. Later reports track the remaining findings.

**At qualification 36 all 793 native fixtures passed in debug and release.** The
[full independent audit](reports/black-box/36/README.md) reviewed 1,319 claims
in 910 files. Of 597 selected standards decisions, 572 have direct examples
and **546 retained at least one unchallenged example**. Reviewers raised
[165 findings](reports/black-box/36/findings.csv). For 26 decisions
every linked example was challenged. The [dashboard](https://mgonzalezlopezudc.github.io/MIoT/developers-guide/conformance.html)
shows the evidence and limitations for each decision.

[Review 35](reports/black-box/35/README.md) records the MQTT 5 DISCONNECT
flag correction and the results for both endpoints.

[Review 34](reports/black-box/34/README.md) covers the packet comparisons,
IPv6 and 6P corrections, and release mutations. All 792 native fixtures
passed both builds. The [standards index](../doc/project/evidence/conformance/README.md)
lists additional clauses to investigate.

[Review 33](reports/black-box/33/README.md) records three model corrections
and five outstanding IPv6 findings. All [783 native fixtures](reports/black-box/33/native.csv)
passed in debug and release.

The [earlier qualification report](reports/black-box/32/README.md) covers
the [1,536 fixture results](reports/black-box/32/native.csv), examples,
showcases, independent packet decoding and checks of the review gate.

[Review 31](reports/black-box/31/README.md) adds 34 shared inputs to the
review gate and verifies how Git changes select native fixtures.

[Review 30](reports/black-box/30/README.md) records the release probe controls
and verification of the consolidated standards register.

See the [live standards table](STANDARDS.md) for reviewed examples,
remaining gaps and changes since the historical reviews.

**Eight new standards fixtures passed in debug and release.**
[Review 29](reports/black-box/29/README.md) covers MQTT 3.1.1 and 5.0,
CoAP, DTLS, IPv6 over 6LoWPAN, IEEE 802.15.4, Bluetooth LE and LoRaWAN.
All eight release controls failed as intended.

**The 32 previously weak claims now have reviewed checks.**
[Review 28](reports/black-box/28/README.md) closes the six application cases.
All 26 gallery traces matched. All 16 DTLS scenarios passed in each build
with both chunk and serialized records. Seven altered inputs were rejected.

**All 26 previously weak native claims now have reviewed checks.**
[Reviews 21–27](reports/README.md) cover MQTT-SN, MQTT, DTLS and 6LoWPAN.
The [lifecycle review](reports/black-box/26/README.md) also records two
release-only fixture failures and their repairs.

**The DTLS client now sends alert 47 for an offered PSK in HelloRetryRequest.**
The [paired fixture](protocol/dtls/Rfc9147ForbiddenRetryPsk.test) still requires
110 for an unsolicited extension. The corrected expectation failed on the
previous debug model. Both runs passed in debug and release after the fix.

**MQTT-SN routing preserved QoS 0, 1 and 2 on all three hops in both directions.**
The [six cases](reports/black-box/20/README.md) also cover connectionless
publishing and Will recovery during a shared connection outage. All passed in debug
and release. [Seven new examples](reports/black-box/20/evidence.csv)
bring the [MQTT-SN matrix](reports/black-box/20/requirements.csv) to
19 of 21 entries with direct evidence.

**The MQTT-SN gateway received B during the congestion pause and sent it at expiry.**
All 11 [congestion, recovery and keepalive cases](reports/black-box/19/README.md)
passed in debug and release. The [nine new standards examples](reports/black-box/19/evidence.csv)
include ping message formats, bringing the [MQTT-SN matrix](reports/black-box/19/requirements.csv)
to 17 of 21 entries with direct examples.

**The MQTT-SN sensor switched gateways after three unanswered pings.**
The [paired runs](reports/black-box/18/README.md) check the new subscription
and both deliveries. All eight discovery, backoff, duplicate CONNECT and
failover cases passed in both builds. The [matrix](reports/black-box/18/requirements.csv)
links to [five new standards examples](reports/black-box/18/evidence.csv).

**The MQTT-SN client waited 500 ms and 301 s after a congestion reply.**
The [review](reports/black-box/17/README.md) also checks delivery across
session loss, duplicate suppression and topic registration after a port
change. All six cases passed in both builds. The [matrix](reports/black-box/17/requirements.csv)
links to [three new standards examples](reports/black-box/17/evidence.csv).

**All 13 MQTT-SN admission cases passed in both builds.**
The [review](reports/black-box/16/README.md) follows the shared gateway and
sensor connections separately. The [matrix](reports/black-box/16/requirements.csv)
links to [six examples](reports/black-box/16/evidence.csv) of the direct
CONNACK required when the sensor requests no Will.

**Review 15 observed the wrong DTLS alert for an offered PSK in HelloRetryRequest.**
The [earlier run](reports/black-box/15/README.md) recorded alert 110 where
RFC 8446 calls for 47. All 12 cases met their fixture expectations in both
builds. The [matrix](reports/black-box/15/requirements.csv) keeps that
discrepancy separate from the [four standards examples](reports/black-box/15/evidence.csv).

**All 25 DTLS fragmentation and recovery cases passed in both builds.**
The [review](reports/black-box/14/README.md) distinguishes a complete
ClientHello from a prefix followed by a cookie challenge. Its
[matrix](reports/black-box/14/requirements.csv) links to
[eleven standards examples and 13 local checks](reports/black-box/14/evidence.csv).

**All 13 DTLS authentication, connection ID and ACK cases passed in both builds.**
The [review](reports/black-box/13/README.md) shows why an acknowledged
request can still be outstanding. Its [matrix](reports/black-box/13/requirements.csv)
links to [eight standards examples and 14 local checks](reports/black-box/13/evidence.csv).

**All 16 DTLS early data and resumption cases passed in both builds.**
The [review](reports/black-box/12/README.md) follows early records and
tickets to the receiving peer. The [matrix](reports/black-box/12/requirements.csv)
links to [five standards examples and 15 local checks](reports/black-box/12/evidence.csv).

**All four revised DTLS 1.3 ticket fixtures passed in both builds.**
The [review](reports/black-box/11/README.md) traces the offered and
selected identities through a cookie retry. Its [matrix](reports/black-box/11/requirements.csv)
links to [two key share examples and five local checks](reports/black-box/11/evidence.csv).

**All 12 revised DTLS path MTU fixtures passed in both builds.**
The [review](reports/black-box/10/README.md) traces an 828-byte router
limit through probing and confirmation. Its [RFC 8899 matrix](reports/black-box/10/requirements.csv)
links two rules to [five checked examples](reports/black-box/10/evidence.csv).

**All 16 revised DTLS delivery, timer and association fixtures passed in both builds.**
The [review](reports/black-box/09/README.md) records the release controls.
Its [matrix](reports/black-box/09/requirements.csv) and
[checked claims](reports/black-box/09/evidence.csv) distinguish standards
examples from local callback, capacity and timing choices.

**All 13 revised CoAP and CoAP-over-DTLS fixtures passed in debug and release.**
The [review](reports/black-box/08/README.md) covers retries, cancellation,
blockwise transfers and recovery. Its [matrix](reports/black-box/08/requirements.csv)
links RFC topics to the [checks and their limits](reports/black-box/08/evidence.csv).

**All 57 revised IEEE 802.15.4 and 6LoWPAN cases passed in both builds.**
The [review](reports/black-box/07/README.md) covers 15 fixtures and 15
release controls. Its [matrix](reports/black-box/07/requirements.csv)
links frame bytes, retries, multicast and UDP compression to the
[reviewed checks](reports/black-box/07/evidence.csv).

**The three DTLS and CoAP fixtures now pass in debug and release.**
The [model follow-up](reports/black-box/04/README.md) records the focused
reruns and their scope. The [full debug baseline](reports/black-box/05/README.md#run-results)
at `eaecb58` passed 756 of 757 fixtures before the PCAP and MQTT changes.
The only failure was the original truncated capture comparison.

**Both [PCAP fixtures](reports/black-box/06/README.md) passed in debug and release.**
Stock INET handles the complete ACKs. MIoT's opt-in reader preserves
captured lengths on truncated records. The [original INET failure](reports/black-box/01/README.md#what-failed)
remains reproducible separately.

**All 12 revised MQTT 3.1.1 fixtures passed in debug and release.**
The [MQTT review](reports/black-box/05/README.md) records the retry,
delivery and session checks. Each of the 12 negative controls failed as intended.

**Which tests check standards?** For MQTT 3.1.1 use the
[updated matrix](reports/black-box/05/requirements.csv) and
[revised claims](reports/black-box/05/evidence.csv). For the earlier
cross-protocol review, search its [requirements matrix](reports/black-box/03/requirements.csv) by topic.
Look up a claim ID in the [reviewed evidence](reports/black-box/03/evidence.csv)
for the file, clause, assertion and limits. The
[follow-up report](reports/black-box/03/README.md) explains how individual
review refined the [initial standards audit](reports/black-box/02/README.md).
The **Supported** count describes what a test checks. It is independent of
whether the simulator passed.

</details>

Use the [file inventory](#file-inventory) to find a fixture and the
[open claims](#open-claims) to see which conclusions need another check.
The [claim register](quality/claims.csv) records the observation behind
each verdict. Follow the [review workflow](quality/README.md) for a change.

## Review basis

Three independent reviewers examined the tests at `9a1b430` in batches.
They grouped related checks across fixtures and read the test sources,
configurations, scripted peers and helpers together. The
[review history](reports/README.md) records the batches and controls.
Reviewers then checked each new or changed file against its final source
and claims in [individual reviews](quality/reviews.csv).

The register describes selected observable behaviors in each file. A
**regression** checks a model, tool or scenario expectation. A **weak**
claim has a concrete way for incorrect behavior to pass. **Unresolved**
means the expectation needs clarification. **Supported** requires a
directly checked requirement and verified citation. The initial review
did not certify standards compliance. A file with an open claim takes
the open verdict, with weak taking precedence. A **mixed** file combines
supported and regression claims without an open finding.

## Execution evidence

The [latest complete runs](reports/black-box/60/native.csv) pair each
of 808 fixture hashes with passing debug and release outcomes before
and after the changes in [review 60](reports/black-box/60/README.md).
The [scenario results](reports/black-box/60/checks.csv) distinguish the
two builds, application checks, peer replay and deliberate faults.
The [report index](reports/README.md) lists earlier reviews and reruns.

### Initial execution evidence

The [initial 26 December 2026 results](reports/black-box/01/native.csv) combine
local runs and focused reruns using OMNeT++ 6.5.0 and INET 4.8.0.
The [36 integration fixtures](integration-tests.txt) passed. The runner
checked 2,309 starts in 98 multi-run fixtures. All 18 affected native
fixtures passed release smoke checks. Native assertions refer to debug
unless a check explicitly runs in both modes.

The 20 examples passed in both builds, the 16 DTLS scenarios passed in
release and all 20 release traces matched the saved gallery. The
[controls](reports/black-box/01/README.md#controls) show how a passing
test can still miss a duplicate delivery or a skipped run.

<!-- Generated by quality/report.py below this line. -->

## Quality by test file

Files with a [per-file review](quality/reviews.csv) · **841**. Files matching the [initial batch audit](quality/baseline.sha256) · **150**.

| Classification | Files | Claims |
| --- | ---: | ---: |
| Supported | 290 | 681 |
| Regression | 599 | 894 |
| Mixed | 102 | — |
| Weak | 0 | 0 |
| Unresolved | 0 | 0 |
| **Total** | **991** | **1575** |

## Open claims

No open claims are recorded.

## File inventory

The example column highlights one claim. The counts cover all claims in the [register](quality/claims.csv), including the supported and regression claims in files with open questions.

| Directory | Files | Supported | Regression | Mixed | Weak | Unresolved |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| [`.github/workflows`](#.githubworkflows) | 1 | 0 | 1 | 0 | 0 | 0 |
| [`examples/ble`](#examplesble) | 1 | 0 | 1 | 0 | 0 | 0 |
| [`examples/dtls`](#examplesdtls) | 1 | 0 | 1 | 0 | 0 | 0 |
| [`examples/lorawan`](#exampleslorawan) | 1 | 0 | 1 | 0 | 0 | 0 |
| [`showcases/applications`](#showcasesapplications) | 1 | 0 | 1 | 0 | 0 | 0 |
| [`showcases/applications/alpine`](#showcasesapplicationsalpine) | 1 | 0 | 1 | 0 | 0 | 0 |
| [`showcases/applications/baggage`](#showcasesapplicationsbaggage) | 1 | 0 | 1 | 0 | 0 | 0 |
| [`showcases/applications/blackout`](#showcasesapplicationsblackout) | 1 | 0 | 1 | 0 | 0 | 0 |
| [`showcases/applications/cadence`](#showcasesapplicationscadence) | 1 | 0 | 1 | 0 | 0 | 0 |
| [`showcases/applications/conveyor`](#showcasesapplicationsconveyor) | 1 | 0 | 1 | 0 | 0 | 0 |
| [`showcases/applications/drone`](#showcasesapplicationsdrone) | 2 | 0 | 2 | 0 | 0 | 0 |
| [`showcases/applications/espresso`](#showcasesapplicationsespresso) | 1 | 0 | 1 | 0 | 0 | 0 |
| [`showcases/applications/finish`](#showcasesapplicationsfinish) | 1 | 0 | 1 | 0 | 0 | 0 |
| [`showcases/applications/fire`](#showcasesapplicationsfire) | 1 | 0 | 1 | 0 | 0 | 0 |
| [`showcases/applications/fireworks`](#showcasesapplicationsfireworks) | 1 | 0 | 1 | 0 | 0 | 0 |
| [`showcases/applications/firmware`](#showcasesapplicationsfirmware) | 3 | 0 | 3 | 0 | 0 | 0 |
| [`showcases/applications/greenhouse`](#showcasesapplicationsgreenhouse) | 2 | 0 | 2 | 0 | 0 | 0 |
| [`showcases/applications/manta`](#showcasesapplicationsmanta) | 1 | 0 | 1 | 0 | 0 | 0 |
| [`showcases/applications/observatory`](#showcasesapplicationsobservatory) | 1 | 0 | 1 | 0 | 0 | 0 |
| [`showcases/applications/parking`](#showcasesapplicationsparking) | 1 | 0 | 1 | 0 | 0 | 0 |
| [`showcases/applications/port`](#showcasesapplicationsport) | 2 | 0 | 2 | 0 | 0 | 0 |
| [`showcases/applications/ramen`](#showcasesapplicationsramen) | 1 | 0 | 1 | 0 | 0 | 0 |
| [`showcases/applications/river`](#showcasesapplicationsriver) | 2 | 0 | 2 | 0 | 0 | 0 |
| [`showcases/applications/stadium`](#showcasesapplicationsstadium) | 1 | 0 | 1 | 0 | 0 | 0 |
| [`showcases/lorawan`](#showcaseslorawan) | 1 | 0 | 1 | 0 | 0 | 0 |
| [`tests`](#tests) | 37 | 0 | 35 | 2 | 0 | 0 |
| [`tests/interop`](#testsinterop) | 7 | 0 | 7 | 0 | 0 | 0 |
| [`tests/module`](#testsmodule) | 138 | 27 | 101 | 10 | 0 | 0 |
| [`tests/networks`](#testsnetworks) | 1 | 0 | 1 | 0 | 0 | 0 |
| [`tests/networks/lowpan`](#testsnetworkslowpan) | 3 | 0 | 3 | 0 | 0 | 0 |
| [`tests/networks/mqtt`](#testsnetworksmqtt) | 2 | 0 | 2 | 0 | 0 | 0 |
| [`tests/networks/mqttsn`](#testsnetworksmqttsn) | 4 | 0 | 4 | 0 | 0 | 0 |
| [`tests/protocol`](#testsprotocol) | 1 | 0 | 1 | 0 | 0 | 0 |
| [`tests/protocol/6lowpan`](#testsprotocol6lowpan) | 41 | 18 | 18 | 5 | 0 | 0 |
| [`tests/protocol/coap`](#testsprotocolcoap) | 37 | 18 | 11 | 8 | 0 | 0 |
| [`tests/protocol/coap/ned`](#testsprotocolcoapned) | 4 | 0 | 4 | 0 | 0 | 0 |
| [`tests/protocol/coapdtls`](#testsprotocolcoapdtls) | 12 | 2 | 7 | 3 | 0 | 0 |
| [`tests/protocol/dtls`](#testsprotocoldtls) | 381 | 103 | 245 | 33 | 0 | 0 |
| [`tests/protocol/ieee802154`](#testsprotocolieee802154) | 45 | 19 | 19 | 7 | 0 | 0 |
| [`tests/protocol/ieee802154/fixtures`](#testsprotocolieee802154fixtures) | 1 | 0 | 1 | 0 | 0 | 0 |
| [`tests/protocol/mqtt`](#testsprotocolmqtt) | 40 | 23 | 15 | 2 | 0 | 0 |
| [`tests/protocol/mqttsn`](#testsprotocolmqttsn) | 85 | 26 | 36 | 23 | 0 | 0 |
| [`tests/protocol/rpl`](#testsprotocolrpl) | 2 | 1 | 0 | 1 | 0 | 0 |
| [`tests/protocol/thread`](#testsprotocolthread) | 1 | 1 | 0 | 0 | 0 | 0 |
| [`tests/quality`](#testsquality) | 3 | 0 | 3 | 0 | 0 | 0 |
| [`tests/runner`](#testsrunner) | 13 | 0 | 13 | 0 | 0 | 0 |
| [`tests/serializer`](#testsserializer) | 2 | 0 | 2 | 0 | 0 | 0 |
| [`tests/serializer/lib/fillers`](#testsserializerlibfillers) | 2 | 0 | 2 | 0 | 0 | 0 |
| [`tests/serializer/pcap/generated`](#testsserializerpcapgenerated) | 4 | 0 | 4 | 0 | 0 | 0 |
| [`tests/serializer/tools`](#testsserializertools) | 2 | 0 | 2 | 0 | 0 | 0 |
| [`tests/unit`](#testsunit) | 88 | 49 | 31 | 8 | 0 | 0 |
| [`tests/validation/ieee802154`](#testsvalidationieee802154) | 3 | 2 | 1 | 0 | 0 | 0 |
| [`tests/validation/lorawan`](#testsvalidationlorawan) | 1 | 1 | 0 | 0 | 0 | 0 |

### `.github/workflows`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [verification.yml](../.github/workflows/verification.yml) | gpt-6.2-sol | Regression | 0 | 3 | 0 | After the review job succeeds, both modes request native fixtures unless the push or pull request comparison identifies a documentation-only change. Scheduled and full manual jobs select all native fixtures. |

### `examples/ble`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [check.py](../examples/ble/check.py) | gpt-6.2-sol | Regression | 0 | 8 | 0 | Run 0 reproduces the three LE 1M transmissions and scanner reports with the selected scan and malformed packet controls. |

### `examples/dtls`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [verify.py](../examples/dtls/verify.py) | gpt-6.2-sol | Regression | 0 | 2 | 0 | Each selected DTLS demonstration establishes the expected sessions and delivers traffic at seed zero. |

### `examples/lorawan`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [verify.py](../examples/lorawan/verify.py) | gpt-6.2-sol | Regression | 0 | 15 | 0 | In the delay sweep both gateways report one uplink and the sink gets one reading. The 955 and 1955 ms limits admit a reply at equality and move or lose it one tick later. |

### `showcases/applications`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [run.py](../showcases/applications/run.py) | gpt-6.1-terra | Regression | 0 | 2 | 0 | Each application comparison yields two finite, ordered timelines and check mode reproduces the saved gallery. |

### `showcases/applications/alpine`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [scenario.py](../showcases/applications/alpine/scenario.py) | gpt-6.2-sol | Regression | 0 | 1 | 0 | With 24 scheduled readings, the fixed route delivers 0–9 via A. The adaptive run also delivers 11–23 via B and records a switch to B between the fault and reading 11. |

### `showcases/applications/baggage`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [scenario.py](../showcases/applications/baggage/scenario.py) | gpt-6.2-sol | Regression | 0 | 1 | 0 | In run 0 the reader identifies bags 5 through 1 with slow tags and 6 through 1 with fast tags near the crossing. Fast tags send more advertising packets. |

### `showcases/applications/blackout`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [scenario.py](../showcases/applications/blackout/scenario.py) | Baseline | Regression | 0 | 1 | 0 | Eight distinct length-coded Wills arrive during the outage and the last arrives sooner with short keepalive. |

### `showcases/applications/cadence`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [scenario.py](../showcases/applications/cadence/scenario.py) | gpt-6.2-sol | Regression | 0 | 1 | 0 | For the same sprint the computer receives the sampled crank counts and wrapping timestamps and displays the average rpm between reported turns. |

### `showcases/applications/conveyor`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [scenario.py](../showcases/applications/conveyor/scenario.py) | Baseline | Regression | 0 | 1 | 0 | Polling and reserved slots produce different on-time totals for twelve scan and reply pairs. |

### `showcases/applications/drone`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [omnetpp.ini](../showcases/applications/drone/omnetpp.ini) | gpt-6.1-terra | Regression | 0 | 1 | 0 | Both showcase configurations request delivered octet vectors for drone.app[*]. |
| [scenario.py](../showcases/applications/drone/scenario.py) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Each connectionless subscriber receives its four expected samples in order within the modeled contact. Discovery delivers fewer. |

### `showcases/applications/espresso`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [scenario.py](../showcases/applications/espresso/scenario.py) | gpt-6.2-sol | Regression | 0 | 1 | 0 | At both scale rates the cup records a stop command at the first displayed reading of at least 36 g. The recorded closure time and final mass reflect a 120 ms delay. |

### `showcases/applications/finish`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [scenario.py](../showcases/applications/finish/scenario.py) | gpt-6.2-sol | Regression | 0 | 1 | 0 | After one request at 3 s the non-confirmable run records no camera traffic or frame delivery. The confirmable run retries after 3.5 s and delivers one FINISH-FRAME. |

### `showcases/applications/fire`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [scenario.py](../showcases/applications/fire/scenario.py) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The staggered run delivers an alarm named for each of the twelve sensors. |

### `showcases/applications/fireworks`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [scenario.py](../showcases/applications/fireworks/scenario.py) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Both runs resume the display session. History delivers cues 1–9 with 2–6 together on return. FreshOnly records four expiries and delivers 1 and 6–9. |

### `showcases/applications/firmware`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [omnetpp.ini](../showcases/applications/firmware/omnetpp.ini) | gpt-6.1-terra | Regression | 0 | 1 | 0 | Both showcase configurations request delivered octet vectors for node[0].app[0].coap. |
| [resources.xml](../showcases/applications/firmware/resources.xml) | gpt-6.1-terra | Regression | 0 | 1 | 0 | The firmware resource has sixteen distinct 32-byte blocks. |
| [scenario.py](../showcases/applications/firmware/scenario.py) | gpt-6.2-sol | Regression | 0 | 2 | 0 | The larger blocks reduce elapsed time and radio frame count with eight server fragments. |

### `showcases/applications/greenhouse`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [omnetpp.ini](../showcases/applications/greenhouse/omnetpp.ini) | gpt-6.1-terra | Regression | 0 | 1 | 0 | Both showcase configurations request delivered octet vectors for client.app[0]. |
| [scenario.py](../showcases/applications/greenhouse/scenario.py) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Observe delivers the configured sequence and sees each hot period. Polling misses one hot period. |

### `showcases/applications/manta`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [scenario.py](../showcases/applications/manta/scenario.py) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Both runs deliver 40 readings. One arrives within 250 ms in Hopping and all 40 do in Adaptive. |

### `showcases/applications/observatory`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [scenario.py](../showcases/applications/observatory/scenario.py) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The wake before the original deadline yields one success and one queue wait. The late wake yields one expiration, one discard and no success. |

### `showcases/applications/parking`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [scenario.py](../showcases/applications/parking/scenario.py) | Baseline | Regression | 0 | 1 | 0 | The first displayed free space is occupied at three periodic checks and at no event-driven check. |

### `showcases/applications/port`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [omnetpp.ini](../showcases/applications/port/omnetpp.ini) | gpt-6.1-terra | Regression | 0 | 1 | 0 | The monitoring subscriber uses the City MQTT client with connection and delivery measurements. |
| [scenario.py](../showcases/applications/port/scenario.py) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The persistent subscriber recovers a spike sent during its observed disconnection. The retained-only case receives just the later update after reconnect. |

### `showcases/applications/ramen`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [scenario.py](../showcases/applications/ramen/scenario.py) | gpt-6.2-sol | Regression | 0 | 1 | 0 | For six order handoffs, both ordinary subscribers receive numbers 1–6. The shared subscribers receive 1, 3, 5 and 2, 4, 6 respectively. |

### `showcases/applications/river`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [omnetpp.ini](../showcases/applications/river/omnetpp.ini) | gpt-6.1-terra | Regression | 0 | 1 | 0 | The periodic and adaptive runs enable delivered byte vectors for all three dashboard clients. |
| [scenario.py](../showcases/applications/river/scenario.py) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Adaptive sampling yields more reports and a longer positive warning lead. |

### `showcases/applications/stadium`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [scenario.py](../showcases/applications/stadium/scenario.py) | Baseline | Regression | 0 | 1 | 0 | Timed playback predicts at most 5 ms spread on the same arrivals that yield at least 60 ms on receipt. |

### `showcases/lorawan`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [verify.py](../showcases/lorawan/verify.py) | gpt-6.2-sol | Regression | 0 | 3 | 0 | In run 0 the distant meter transmits nine times at each rate. DR5 yields no distant deliveries and DR2 delivers the third-sample reports with the last two alarms set. |

### `tests`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [DtlsTestAssertions.h](DtlsTestAssertions.h) | Baseline | Regression | 0 | 1 | 0 | Failed test conditions remain active in both build modes. |
| [build-protocol-lib](build-protocol-lib) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The protocol harness stages and patches its own copy of the INET support sources. |
| [check-access.py](check-access.py) | gpt-6.2-sol | Regression | 0 | 4 | 0 | NbIot, LteM and Coverage each record 48 collector deliveries, with 96, 48 and 96 uplink grants respectively. |
| [check-ble-reconfiguration.py](check-ble-reconfiguration.py) | gpt-6.2-sol | Regression | 0 | 3 | 0 | The scanner records five enhanced channels opened and reports one RTX expiry for reconfiguration identifier 2 one second after the inferred request transmission start with silence or a reply for identifier 3. A matching reply records successful reconfiguration with no RTX or ERTX expiry through 5 s, including when it arrives more than one second after setup acceptance and before the reconfiguration deadline. With capacity-one scanner admission, a successful reply received before the first transmission of setup request identifier 1 opens no channels. Setup RTX expires one second after the inferred first request transmission, both in the deferred-admission case and when a second copy of the setup request is observed before the first deadline under the receiver-full override. |
| [check-coap-aiocoap.py](check-coap-aiocoap.py) | gpt-6.2-sol | Regression | 0 | 2 | 0 | aiocoap assembles both interleaved proxy uploads byte for byte when the captured requests are replayed in order over one loopback socket. |
| [check-coap-peer.py](check-coap-peer.py) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Six captured PUT datagrams with Block1 numbers 0,0,1,1,2,2 replayed through one loopback socket receive four Continue ACKs then Created and Changed ACKs. Separate libcoap reads return the expected 178-byte and 173-byte bodies in order. |
| [check-credit-and-paging.py](check-credit-and-paging.py) | gpt-6.2-sol | Regression | 0 | 3 | 0 | In the four enhanced examples the first four logged LLID 2 frames match the configured connection and reconfiguration byte sequences. The limited case opens two channels and refuses three. The reduction case records one reconfiguration failure on each peer. |
| [check-device-energy.py](check-device-energy.py) | gpt-6.2-sol | Regression | 0 | 3 | 0 | Over 18 s at seed 0, Fixed, Hopping, Adaptive, EmptyFixed and OverlapFixed offer 40, 40, 40, 0 and 40 readings, deliver 20, 40, 40, 0 and 20 unique readings and deliver 1, 1, 40, 0 and 1 within 250 ms, respectively. All record zero duplicates. |
| [check-energy-calibration.py](check-energy-calibration.py) | gpt-6.2-sol | Regression | 0 | 5 | 0 | In the seed-zero six-second comparison, each of the five single-reading runs offers a 16-byte uplink at 2 s and delivers it within 250 ms without duplicates. The five matched empty controls offer and deliver none. |
| [check-energy-lifecycle.py](check-energy-lifecycle.py) | gpt-6.2-sol | Regression | 0 | 4 | 0 | In the seed-zero run the 100 mW sender shuts down at 8.000000000001 s. With harvest it restarts at 13.666666666668 s. |
| [check-examples.py](check-examples.py) | Baseline | Regression | 0 | 2 | 0 | The selected example runs produce the expected application and link counts in the chosen build. |
| [check-field-delivery.py](check-field-delivery.py) | gpt-6.2-sol | Regression | 0 | 6 | 0 | In both AutoRole runs node 0 records two role changes and finishes attached. |
| [check-iot-extensions.py](check-iot-extensions.py) | gpt-6.2-sol | Regression | 0 | 6 | 0 | Ten seed-0 cases reproduce per-radio energy for Class A windows, BLE scanning and notifications, and TSCH schedules. |
| [check-iot-profiles.py](check-iot-profiles.py) | gpt-6.2-sol | Regression | 0 | 3 | 0 | In seed 0 Hopping and Adaptive both deliver 40 readings. One and 40 respectively meet the 250 ms deadline under the illustrative two-radio profile. |
| [check-matter.py](check-matter.py) | gpt-6.2-sol | Regression | 0 | 3 | 0 | Light records four ordered OnOff reports and completes seven interactions for each radio representation. |
| [check-mqtt-routing.py](check-mqtt-routing.py) | gpt-6.2-sol | Regression | 0 | 3 | 0 | With 66 initial filters per worker, each worker receives 01 and 04 once in that order for the overlap and empty-level inputs. Neither worker records 05 from the $SYS input. |
| [check-packet-profiles.py](check-packet-profiles.py) | gpt-6.2-sol | Regression | 0 | 5 | 0 | In run zero S1gRetry and NbHarq each record one retry, six acknowledgements, one duplicate and six sink receptions. NbHarq records seven grants. LteRadio records six grants, one PSM entry and six receptions. |
| [check-profile-boundaries.py](check-profile-boundaries.py) | gpt-6.2-sol | Mixed | 1 | 4 | 0 | For two three-block PUTs to the same origin resource configured to start at the same time, the proxy preserves each inbound Request-Tag 01 and appends a different stable tag for each client UDP endpoint, producing ordered tag lists 01,01 and 01,02. |
| [check-protocol-recovery.py](check-protocol-recovery.py) | gpt-6.2-sol | Regression | 0 | 9 | 0 | In both Thread packet modes node 0 logs allocation then release of ID 3 and two role changes in DynamicRouterId. DynamicRouterIdExhausted records zero changes and neither event. |
| [check-protocols.py](check-protocols.py) | gpt-6.2-sol | Regression | 0 | 5 | 0 | The storing and non-storing chains complete four root requests with different relay target totals. |
| [check-radio-standards.py](check-radio-standards.py) | gpt-6.2-sol | Mixed | 5 | 1 | 0 | In the selected OF0 topology the unpinned child stays in its original DODAG by switching to the reachable alternate when the preferred parent advertises the other root. |
| [check-rpl-asymmetric.py](check-rpl-asymmetric.py) | gpt-6.2-sol | Regression | 0 | 2 | 0 | For OF0 and MRHOF node 1 hears a DIO from node 4 after four missing ACKs. It later selects the DODAG of node 3 via node 2 and node 3 receives UDP data from node 1. |
| [check-rpl-report.py](check-rpl-report.py) | gpt-6.2-sol | Regression | 0 | 2 | 0 | For RankedRootFailover run 0 at seed 0 with a 2 s parent lifetime, the fast summary reports 43 receipts and the logged run ID without leaving samples.csv. The default call returns the same mapping and leaves a nonempty samples.csv. |
| [check-schc-downlinks.py](check-schc-downlinks.py) | gpt-6.2-sol | Regression | 0 | 6 | 0 | At seed zero LiveEcho delivers one verified 12-byte echo in RX1 and LiveEchoRx2 delivers one in RX2 with a configured 1 s processing delay. The network server and device MAC each advance their downlink counter once. |
| [check-schc-fragmented-downlinks.py](check-schc-fragmented-downlinks.py) | gpt-6.2-sol | Regression | 0 | 4 | 0 | LiveDownlink returns a 49-byte UDP echo in two RX1 fragments on port 21. LiveDownlinkReuse repeats the exchange twice in total. |
| [check-schc-ipv6.py](check-schc-ipv6.py) | gpt-6.2-sol | Regression | 0 | 4 | 0 | One 1280-byte uplink leaves a queued echo after completion. With the optional empty uplink and 600 s queue lifetime the echo returns once. Without polling or with a 30 s lifetime the queue entry expires. |
| [check-schc-renewal.py](check-schc-renewal.py) | gpt-6.2-sol | Regression | 0 | 2 | 0 | At seed zero LiveEchoRenewal completes one UDP exchange with the Figure 6 IID and one with the renewed IID after over-the-air session replacement. With the rejoin disabled both exchanges use the Figure 6 IID. |
| [check-schc-uplink.py](check-schc-uplink.py) | gpt-6.2-sol | Regression | 0 | 7 | 0 | LiveFragment carries a 50-byte reading in two port-20 frames and reports one verified UDP delivery. |
| [check-thread-continuity.py](check-thread-continuity.py) | gpt-6.2-sol | Regression | 0 | 4 | 0 | With the scheduled link cut, the warm-up Read succeeds, the old child registration expires before the first Toggle attempt, and a quoted no-route error is followed by resolution through the replacement parent on the retry. The unchanged script with the cut deferred completes without invalidation or retries. |
| [check-thread-recovery.py](check-thread-recovery.py) | gpt-6.2-sol | Regression | 0 | 4 | 0 | In Reparent, the child retries Child Update and reattaches from locator 0x0401 at router 1 to 0x0801 at router 2. Router 1 later expires the original registration. Unbroken stays with router 1. |
| [check-thread-routing.py](check-thread-routing.py) | gpt-6.2-sol | Regression | 0 | 6 | 0 | In RouterLine the third router reports a cost-three path through router 2. Two probes reach the child of router 1 with IPv6 Hop Limit 31. |
| [check-thread-services.py](check-thread-services.py) | gpt-6.2-sol | Regression | 0 | 9 | 0 | Both sleepy children begin their second polls at the same instant with a frame waiting for each. Each receives its own addressed echo. |
| [check-thread-sleepy.py](check-thread-sleepy.py) | gpt-6.2-sol | Regression | 0 | 10 | 0 | A frame queued 100 ms after an empty poll reaches the sleepy child after the following poll at persistence 128 and expires before the parent sees that poll at 32. |
| [check-tsch-slots.py](check-tsch-slots.py) | gpt-6.2-sol | Regression | 0 | 1 | 0 | In Pair run 0 with a 101-slot frame and modeled frames, turning on empty-slot skipping reduces the final event number and preserves recorded TSCH counters and sink delivery times for sends just before, on and just after 1.02 s. |
| [check-uplink-grants.py](check-uplink-grants.py) | gpt-6.2-sol | Regression | 0 | 1 | 0 | In four run-zero scenarios six sends and six grants produce six acknowledgments and sink receptions with the exact grant and zero with one fewer subframe. The shorter grants record six deferrals and drops. |
| [integration-tests.txt](integration-tests.txt) | gpt-6.1-terra | Regression | 0 | 1 | 0 | The integration list selects 36 native fixture paths including seven protocol subdirectories. |
| [run-test](run-test) | gpt-6.2-sol | Regression | 0 | 6 | 0 | Each fixture is generated and run in a separate temporary directory. |

### `tests/interop`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [ble_packets.py](interop/ble_packets.py) | gpt-6.1-terra | Regression | 0 | 1 | 0 | The Scapy generator prints unwhitened advertising and data vectors including intentionally malformed fields. |
| [coap_packets.py](interop/coap_packets.py) | gpt-6.1-terra | Regression | 0 | 1 | 0 | The generator prints aiocoap encodings for two GET messages and a Content ACK. |
| [exchange.py](interop/exchange.py) | gpt-6.2-sol | Regression | 0 | 1 | 0 | MIoT codec outputs cross loopback to Mosquitto, aiocoap and OpenSSL and their replies return to the codec. |
| [lorawan_packets.py](interop/lorawan_packets.py) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The generator prints join and data frames after comparing selected fields of eight positive vectors with TShark. |
| [mesh_packets.py](interop/mesh_packets.py) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The generator writes offline RPL, TSCH and 6TiSCH captures and requests verbose TShark dissection. |
| [paho_packets.py](interop/paho_packets.py) | gpt-6.2-sol | Regression | 0 | 1 | 0 | An offline Paho client emits twelve level 5 and ten level 4 control packets. |
| [peer_headers.py](interop/peer_headers.py) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The generator prints three Scapy ACK frames, four compressed UDP headers, the size of the first local OpenSSL datagram and its first 25 octets. |

### `tests/module`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [CoapExtendedToken.test](module/CoapExtendedToken.test) | gpt-6.1-terra | Regression | 0 | 1 | 0 | Extended CoAP token prefixes and token bytes survive parsing and re-encoding at nine selected lengths. |
| [Dtls12CidProtection_1.test](module/Dtls12CidProtection_1.test) | Baseline | Regression | 0 | 1 | 0 | Legacy CID protection preserves tagged data and enforces the inner limit. |
| [Dtls12RecordProtection_1.test](module/Dtls12RecordProtection_1.test) | Baseline | Regression | 0 | 1 | 0 | Legacy protection preserves the explicit nonce and region tag. |
| [DtlsConnectionIds_1.test](module/DtlsConnectionIds_1.test) | gpt-6.1-terra | Regression | 0 | 1 | 0 | Allocation refuses a forced collision and exhaustion. |
| [DtlsEngineLifecycle_1.test](module/DtlsEngineLifecycle_1.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Stop and crash cancel queued engine work and reject callback reconnects. |
| [DtlsPathMtuConfigBase_1.test](module/DtlsPathMtuConfigBase_1.test) | Baseline | Regression | 0 | 1 | 0 | Discovery initialization rejects a 48-byte base. |
| [DtlsPathMtuConfigCeiling_1.test](module/DtlsPathMtuConfigCeiling_1.test) | Baseline | Regression | 0 | 1 | 0 | Discovery initialization rejects a 1201-byte ceiling. |
| [DtlsPathMtuConfigTimeout_1.test](module/DtlsPathMtuConfigTimeout_1.test) | Baseline | Regression | 0 | 1 | 0 | Discovery initialization rejects a 500 ms timeout. |
| [DtlsPathMtuConfigTimerResolution_1.test](module/DtlsPathMtuConfigTimerResolution_1.test) | Baseline | Regression | 0 | 1 | 0 | Discovery initialization rejects a one-femtosecond confirmation interval. |
| [DtlsPathMtuLegacyBaseCidLow_1.test](module/DtlsPathMtuLegacyBaseCidLow_1.test) | Baseline | Regression | 0 | 1 | 0 | Discovery initialization rejects a 72-byte legacy CID base. |
| [DtlsPathMtuLegacyBaseLow_1.test](module/DtlsPathMtuLegacyBaseLow_1.test) | Baseline | Regression | 0 | 1 | 0 | Discovery initialization rejects a 63-byte legacy base without CID. |
| [DtlsPathMtuLegacyBaseNegative_1.test](module/DtlsPathMtuLegacyBaseNegative_1.test) | Baseline | Regression | 0 | 1 | 0 | Discovery initialization rejects a negative legacy base. |
| [DtlsPathMtuMixedBaseCidLow_1.test](module/DtlsPathMtuMixedBaseCidLow_1.test) | Baseline | Regression | 0 | 1 | 0 | Discovery initialization rejects a 72-byte mixed-version CID base. |
| [DtlsPathMtuMixedBaseLow_1.test](module/DtlsPathMtuMixedBaseLow_1.test) | Baseline | Regression | 0 | 1 | 0 | Discovery initialization rejects a 63-byte mixed-version base without CID. |
| [DtlsPathMtuState_1.test](module/DtlsPathMtuState_1.test) | Baseline | Regression | 0 | 1 | 0 | The discovery state tracks hints, loss and reset. |
| [DtlsPostHandshakeExchange_1.test](module/DtlsPostHandshakeExchange_1.test) | Baseline | Regression | 0 | 1 | 0 | Independent exchanges keep separate flights and timers. |
| [DtlsProcessingQueue_1.test](module/DtlsProcessingQueue_1.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Queue capacity, continuation priority and cancellation interact correctly. |
| [DtlsRecordBytes.test](module/DtlsRecordBytes.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Three opt-in byte representations recover empty and nonempty datagrams. |
| [DtlsRecoveryLifecycle_1.test](module/DtlsRecoveryLifecycle_1.test) | Baseline | Regression | 0 | 1 | 0 | Lifecycle teardown releases scheduled recovery state. |
| [DtlsRekeyConfigHigh_1.test](module/DtlsRekeyConfigHigh_1.test) | Baseline | Regression | 0 | 1 | 0 | The engine refuses a rekey threshold of 8388609. |
| [DtlsRekeyConfigLow_1.test](module/DtlsRekeyConfigLow_1.test) | Baseline | Regression | 0 | 1 | 0 | The engine refuses a rekey threshold of zero. |
| [DtlsRekeyConfigMin_1.test](module/DtlsRekeyConfigMin_1.test) | Baseline | Regression | 0 | 1 | 0 | The minimum threshold of one permits startup. |
| [DtlsRestartLifecycle_1.test](module/DtlsRestartLifecycle_1.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The client sends no lower-layer packet during crash downtime and hands off close notifications on its two graceful closes. |
| [DtlsSenderState_1.test](module/DtlsSenderState_1.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | At the seeded sender limits, the tested allocation and epoch-advance calls refuse to wrap. |
| [DtlsSessionLifecycle_1.test](module/DtlsSessionLifecycle_1.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | After restarts the client offers the external PSK identity and establishes without resumption. Reopening without a restart offers the latest ticket and resumes. |
| [DtlsVersionConfigDuplicate_1.test](module/DtlsVersionConfigDuplicate_1.test) | Baseline | Regression | 0 | 1 | 0 | Version configuration rejects duplicate 1.3 entries. |
| [DtlsVersionConfigEmpty_1.test](module/DtlsVersionConfigEmpty_1.test) | Baseline | Regression | 0 | 1 | 0 | Version configuration rejects an empty string. |
| [DtlsVersionConfigUnknown_1.test](module/DtlsVersionConfigUnknown_1.test) | Baseline | Regression | 0 | 1 | 0 | Version configuration rejects version 1.0. |
| [Ieee802154AccessWindowContract_1.test](module/Ieee802154AccessWindowContract_1.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Unslotted access refuses a CAP window and the native MAC honors a valid scripted start time. |
| [Ieee802154Composition_1.test](module/Ieee802154Composition_1.test) | Baseline | Regression | 0 | 1 | 0 | Interface creation publishes configured identities and explicitly refuses unsupported DATA. |
| [Ieee802154Discovery_1.test](module/Ieee802154Discovery_1.test) | gpt-6.2-sol | Mixed | 3 | 2 | 0 | A fresh unslotted beacon attempt starts with NB and BE reset to zero after the previous attempt reached one for both, with macMinBe zero. |
| [Ieee802154EnergyObservation_1.test](module/Ieee802154EnergyObservation_1.test) | Baseline | Regression | 0 | 1 | 0 | Energy measurement distinguishes constant background from a partial pulse without packet reception. |
| [Ieee802154EnhancedAckHeaderConfig_1.test](module/Ieee802154EnhancedAckHeaderConfig_1.test) | gpt-6.1-terra | Regression | 0 | 1 | 0 | Exercise two invalid local ACK header configurations, a forbidden ID 35 and a two-byte vendor identifier. |
| [Ieee802154EnhancedAckNestedConfig_1.test](module/Ieee802154EnhancedAckNestedConfig_1.test) | Baseline | Regression | 0 | 1 | 0 | The truncated vendor identifier in a nested element is rejected. |
| [Ieee802154EnhancedAckOversize_1.test](module/Ieee802154EnhancedAckOversize_1.test) | Baseline | Regression | 0 | 1 | 0 | The oversized configured ACK payload is refused. |
| [Ieee802154EnhancedAckPayloadConfig_1.test](module/Ieee802154EnhancedAckPayloadConfig_1.test) | Baseline | Regression | 0 | 1 | 0 | The configured group 0 payload element is rejected. |
| [Ieee802154ExternalPhy_1.test](module/Ieee802154ExternalPhy_1.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | For five PSDU lengths, the simulated 250 kb/s O-QPSK transmission matches the expected PPDU bytes and duration. |
| [Ieee802154GtsAdapter_1.test](module/Ieee802154GtsAdapter_1.test) | Baseline | Regression | 0 | 1 | 0 | The gate adapter passes slot selection and enhanced options and retains returned ACK content. |
| [Ieee802154GtsServiceContract_1.test](module/Ieee802154GtsServiceContract_1.test) | Baseline | Regression | 0 | 1 | 0 | The native role refuses a slot request while a stand-in preserves the original copied values. |
| [Ieee802154LegacyUwb_1.test](module/Ieee802154LegacyUwb_1.test) | Baseline | Regression | 0 | 1 | 0 | The selected legacy configuration reproduces the known missing parameter failure. |
| [Ieee802154MacServiceContract_1.test](module/Ieee802154MacServiceContract_1.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The scripted service aborts pending requests before reset confirmation and releases a pending packet when it completes after client deletion. |
| [Ieee802154Measurements_1.test](module/Ieee802154Measurements_1.test) | gpt-6.2-sol | Mixed | 8 | 1 | 0 | Mode 1 reports BUSY for background power above the threshold and IDLE below it without a PPDU. |
| [Ieee802154NativeGate_1.test](module/Ieee802154NativeGate_1.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In each of the four native-gate runs, one acknowledged Data transfer delivers the requested four octets and both configured extended addresses at the receiving MAC service. |
| [Ieee802154NativeInterface_1.test](module/Ieee802154NativeInterface_1.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The adapter separates accepted and busy requests while preserving handles and applying the receiver’s protocol-tag configuration. |
| [Ieee802154PassiveScan_1.test](module/Ieee802154PassiveScan_1.test) | Baseline | Regression | 0 | 1 | 0 | Scanning reports the selected descriptors or energy vector and restores the configured channel. |
| [Ieee802154PhyServiceContract_1.test](module/Ieee802154PhyServiceContract_1.test) | Baseline | Regression | 0 | 1 | 0 | The scripted PHY roles enforce unique completions, timing order and request exhaustion. |
| [Ieee802154PhyServices_1.test](module/Ieee802154PhyServices_1.test) | Baseline | Regression | 0 | 1 | 0 | The radio accepts pre-start cancellation, refuses in-flight cancellation and distinguishes interrupted measurements. |
| [Ieee802154ReceiveMetadata.test](module/Ieee802154ReceiveMetadata.test) | Baseline | Regression | 0 | 1 | 0 | Untagged unicast and broadcast inputs yield two decapsulated IPv6 packets with local interface metadata. |
| [Ieee802154SlottedAccess_1.test](module/Ieee802154SlottedAccess_1.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the zero-initial-backoff case with two idle CCAs, the slotted provider proposes a transmit start on a backoff boundary. |
| [Ieee802154SlottedBoundaries_1.test](module/Ieee802154SlottedBoundaries_1.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | An oversized exchange fails before a draw. After the scripted CCA handback the idle case continues without another draw or a counted backoff. |
| [Ieee802154SlottedDeferral_1.test](module/Ieee802154SlottedDeferral_1.test) | gpt-6.2-sol | Supported | 2 | 0 | 0 | In the two battery-life extension disabled cases, the next access window resumes an unfinished backoff without a new draw or makes a fresh draw when the exchange does not fit after backoff. |
| [Ieee802154Start_1.test](module/Ieee802154Start_1.test) | Baseline | Regression | 0 | 1 | 0 | Starting and resetting the coordinator separates retained MAC policy from PHY configuration. |
| [Ieee802154SuperframeController_1.test](module/Ieee802154SuperframeController_1.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Two PHY receptions map to single-use local clock anchors. |
| [Ieee802154UnslottedAccess_1.test](module/Ieee802154UnslottedAccess_1.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Busy assessments increment the backoff count through the configured limit and stale results produce no extra CCA request or confirmation in the checked interval. |
| [Ipv6UdpReassemblyAssurance.test](module/Ipv6UdpReassemblyAssurance.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | For one plain IPv6 UDP unicast destination, a 1501-byte datagram is suppressed with a configured 1500-byte assurance and sent when configured assurance is 1501 bytes; a 1500-byte datagram is sent with 1500-byte assurance. Sent datagrams fragment at IPv6 MTU 1280 and reach the UDP sink. |
| [LowpanBoundaryExternalBuffer.test](module/LowpanBoundaryExternalBuffer.test) | Baseline | Regression | 0 | 1 | 0 | The compatibility boundary refuses an external queue buffer. |
| [LowpanBoundaryWrongDomain.test](module/LowpanBoundaryWrongDomain.test) | Baseline | Regression | 0 | 1 | 0 | The compatibility boundary rejects another domain’s interface. |
| [LowpanCompatibilityBoundary.test](module/LowpanCompatibilityBoundary.test) | gpt-6.1-terra | Regression | 0 | 1 | 0 | A compatibility queue accepts or refuses two maximum payloads according to capacity. |
| [LowpanCompressionBudget.test](module/LowpanCompressionBudget.test) | gpt-6.1-terra | Regression | 0 | 1 | 0 | First-fragment dispatch adapts to three link budgets. |
| [LowpanDeadlinePropagation.test](module/LowpanDeadlinePropagation.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Propagation consumes part of the compatibility delivery deadline. |
| [LowpanDomainAliasCollision.test](module/LowpanDomainAliasCollision.test) | Baseline | Regression | 0 | 1 | 0 | A compatibility alias collision blocks domain setup. |
| [LowpanDomainMovingRadio.test](module/LowpanDomainMovingRadio.test) | Baseline | Regression | 0 | 1 | 0 | Display-driven position changes invalidate the compatibility deadline model. |
| [LowpanDomainPlainMac.test](module/LowpanDomainPlainMac.test) | Baseline | Regression | 0 | 1 | 0 | A noncompatibility MAC cannot join the alias domain. |
| [LowpanDomainRadioDelay.test](module/LowpanDomainRadioDelay.test) | Baseline | Regression | 0 | 1 | 0 | Compatibility radio input cannot add channel delay. |
| [LowpanDomainSharedMedium.test](module/LowpanDomainSharedMedium.test) | Baseline | Regression | 0 | 1 | 0 | Compatibility domains require separate media. |
| [LowpanDomainUnlistedRadio.test](module/LowpanDomainUnlistedRadio.test) | Baseline | Regression | 0 | 1 | 0 | A compatibility medium cannot include an unlisted radio. |
| [LowpanDynamicBindings.test](module/LowpanDynamicBindings.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Learned bindings honor ownership and expire independently of fixed entries. |
| [LowpanForwardedPtb.test](module/LowpanForwardedPtb.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | On the configured two-PAN IPv6 route, the source receives an ICMPv6 Packet Too Big with MTU 1280 when the router is given a 1281-byte datagram to forward. |
| [LowpanFragmentQueueRefusal.test](module/LowpanFragmentQueueRefusal.test) | gpt-6.1-terra | Regression | 0 | 1 | 0 | A fragmented ping with a two-entry queue leaves no complete echo. |
| [LowpanFragmented1280.test](module/LowpanFragmented1280.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The uncompressed IPv6 echo exchange carries 1280-octet datagrams over IEEE 802.15.4 link fragments. |
| [LowpanFragmentedLifecycle.test](module/LowpanFragmentedLifecycle.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The source uses distinct first-fragment tags before crash and after restart. |
| [LowpanHeaderInput.test](module/LowpanHeaderInput.test) | gpt-6.2-sol | Supported | 4 | 0 | 0 | With no additional integrity check, the native receiver drops the C=1 UDP NHC datagram. The C=0 counterpart reaches the UDP sink. |
| [LowpanIphc1280.test](module/LowpanIphc1280.test) | gpt-6.2-sol | Supported | 2 | 0 | 0 | In the configured echo exchange, each radio transmits a first fragment whose IPHC header carries Hop Limit 30 inline. |
| [LowpanIphcReceiveMatrix.test](module/LowpanIphcReceiveMatrix.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The 1,280 literal IPHC inputs deliver the expected IPv6 bytes on the tested native MAC receive path. |
| [LowpanIpv6Errors.test](module/LowpanIpv6Errors.test) | gpt-6.2-sol | Supported | 8 | 0 | 0 | A zero UDP checksum prevents delivery to the native IPv6 sink. |
| [LowpanLinkDomain.test](module/LowpanLinkDomain.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The compatibility domain exposes interface-scoped IPv6 next-hop bindings. |
| [LowpanLowerLifetime.test](module/LowpanLowerLifetime.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Expiring before access suppresses the compatibility frame. |
| [LowpanMalformedReceive.test](module/LowpanMalformedReceive.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The configured receiver drops the nine tested inputs and emits IPv6 for the final uncompressed input. |
| [LowpanMixedNeighbourDiscovery.test](module/LowpanMixedNeighbourDiscovery.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The observed Ethernet duplicate address detection solicitations use the unspecified source, the probed link-local target and its solicited-node multicast destination. |
| [LowpanNative1280.test](module/LowpanNative1280.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | A native two-node echo at the 1280-octet IPv6 link MTU delivers the configured echo data in both the default-Hop-Limit and inline-Hop-Limit runs. |
| [LowpanNativeAckPropagation.test](module/LowpanNativeAckPropagation.test) | Baseline | Regression | 0 | 1 | 0 | Native configuration rejects excessive propagation for immediate ACKs. |
| [LowpanNativeBoundaryWrongDomain.test](module/LowpanNativeBoundaryWrongDomain.test) | Baseline | Regression | 0 | 1 | 0 | Native boundary membership is enforced at startup. |
| [LowpanNativeCcaPulse.test](module/LowpanNativeCcaPulse.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A busy pulse during clear-channel assessment blocks transmission. |
| [LowpanNativeDeadlineBoundary.test](module/LowpanNativeDeadlineBoundary.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | One tick changes the maximum broadcast frame’s deadline outcome. |
| [LowpanNativeDomainDuplicateAddress.test](module/LowpanNativeDomainDuplicateAddress.test) | Baseline | Regression | 0 | 1 | 0 | Reusing a native identity blocks startup. |
| [LowpanNativeDomainMovingRadio.test](module/LowpanNativeDomainMovingRadio.test) | Baseline | Regression | 0 | 1 | 0 | The native domain excludes display-driven movement. |
| [LowpanNativeDomainRadioDelay.test](module/LowpanNativeDomainRadioDelay.test) | Baseline | Regression | 0 | 1 | 0 | The native profile disallows delayed radio input. |
| [LowpanNativeDomainSharedMedium.test](module/LowpanNativeDomainSharedMedium.test) | Baseline | Regression | 0 | 1 | 0 | The native medium cannot be shared across domains. |
| [LowpanNativeDomainUnlistedRadio.test](module/LowpanNativeDomainUnlistedRadio.test) | Baseline | Regression | 0 | 1 | 0 | All radios on the native medium must be listed. |
| [LowpanNativeEnvelope.test](module/LowpanNativeEnvelope.test) | gpt-6.1-terra | Regression | 0 | 1 | 0 | Native frames are revalidated before transmission. |
| [LowpanNativeForwardedPtb.test](module/LowpanNativeForwardedPtb.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | For the tested 1281-octet IPv6 packet, the router returns an ICMPv6 Packet Too Big on the sender’s 6LoWPAN interface with the outgoing IEEE 802.15.4 IPv6 MTU of 1280 octets. |
| [LowpanNativeFragmentInput.test](module/LowpanNativeFragmentInput.test) | gpt-6.2-sol | Supported | 4 | 0 | 0 | A UDP datagram with Hop Limit zero addressed to the receiving interface reaches the local sink. |
| [LowpanNativeIpv6Fragment.test](module/LowpanNativeIpv6Fragment.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the directly connected two-host echo case, a 1281-byte IPv6 packet crosses the 1280-byte MTU link using IPv6 source fragmentation and 6LoWPAN link fragmentation. |
| [LowpanNativeLifecycle.test](module/LowpanNativeLifecycle.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The source uses distinct first-fragment tags before crash and after restart. |
| [LowpanNativeLifetime.test](module/LowpanNativeLifetime.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The native MAC drops the prepared broadcast after submission and by its six-millisecond deadline. |
| [LowpanNativeReceive.test](module/LowpanNativeReceive.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The native receiver discards an otherwise valid DATA frame with a damaged FCS and filters a mismatched destination PAN or extended destination address. |
| [LowpanNativeRetry.test](module/LowpanNativeRetry.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | On a direct ACK-requested DATA transfer a wrong-DSN ACK leaves the attempt unsuccessful. The retry retains the DSN and a matching ACK completes it. |
| [LowpanNativeRetryEnvelope.test](module/LowpanNativeRetryEnvelope.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A changed retained envelope blocks retransmission after ACK loss. |
| [LowpanNativeRetryExhaustion.test](module/LowpanNativeRetryExhaustion.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | With three retries allowed, substituting a wrong-DSN ACK on every direct ACK-requested attempt yields four sends with one DSN and retry exhaustion. |
| [LowpanNativeRouteOver.test](module/LowpanNativeRouteOver.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The router decrements IPv6 Hop Limit from 32 to 31 for both tested UDP payload sizes across the two configured PANs. |
| [LowpanNativeTransmissionCompletion.test](module/LowpanNativeTransmissionCompletion.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Native completion callbacks preserve original packet identity, lifetime and outcome. |
| [LowpanNativeTurnaroundLifecycle.test](module/LowpanNativeTurnaroundLifecycle.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | No source FRAG1 is observed before restart and the resumed source uses tag 1. |
| [LowpanNativeTwoFlows.test](module/LowpanNativeTwoFlows.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The forwarding hop decrements the IPv6 Hop Limit once for each of the two UDP flows. |
| [LowpanNativeUdp.test](module/LowpanNativeUdp.test) | gpt-6.2-sol | Supported | 2 | 0 | 0 | For ff02::1 every observed native DATA transmission uses PAN 0x1234 and short broadcast 0xffff. Unicast uses the configured extended peer. |
| [LowpanNativeUdpFragments.test](module/LowpanNativeUdpFragments.test) | gpt-6.2-sol | Supported | 5 | 0 | 0 | The native source carries these fragmented IPv6 packets on IEEE 802.15.4 Data frames with FRAGN headers after FRAG1. |
| [LowpanNativeUncompressedExchange.test](module/LowpanNativeUncompressedExchange.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The native IPv6 echo with compression disabled uses the uncompressed IPv6 dispatch for the 16-byte run and fragmentation dispatch prefixes for the 200-byte run. |
| [LowpanOpaquePayload.test](module/LowpanOpaquePayload.test) | gpt-6.1-terra | Regression | 0 | 1 | 0 | Opaque compatibility payloads preserve bytes and local protocol metadata. |
| [LowpanOwnedBindings.test](module/LowpanOwnedBindings.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | After the original binding expires, the original owner cannot remove the new binding, while the new owner can. Static resolution persists. |
| [LowpanPayloadProtocolMismatch.test](module/LowpanPayloadProtocolMismatch.test) | Baseline | Regression | 0 | 1 | 0 | The configured payload protocol excludes a mismatched transmit request. |
| [LowpanPayloadUnknownProtocol.test](module/LowpanPayloadUnknownProtocol.test) | gpt-6.1-terra | Regression | 0 | 1 | 0 | Unknown payload protocols block setup. |
| [LowpanPeerReceive.test](module/LowpanPeerReceive.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | Reassembly separates two interleaved IPv6 datagrams of equal size and addresses by their distinct tags when subsequent fragments arrive before the first fragment. |
| [LowpanQueuedEnvelope.test](module/LowpanQueuedEnvelope.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Each tested change to a queued compatibility packet produces one invalidated-envelope drop and no observed transmission or receipt. |
| [LowpanQueuedRouteOver.test](module/LowpanQueuedRouteOver.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Queued post-routing preserves enough state for two-hop delivery. |
| [LowpanReassemblyExpiry.test](module/LowpanReassemblyExpiry.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | For one incomplete datagram, the receiver signals reassembly expiry one configured timeout after the first arrival, a subsequent-format fragment, despite a duplicate arrival. |
| [LowpanRetryEnvelope.test](module/LowpanRetryEnvelope.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A changed destination invalidates a retained retry without blocking later traffic. |
| [LowpanRetryLifetime.test](module/LowpanRetryLifetime.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A missed retry deadline allows the following frame through. |
| [LowpanRouteOver.test](module/LowpanRouteOver.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the two-PAN static route, the router forwards both the 1280-byte UDP case and the 1281-byte source-fragmented UDP case with Hop Limit decremented by one. |
| [LowpanUdpNhc.test](module/LowpanUdpNhc.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | On the compatibility path the UDP NHC prefix encodes ports 0xf0b0 to 0xf0bf in mode 3 with checksum elision clear. |
| [LowpanUncompressedExchange.test](module/LowpanUncompressedExchange.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the configured two-node ICMPv6 exchange, the uncompressed dispatch is observed for the small echo and fragmentation dispatch prefixes for the large echo. |
| [LowpanUncompressedLifecycle.test](module/LowpanUncompressedLifecycle.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Uncompressed echo recovers after orderly shutdown and crash. |
| [LowpanUncompressedUdp.test](module/LowpanUncompressedUdp.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | With compression disabled, the modeled dispatch identifies uncompressed IPv6 in the unicast and multicast cases. |
| [RplPathExpiry.test](module/RplPathExpiry.test) | gpt-6.2-sol | Regression | 0 | 2 | 0 | At a mode 1 root, extending the earliest path moves the next expiry from 1 to 2 s. After withdrawal and three more updates the remaining destinations are 1, 2, 3 and 5 with the timer set for 3 s. |
| [SchcMulticast.test](module/SchcMulticast.test) | gpt-6.2-sol | Mixed | 4 | 3 | 0 | The device completes the supplied fragmented multicast No-ACK packets and delivers the original IPv6 datagram. |
| [mqtt5_framing.test](module/mqtt5_framing.test) | gpt-6.1-terra | Mixed | 3 | 3 | 0 | The level 5 CONNECT codec preserves User Name and Password field presence independently. |
| [mqtt_framing.test](module/mqtt_framing.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | For the six tested PUBLISH Remaining Length boundaries, encoding uses the specified length digits. |
| [mqtt_lifecycle.test](module/mqtt_lifecycle.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The publisher connects at startup and after both publisher restarts and the broker restart. Neither stopped application transmits during its monitored downtime. |
| [mqtt_parameters.test](module/mqtt_parameters.test) | gpt-6.1-terra | Regression | 0 | 1 | 0 | Invalid MQTT settings fail local initialization. |
| [mqtt_serializer.test](module/mqtt_serializer.test) | gpt-6.1-terra | Regression | 0 | 1 | 0 | Sixteen MQTT packet cases pass the isolated serializer harness. |
| [mqtt_sessions.test](module/mqtt_sessions.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Identifier wrap preserves retry order and repeated PUBREC retains the PUBREL phase until PUBCOMP. |
| [mqttsn_gateway_capacity.test](module/mqttsn_gateway_capacity.test) | Baseline | Regression | 0 | 1 | 0 | The gateway reports topic exhaustion without changing an independent mapping. |
| [mqttsn_gateway_lifecycle.test](module/mqttsn_gateway_lifecycle.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The gateway remains silent in the monitored outage windows and the sensor receives a distinct payload in each active period. |
| [mqttsn_lifecycle.test](module/mqttsn_lifecycle.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Client lifecycle limits sends and delivered values. |
| [mqttsn_restoration_capacity.test](module/mqttsn_restoration_capacity.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Identifier pressure delays session restoration and pending publication. |
| [mqttsn_serializer.test](module/mqttsn_serializer.test) | gpt-6.1-terra | Regression | 0 | 1 | 0 | MQTT-SN vectors and payload boundaries survive serialization. |
| [mqttsn_stop_ack.test](module/mqttsn_stop_ack.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | After replying to DISCONNECT the peer sees no repeat for 1200 ms and later sees CONNECT. |
| [mqttsn_stop_retry.test](module/mqttsn_stop_retry.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | For the configured unicast shutdown with no DISCONNECT acknowledgement, the scripted gateway observes the initial DISCONNECT and two retransmissions. |
| [mqttsn_stop_timeout.test](module/mqttsn_stop_timeout.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | With the short shutdown timeout configured, the peer observes a single DISCONNECT through the 1300 ms guard. |
| [mqttsn_topic_capacity.test](module/mqttsn_topic_capacity.test) | gpt-6.1-terra | Regression | 0 | 1 | 0 | A separate session can allocate topic and message IDs while the first is exhausted. |

### `tests/networks`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [package.ned](networks/package.ned) | gpt-6.1-terra | Regression | 0 | 1 | 0 | The test directory declares the NED package miot.tests. |

### `tests/networks/lowpan`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [LowpanNetwork.ned](networks/lowpan/LowpanNetwork.ned) | gpt-6.1-terra | Regression | 0 | 1 | 0 | LowpanNetwork declares a pair of StandardHost nodes, a shared radio medium and link domain. |
| [omnetpp.ini](networks/lowpan/omnetpp.ini) | gpt-6.1-terra | Regression | 0 | 1 | 0 | The shared 6LoWPAN configuration schedules one IPv6 ping from node zero. |
| [package.ned](networks/lowpan/package.ned) | gpt-6.1-terra | Regression | 0 | 1 | 0 | The test directory declares the NED package miot.tests.lowpan. |

### `tests/networks/mqtt`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [MqttTestNetwork.ned](networks/mqtt/MqttTestNetwork.ned) | gpt-6.1-terra | Regression | 0 | 1 | 0 | MqttTestNetwork declares publisher, subscriber, observer and broker hosts with an Ethernet switch. |
| [package.ned](networks/mqtt/package.ned) | gpt-6.1-terra | Regression | 0 | 1 | 0 | The test directory declares the NED package miot.tests.mqtt. |

### `tests/networks/mqttsn`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [MqttSnScriptedPeer.cc](networks/mqttsn/MqttSnScriptedPeer.cc) | Baseline | Regression | 0 | 1 | 0 | UDP scripts gate completion on ordered, deadline-bound exchanges. |
| [MqttSnScriptedPeer.ned](networks/mqttsn/MqttSnScriptedPeer.ned) | gpt-6.1-terra | Regression | 0 | 1 | 0 | MqttSnScriptedPeer declares a scripted peer with a configurable XML script, socket gates and default local and remote ports of 1884. |
| [MqttSnTestNetwork.ned](networks/mqttsn/MqttSnTestNetwork.ned) | gpt-6.1-terra | Regression | 0 | 1 | 0 | MqttSnTestNetwork declares two sensor hosts, a gateway, an alternative, a broker, an observer and a switch. |
| [package.ned](networks/mqttsn/package.ned) | gpt-6.1-terra | Regression | 0 | 1 | 0 | The test directory declares the NED package miot.tests.mqttsn. |

### `tests/protocol`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [typed-interception.patch](protocol/typed-interception.patch) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The harness patch adds a packet predicate before frame counting. |

### `tests/protocol/6lowpan`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [LowpanAuthorityValidity.test](protocol/6lowpan/LowpanAuthorityValidity.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | At femtosecond resolution, the routed authority accepts the 65535-minute registration of a free address, rejects requests carrying a conflicting EUI-64 including zero-lifetime removal, and permits reuse after matching-EUI-64 removal. |
| [LowpanBorderRouterRegistration.test](protocol/6lowpan/LowpanBorderRouterRegistration.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Native registration and routed requests share border-router ownership. |
| [LowpanContextAdvertisements.test](protocol/6lowpan/LowpanContextAdvertisements.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The tested relay advertises contexts to a downstream host. In the 200-minute context and 10,000-second prefix case, the observed relay lifetimes are bounded by those inputs. The host can decompress at its compression cutoff and rejects the same compressed form at its later receive cutoff. |
| [LowpanDiscoveryCompression.test](protocol/6lowpan/LowpanDiscoveryCompression.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Asymmetric compression context knowledge permits discovery. |
| [LowpanExtendedHostLifecycle.test](protocol/6lowpan/LowpanExtendedHostLifecycle.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Host identity history persists through retirement while the injected late reply yields no positive registration for A in case 3. |
| [LowpanExtendedHostRegistration.test](protocol/6lowpan/LowpanExtendedHostRegistration.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Automatic registration follows the tested transaction sequence and recovery paths. |
| [LowpanExtendedRegistration.test](protocol/6lowpan/LowpanExtendedRegistration.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The updated router returns the registered IPv6 address in the Target Address of the solicited NA and includes an EARO with the T flag set and the tested transaction ID. |
| [LowpanExtendedRegistrationRaces.test](protocol/6lowpan/LowpanExtendedRegistrationRaces.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | After a routed Moved EDAC for TID 240, the old registration is absent at the sampled checks despite a delayed Success for the same TID with a changed lifetime. In the case with a pending TID 241, its subsequent Success establishes reachability. |
| [LowpanExtensionNhc.test](protocol/6lowpan/LowpanExtensionNhc.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | The literal EID 7, NH 0 encoding expands to nested IPv6. The two tested Routing headers that exceed first-fragment capacity use an inline IPv6 Next Header. |
| [LowpanFragmentForwarding.test](protocol/6lowpan/LowpanFragmentForwarding.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the tested two-PAN UDP route, the router starts forwarding before the source submits its last fragment. With a registered accepting policy hook, the router completes reassembly before or at the first outbound fragment submission. |
| [LowpanFragmentForwardingLifecycle.test](protocol/6lowpan/LowpanFragmentForwardingLifecycle.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | In the tested stop or crash and restart sequences the receiver records no old UDP delivery and one fresh delivery. |
| [LowpanFragmentForwardingMtu.test](protocol/6lowpan/LowpanFragmentForwardingMtu.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Forwarding MTU uses original length and reacts to a changed path. |
| [LowpanHostRegistration.test](protocol/6lowpan/LowpanHostRegistration.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Host registration failure bounds retries and suppresses data. |
| [LowpanHostRetryTiming.test](protocol/6lowpan/LowpanHostRetryTiming.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Advertised intervals govern host retries and final response acceptance. |
| [LowpanMeshForwarding.test](protocol/6lowpan/LowpanMeshForwarding.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the tested A–B–C mesh, B preserves the originator and final addresses and decrements Hops Left on relayed unicast and broadcast frames. The unicast run configured with one hop requires a hop-exhaustion drop and no relay transmission. |
| [LowpanMultihopRegistration.test](protocol/6lowpan/LowpanMultihopRegistration.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | With a delayed DAC, the 6LR sends the native NA only after a DAC for the registered address reaches IPv6 ingress. Without a DAC, three DARs per address and host registration success are model observations. A zero-lifetime registration or expiry removes the usable neighbor binding. |
| [LowpanNativeFragmentBoundaries.test](protocol/6lowpan/LowpanNativeFragmentBoundaries.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In four native link profiles sweeping IPv6 sizes 40 through 1280, emitted fragments encode uncompressed datagram size and eight-octet offsets from the original IPv6 start. The tested multicast frames carry the configured PAN and short broadcast destination 0xffff. |
| [LowpanNativeIdentityIsolation.test](protocol/6lowpan/LowpanNativeIdentityIsolation.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the tested native MAC injections, interleaved fragments with equal size and tag yield the expected datagrams when the source address differs or when the destination address changes from extended unicast to short broadcast. |
| [LowpanNativeReassembly.test](protocol/6lowpan/LowpanNativeReassembly.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Native reassembly handles conflicting inputs and fixed deadlines. |
| [LowpanNativeReceiveRestart.test](protocol/6lowpan/LowpanNativeReceiveRestart.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Pre-restart first fragments do not complete a datagram after restart, and pre-restart deadlines emit no expiry. |
| [LowpanNativeTagGuards.test](protocol/6lowpan/LowpanNativeTagGuards.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Sender tag guards survive restart and reopen exactly on time. |
| [LowpanNdOptionInput.test](protocol/6lowpan/LowpanNdOptionInput.test) | gpt-6.2-sol | Supported | 9 | 0 | 0 | No unicast reply to the peer or Neighbor Advertisement is observed for either the Length 1 ARO or the Length 2 ARO with Status 1 during its stimulus window. |
| [LowpanNdWireValidation.test](protocol/6lowpan/LowpanNdWireValidation.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The receiver discards the 31-octet Code 0 DAR, the one-octet DAC input and the Neighbor Solicitation containing a zero-length option. |
| [LowpanNeighborRegistration.test](protocol/6lowpan/LowpanNeighborRegistration.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the one-slot native router fixture, the tested ownership conflicts and full-table request return statuses 1 and 2, respectively, to the EUI-64-derived IPv6 link-local and native destinations. A zero-lifetime request for the registered address receives a success reply and removes its binding. The other one-minute binding stops resolving at expiry. |
| [LowpanPacedFragmentation.test](protocol/6lowpan/LowpanPacedFragmentation.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Source pacing delays continuation after reported completion and bounds retained datagram admission. |
| [LowpanPagingDispatch.test](protocol/6lowpan/LowpanPagingDispatch.test) | gpt-6.2-sol | Supported | 2 | 0 | 0 | The tested Page 1 LOWPAN_IPHC vectors deliver the expected IPv6 bytes. For the tested unknown ESC extension type, a mesh relay forwards the extension bytes and the final recipient drops the packet. |
| [LowpanPinnedSourceValidity.test](protocol/6lowpan/LowpanPinnedSourceValidity.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Pinned IPv6 and native addressing cannot bypass registration. |
| [LowpanRecoveryExchange.test](protocol/6lowpan/LowpanRecoveryExchange.test) | gpt-6.2-sol | Supported | 8 | 0 | 0 | In the two-hop recovery fixture the relay forwards sequence zero first, swaps the datagram tag and uses its outgoing tag consistently. The gap permits the preceding fragment to reach the second-hop receiver. |
| [LowpanRegistrarValidity.test](protocol/6lowpan/LowpanRegistrarValidity.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Local target validity and maximum lifetime constrain registrar replies. |
| [LowpanRegistrationAuthority.test](protocol/6lowpan/LowpanRegistrationAuthority.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Routed ownership state produces bounded replies including a probe at the inferred one-minute lifetime boundary. |
| [LowpanRegistrationExchange.test](protocol/6lowpan/LowpanRegistrationExchange.test) | gpt-6.2-sol | Supported | 8 | 0 | 0 | On each monitored registration link the host sends an all-routers RS with its link-local source and sends unicast registration NS messages with specified sources. Each carries the native SLLAO. |
| [LowpanRouterDiscovery.test](protocol/6lowpan/LowpanRouterDiscovery.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | For the exercised native Router Solicitations, the router unicasts Router Advertisements to the solicitor with a native destination matching the address in the solicitation’s source link-layer address option, includes its own source link-layer address option, and clears the on-link bit in all three Prefix Information Options. |
| [LowpanSelectiveRecovery.test](protocol/6lowpan/LowpanSelectiveRecovery.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In three eight-link runs without injected loss, the source receives an RFRAG-ACK with the matching tag and the requested fragment bit set for each X-marked source fragment. |
| [LowpanSelectiveRecoveryLifecycle.test](protocol/6lowpan/LowpanSelectiveRecoveryLifecycle.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Source or relay restart interrupts recovery while retaining bounded history. |
| [LowpanSelectiveRecoveryNoUdp.test](protocol/6lowpan/LowpanSelectiveRecoveryNoUdp.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Raw IPv6 recovery separates loss, invalid transit and tag reuse. |
| [LowpanStatefulContexts.test](protocol/6lowpan/LowpanStatefulContexts.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Context snapshots survive expiry but replacement invalidates pending reception. |
| [LowpanTransitFragments.test](protocol/6lowpan/LowpanTransitFragments.test) | gpt-6.2-sol | Supported | 6 | 0 | 0 | The mesh-under source submits a Mesh header, BC0 header and then FRAG1 or FRAGN on every fragment of this broadcast. |
| [Rfc4944LegacyHc1.test](protocol/6lowpan/Rfc4944LegacyHc1.test) | gpt-6.2-sol | Mixed | 1 | 2 | 0 | For the two successfully decoded unfragmented HC1 UDP encodings without HC2, the Hop Limit follows the HC1 encoding and precedes any inline address fields. |
| [Rfc8505RegistrationIndex.test](protocol/6lowpan/Rfc8505RegistrationIndex.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The authority reports the registered IPv6 address as its lookup key for two addresses sharing the same verifier. Both registrations succeed and B rejects a different owner before and after the withdrawal request for A. |
| [Rfc8930ForwardTags.test](protocol/6lowpan/Rfc8930ForwardTags.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | For each of two seeds, both outgoing fragments of each of four datagrams carry the corresponding pseudorandom value from a reference initialized like the relay egress stream. |
| [Rfc8931SmallerRetry.test](protocol/6lowpan/Rfc8931SmallerRetry.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | After repeated first-fragment loss at a 48-byte payload limit, the source with smaller retries enabled and a 32768-byte recovery budget resets the old attempt and retries the same datagram using a new tag and smaller fragments. |

### `tests/protocol/coap`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [CoapBlock1ElectiveOptions.test](protocol/coap/CoapBlock1ElectiveOptions.test) | gpt-6.2-sol | Supported | 2 | 0 | 0 | In the tested two-block PUT, a Size1 estimate of 60 bytes on block zero does not prevent the server from accepting the final Block1 request and storing the actual 42-byte body. |
| [CoapChecks.h](protocol/coap/CoapChecks.h) | Baseline | Regression | 0 | 1 | 0 | The scripted peer can encode option extensions independently and reject malformed wire envelopes. |
| [CoapLifecycle.test](protocol/coap/CoapLifecycle.test) | gpt-6.2-sol | Regression | 0 | 2 | 0 | Stopping records four aborts after four submissions, rejects a GET and an Observe subscription while down, and permits a fresh GET after restart. |
| [CoapStatistics.test](protocol/coap/CoapStatistics.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Multiblock transfers, cache hits, retries and stop produce balanced logical request statistics. |
| [CoapTestPeer.cc](protocol/coap/CoapTestPeer.cc) | Baseline | Regression | 0 | 1 | 0 | The peer records received application bytes separately from outbound send signals. |
| [CoapTestPeer.h](protocol/coap/CoapTestPeer.h) | Baseline | Regression | 0 | 1 | 0 | Fixtures can compare source, port, time and raw body or schedule malformed traffic. |
| [Lwm2mPeers.test](protocol/coap/Lwm2mPeers.test) | gpt-6.2-sol | Mixed | 6 | 2 | 0 | The UDP client registers by POST to /rd with version 1.2, lifetime, binding and object links. |
| [ObserveLateReset.test](protocol/coap/ObserveLateReset.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | For updates 100 microseconds apart the peer receives three copies of 21 with the same MID and Observe value, then 22 with a different MID and a serial increment of one. After sending a reset for the original MID it sees only the ordinary GET reply for 23 through 1.6 s. |
| [ObserveRefreshDuringRetry.test](protocol/coap/ObserveRefreshDuringRetry.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The peer renews token 7 while 21 is outstanding and receives 22 before the original timeout. After sending a reset for the earlier MID and an ACK for 22 it receives a notification for 23. |
| [Rfc6690ObservableLinks.test](protocol/coap/Rfc6690ObservableLinks.test) | gpt-6.2-sol | Mixed | 7 | 1 | 0 | The discovery GET returns the two configured links as CoRE Link Format. |
| [Rfc6690ResourceDiscovery.test](protocol/coap/Rfc6690ResourceDiscovery.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The discovery listing and selected resource filters return the expected links and errors. |
| [Rfc7252ConfirmableRetry.test](protocol/coap/Rfc7252ConfirmableRetry.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | For the tested IPv4 confirmable requests, the client retains the Message ID on retries and doubles the retransmission interval under sustained loss. |
| [Rfc7252CongestionAdmission.test](protocol/coap/Rfc7252CongestionAdmission.test) | gpt-6.2-sol | Mixed | 1 | 2 | 0 | With NSTART one the client waits for the Empty ACK of q1 before sending q2 to the same endpoint. |
| [Rfc7252DuplicateSuppression.test](protocol/coap/Rfc7252DuplicateSuppression.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the scripted Confirmable GET and POST exchanges with 200 ms retries, consecutive acknowledgements carry identical CoAP bytes and the duplicate does not add a resource effect. |
| [Rfc7252MalformedDatagrams.test](protocol/coap/Rfc7252MalformedDatagrams.test) | gpt-6.2-sol | Supported | 2 | 0 | 0 | The server receives the version-2 CON and the peer receives no datagram in the 100 ms sending window. The first reply within 200 ms to each of five selected malformed version-1 CONs is an empty Reset with the request Message ID. The first reply within 200 ms to the CON GET with unrecognized critical option 99 is a 4.02 ACK with the original Message ID and token. |
| [Rfc7252MessageEncoding.test](protocol/coap/Rfc7252MessageEncoding.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | The synthetic POST uses the extended CoAP option delta and length encodings and a payload marker. The empty NON POST preserves URI component boundaries and omits the marker. |
| [Rfc7252NonConfirmable.test](protocol/coap/Rfc7252NonConfirmable.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The server suppresses the sampled same-endpoint NON GET duplicate. A later GET reusing the Message ID with a different token is handled in this configuration. |
| [Rfc7252OptionsAndConditions.test](protocol/coap/Rfc7252OptionsAndConditions.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The exercised client URI preserves an encoded slash inside a single Uri-Path option. If-None-Match on existing /cond and empty If-Match on absent creatable /fresh return 4.12. Unknown critical option 101 produces 4.02 on the Confirmable request and a matching Reset on the Confirmable response. |
| [Rfc7252ReplyTypes.test](protocol/coap/Rfc7252ReplyTypes.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The server piggybacks a 2.05 reply on the ACK for a CON GET and follows the recommendation to answer a NON GET with NON. |
| [Rfc7252ResetAndEmpty.test](protocol/coap/Rfc7252ResetAndEmpty.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The server answers the scripted Empty CON ping with RST type, code 0.00, a zero-length token and the same Message ID. |
| [Rfc7252ResourceMethods.test](protocol/coap/Rfc7252ResourceMethods.test) | Baseline | Regression | 0 | 1 | 0 | The selected reads and mutations produce expected response metadata and content. |
| [Rfc7252ResponseMatching.test](protocol/coap/Rfc7252ResponseMatching.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | Of the three scripted NON responses from hostB, the client records only the response with the request token and the destination UDP port as its source port. |
| [Rfc7252SeparateResponse.test](protocol/coap/Rfc7252SeparateResponse.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the deferred IPv4 CON exchange, the first received ACK echoes the request Message ID with code 0.00 and a zero-length token, followed by 3.8 s without a client send signal. |
| [Rfc7641ObserveCancellation.test](protocol/coap/Rfc7641ObserveCancellation.test) | gpt-6.2-sol | Supported | 3 | 0 | 0 | The explicit deregistration example receives 2.05 without Observe and leaves the server observer list empty. The reset example also leaves the list empty. Deletion and an incompatible format change yield 4.04 and 4.06 without Observe, respectively. |
| [Rfc7641ObserveFreshness.test](protocol/coap/Rfc7641ObserveFreshness.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In all three configured runs, the server receives a refresh GET with the registration token and identical non-ETag options. The next client send after the initial response falls in the configured post-expiry window. |
| [Rfc7641ObserveNotifications.test](protocol/coap/Rfc7641ObserveNotifications.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The observed confirmable notification retry preserves the dropped notification’s message ID, token, body and ETag while advancing the Observe value in this non-wrapping example. |
| [Rfc7641ObserveRegistration.test](protocol/coap/Rfc7641ObserveRegistration.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Consumers share a server relation and fresh values are available synchronously. |
| [Rfc7641ObserveReordering.test](protocol/coap/Rfc7641ObserveReordering.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The client acknowledges the six confirmable notifications carrying the observation token and delivers only the scripted sequence that is fresh under the Observe ordering rule. |
| [Rfc7641ObserveSupersession.test](protocol/coap/Rfc7641ObserveSupersession.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | With timeout supersession enabled, the peer receives 23 under a fresh MID at the first timeout instead of 22, then receives one retry of 23 under the replacement MID after the doubled interval. |
| [Rfc7959Block1Upload.test](protocol/coap/Rfc7959Block1Upload.test) | gpt-6.2-sol | Mixed | 2 | 2 | 0 | The first observed reply to the 160-byte firmware upload carries 2.31 Continue and Block1 NUM zero with M set and SZX two. |
| [Rfc7959Block2Download.test](protocol/coap/Rfc7959Block2Download.test) | gpt-6.2-sol | Supported | 2 | 0 | 0 | In the configured 64-byte Block2 GET for /large, three matched 2.05 Content responses carry 64, 64 and 32 bytes, with M set on the first two and clear on the last. The client exposes one completed 160-byte body at the checkpoint. |
| [Rfc7959BlockErrorsAndGc.test](protocol/coap/Rfc7959BlockErrorsAndGc.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | For the configured 128-byte limit, two sequential Block1 PUTs without request Size1 exercise the permitted 4.13 rejection of an oversized transfer and the recommended response Size1 giving the maximum acceptable size. |
| [Rfc7959BlockNegotiation.test](protocol/coap/Rfc7959BlockNegotiation.test) | gpt-6.2-sol | Mixed | 2 | 1 | 0 | After a 64-byte first PUT block the client switches to 32 bytes and sends block number two. |
| [Rfc7959ObserveBlock2.test](protocol/coap/Rfc7959ObserveBlock2.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the configured 64-byte Block2 observation, the client delivers the initial patterned 150-byte representation and omits the Observe option on its two Block2 continuation requests. |
| [Rfc7959ObserveVersionChange.test](protocol/coap/Rfc7959ObserveVersionChange.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | New versions replace delayed or inconsistent partial representations. |
| [Rfc9175RequestTag.test](protocol/coap/Rfc9175RequestTag.test) | gpt-6.2-sol | Supported | 2 | 0 | 0 | For two interleaved tagged Block1 PUTs to the same resource from one endpoint, the server stores both bodies separately and omits Request-Tag from the checked responses. |
| [Rfc9176RegistrationUpdate.test](protocol/coap/Rfc9176RegistrationUpdate.test) | gpt-6.2-sol | Mixed | 4 | 2 | 0 | The directory changes the resolved root-relative link on a base update and retains the absolute URI. |

### `tests/protocol/coap/ned`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [CoapIpv6PairNetwork.ned](protocol/coap/ned/CoapIpv6PairNetwork.ned) | gpt-6.1-terra | Regression | 0 | 1 | 0 | CoapIpv6PairNetwork declares two standard hosts with an IPv6 configurator and protocol tester. |
| [CoapPairNetwork.ned](protocol/coap/ned/CoapPairNetwork.ned) | gpt-6.1-terra | Regression | 0 | 1 | 0 | CoapPairNetwork declares two standard hosts with an IPv4 configurator and protocol tester. |
| [CoapTestPeer.ned](protocol/coap/ned/CoapTestPeer.ned) | gpt-6.1-terra | Regression | 0 | 1 | 0 | CoapTestPeer declares a UDP peer with socket gates, a default local port of 5683 and lower-layer packet signals. |
| [package.ned](protocol/coap/ned/package.ned) | gpt-6.1-terra | Regression | 0 | 1 | 0 | The test directory declares the NED package inet.protocoltest.coap. |

### `tests/protocol/coapdtls`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [CoapDtlsLifecycle.test](protocol/coapdtls/CoapDtlsLifecycle.test) | gpt-6.2-sol | Regression | 0 | 3 | 0 | Stopping during delayed setup and stopping after Observe registration produce different client callbacks and outbound signals. |
| [CoapDtlsStatistics.test](protocol/coapdtls/CoapDtlsStatistics.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The protected cache hit avoids transport traffic and termination balances the application counters. |
| [CoapDtlsTestApp.ned](protocol/coapdtls/CoapDtlsTestApp.ned) | gpt-6.1-terra | Regression | 0 | 1 | 0 | CoapDtlsTestApp declares a peer referencing the sibling DTLS submodule and external socket gates connected to DTLS. |
| [CoapDtlsTestPeer.cc](protocol/coapdtls/CoapDtlsTestPeer.cc) | Baseline | Regression | 0 | 1 | 0 | The peer separates delivered application bytes by association and records establishment, closure and errors. |
| [CoapDtlsTestPeer.h](protocol/coapdtls/CoapDtlsTestPeer.h) | Baseline | Regression | 0 | 1 | 0 | The peer exposes established-session data and callback histories to the fixtures. |
| [Rfc7252DtlsHandshakeAndExchange.test](protocol/coapdtls/Rfc7252DtlsHandshakeAndExchange.test) | gpt-6.2-sol | Mixed | 3 | 1 | 0 | The initial ClientHello omits the cookie extension and the second ClientHello echoes the nonempty server cookie with the legacy cookie field empty. The first CoAP GET follows the delayed handshake. |
| [Rfc7252DtlsIpv6Certificate.test](protocol/coapdtls/Rfc7252DtlsIpv6Certificate.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The configured IPv6 peers complete the selected GET and PUT. |
| [Rfc7252DtlsReliabilityAndRekey.test](protocol/coapdtls/Rfc7252DtlsReliabilityAndRekey.test) | gpt-6.2-sol | Mixed | 2 | 1 | 0 | The same confirmable PUT is retried at twice the preceding interval after the two scripted losses. |
| [Rfc7252DtlsSessionIsolation.test](protocol/coapdtls/Rfc7252DtlsSessionIsolation.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In this two-session exchange, no delayed response to the first GET is delivered to the peer before it reuses Message ID 42 on the second session, which returns content with the second request token. |
| [Rfc7641DtlsObserve.test](protocol/coapdtls/Rfc7641DtlsObserve.test) | gpt-6.2-sol | Regression | 0 | 2 | 0 | Closing an association removes the client and server observation state. |
| [Rfc7959DtlsBlockwise.test](protocol/coapdtls/Rfc7959DtlsBlockwise.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | Two overlapping Block1 PUTs to the same resource on one DTLS association use stable, distinct Request-Tags and produce separate, unmixed bodies. |
| [package.ned](protocol/coapdtls/package.ned) | gpt-6.1-terra | Regression | 0 | 1 | 0 | The test directory declares the NED package inet.protocoltest.coapdtls. |

### `tests/protocol/dtls`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [Dtls12Delivery.h](protocol/dtls/Dtls12Delivery.h) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The shared DTLS 1.2 probe checks handshake counts, typed record headers and the full application packets at each driver. |
| [Dtls12Resumption.h](protocol/dtls/Dtls12Resumption.h) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The legacy observer checks counts of selected PSK handshake messages and saves the message sequence, record number and bytes of server tickets. |
| [DtlsArrivalDeadline.h](protocol/dtls/DtlsArrivalDeadline.h) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The first server response to a competing ClientHello occurs at the later of the original one-second deadline and the competing arrival. |
| [DtlsAuthResponse.h](protocol/dtls/DtlsAuthResponse.h) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A fresh helper compares the request context and complete typed certificate list, including an expected empty list. |
| [DtlsCertificateProfile.h](protocol/dtls/DtlsCertificateProfile.h) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The helper keeps separate expectations and observations for each of three server DTLS modules. |
| [DtlsCidRequest.h](protocol/dtls/DtlsCidRequest.h) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The shared request scenario observes the request ACK, a timeout on the saved handle and subsequent delivery on the initial server handle. |
| [DtlsFragmentTestUtils.h](protocol/dtls/DtlsFragmentTestUtils.h) | gpt-6.2-sol | Regression | 0 | 2 | 0 | The fragment helpers require successful record and transport edits and compare record, UDP and IPv4 lengths with the rebuilt chunks. |
| [DtlsFragmentedOffer.h](protocol/dtls/DtlsFragmentedOffer.h) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The helper counts contiguous hello bytes at client output and server input and checks both directions of application delivery after legacy selection. |
| [DtlsHeartbeatTestApp.ned](protocol/dtls/DtlsHeartbeatTestApp.ned) | gpt-6.1-terra | Regression | 0 | 1 | 0 | DtlsHeartbeatTestApp declares a probe DTLS submodule, driver and message dispatcher. |
| [DtlsHeartbeatTestUtils.h](protocol/dtls/DtlsHeartbeatTestUtils.h) | Baseline | Regression | 0 | 1 | 0 | Probe tests record admission on the first available association. |
| [DtlsHelloChecks.h](protocol/dtls/DtlsHelloChecks.h) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The test helper distinguishes an absent extension from an empty one and extracts the first PSK identity or an eight-byte receive CID. |
| [DtlsMigrationNetwork.ned](protocol/dtls/DtlsMigrationNetwork.ned) | gpt-6.1-terra | Regression | 0 | 1 | 0 | DtlsMigrationNetwork declares two hosts and an Ethernet switch. |
| [DtlsMigrationRoutedNetwork.ned](protocol/dtls/DtlsMigrationRoutedNetwork.ned) | gpt-6.1-terra | Regression | 0 | 1 | 0 | DtlsMigrationRoutedNetwork declares two hosts and a router. |
| [DtlsMultihomedNetwork.ned](protocol/dtls/DtlsMultihomedNetwork.ned) | gpt-6.1-terra | Regression | 0 | 1 | 0 | DtlsMultihomedNetwork declares three hosts and two packet taps. |
| [DtlsOfferChecks.h](protocol/dtls/DtlsOfferChecks.h) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The test helper extracts one requested extension and compares a supplied ticket with the first PSK identity. |
| [DtlsPathMtuChecks.h](protocol/dtls/DtlsPathMtuChecks.h) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The path MTU helpers compare DTLS send sizes with unfragmented IPv4 UDP sizes and check both endpoints’ budget histories across migration. |
| [DtlsPathMtuNetwork.ned](protocol/dtls/DtlsPathMtuNetwork.ned) | gpt-6.1-terra | Regression | 0 | 1 | 0 | DtlsPathMtuNetwork declares two hosts, an intervening router and two packet taps. |
| [DtlsProbeQuote.h](protocol/dtls/DtlsProbeQuote.h) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The quote observer relates ICMP feedback to oversized client attempts by IPv4 identification and, for the longer quotes, DTLS record number. |
| [DtlsRetryChecks.h](protocol/dtls/DtlsRetryChecks.h) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The retry helper identifies a type-2 HelloRetryRequest by the full random, selected version and a nonempty framed cookie. |
| [DtlsTestApp.h](protocol/dtls/DtlsTestApp.h) | Baseline | Regression | 0 | 1 | 0 | The driver records delivery order and handle identity for normal packets. |
| [DtlsTestApp.ned](protocol/dtls/DtlsTestApp.ned) | gpt-6.1-terra | Regression | 0 | 1 | 0 | DtlsTestApp declares a DTLS submodule, driver and message dispatcher. |
| [DtlsTestUtils.h](protocol/dtls/DtlsTestUtils.h) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The protocol helpers distinguish setup milestones and inspect nested records. |
| [DtlsTicketChecks.h](protocol/dtls/DtlsTicketChecks.h) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The ticket helper compares a 16-byte identity and checks the requested hello extension shapes in the four resumption fixtures. |
| [DtlsUpdateFragment.h](protocol/dtls/DtlsUpdateFragment.h) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The tap substitutes the first two KeyUpdate fragments and leaves the next retry intact. The guard checks server ACKs before and after the valid arrival. |
| [Rfc5746Initial.test](protocol/dtls/Rfc5746Initial.test) | gpt-6.2-sol | Mixed | 3 | 2 | 0 | The DTLS 1.2 certificate client sends an initial ClientHello with a single renegotiation_info extension carrying the one-byte payload 00 and no SCSV. |
| [Rfc6347ApiBounds.test](protocol/dtls/Rfc6347ApiBounds.test) | Baseline | Regression | 0 | 1 | 0 | Legacy API refuses modern operations and stops at the record limit. |
| [Rfc6347AssociationLimit.test](protocol/dtls/Rfc6347AssociationLimit.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The DTLS 1.2 server with a one-association limit keeps the first connection usable after the second client reports an error. |
| [Rfc6347CallbackClose.test](protocol/dtls/Rfc6347CallbackClose.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | With close on the first receive callback, only the first of two sends reaches the application. |
| [Rfc6347Close.test](protocol/dtls/Rfc6347Close.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the DTLS 1.2 PSK case, the server reports closure after the client's close_notify and reports a send error when asked to send on that association. |
| [Rfc6347Coalesced.test](protocol/dtls/Rfc6347Coalesced.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the configured DTLS 1.2 PSK handshake, the client establishes when ServerHello and ServerHelloDone from the same server flight are carried in one record. |
| [Rfc6347Datagrams.test](protocol/dtls/Rfc6347Datagrams.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Loss and size boundaries preserve datagram delivery semantics. |
| [Rfc6347DeadlineBeforeHandoff.test](protocol/dtls/Rfc6347DeadlineBeforeHandoff.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The DTLS 1.2 client times out before its delayed first send. No client lower send or handshake retry signal appears in the monitored interval. |
| [Rfc6347FinalRetention.test](protocol/dtls/Rfc6347FinalRetention.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The seeded DTLS 1.2 exchange recovers from prolonged suppression of server Finished packets. |
| [Rfc6347FirstArrivalDeadline.test](protocol/dtls/Rfc6347FirstArrivalDeadline.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A ClientHello arriving one nanosecond before the first peer deadline waits until the deadline for the server response. A ClientHello arriving one nanosecond after gets an immediate response. |
| [Rfc6347Handshake.test](protocol/dtls/Rfc6347Handshake.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | After both endpoints report establishment in the configured DTLS 1.2 PSK run, the server application receives one packet of 1100 copies of byte 101, then the client application receives one packet of 700 copies of byte 102, as counted at their respective checkpoints. |
| [Rfc6347HandshakeCertificate.test](protocol/dtls/Rfc6347HandshakeCertificate.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The DTLS 1.2 server certificate profile delivers the complete forward and reverse application packets after establishment. |
| [Rfc6347HandshakeMutual.test](protocol/dtls/Rfc6347HandshakeMutual.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The DTLS 1.2 mutual certificate profile delivers the complete forward and reverse application packets after establishment. |
| [Rfc6347Heartbeat.test](protocol/dtls/Rfc6347Heartbeat.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the established DTLS 1.2 association, the client rejects an immediate second probe while the first is outstanding, and the server response copies the first request payload byte for byte. |
| [Rfc6347HeartbeatCid.test](protocol/dtls/Rfc6347HeartbeatCid.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | For the tested DTLS 1.2 association, a second immediate probe is refused while the first is pending, and the peer copies the first request payload byte for byte into its HeartbeatResponse. |
| [Rfc6347HeartbeatMalformedLength.test](protocol/dtls/Rfc6347HeartbeatMalformedLength.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The server emits no response or alert for a HeartbeatRequest that declares a 65535-byte payload in a 27-byte body. It echoes the valid retry payload. |
| [Rfc6347HeartbeatPermissions.test](protocol/dtls/Rfc6347HeartbeatPermissions.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Directional permissions gate probe admission. |
| [Rfc6347HeartbeatTimeout.test](protocol/dtls/Rfc6347HeartbeatTimeout.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Lost replies cause bounded retries without closing data service. |
| [Rfc6347HeartbeatWrongResponse.test](protocol/dtls/Rfc6347HeartbeatWrongResponse.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | One admitted DTLS 1.2 heartbeat probe sends a second request by the time it succeeds in the first-response payload-mutation scenario. |
| [Rfc6347Lifecycle.test](protocol/dtls/Rfc6347Lifecycle.test) | Baseline | Regression | 0 | 1 | 0 | Stop and crash allow later service across retention expiry. |
| [Rfc6347MalformedCcs.test](protocol/dtls/Rfc6347MalformedCcs.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The configured DTLS 1.2 PSK server emits decode_error and reports an error without establishment during the check after the tap changes the first client ChangeCipherSpec value to zero. |
| [Rfc6347MalformedCertificate.test](protocol/dtls/Rfc6347MalformedCertificate.test) | Baseline | Regression | 0 | 1 | 0 | A changed certificate byte aborts the client handshake. |
| [Rfc6347MalformedFinished.test](protocol/dtls/Rfc6347MalformedFinished.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The DTLS 1.2 PSK server selects the alert path for the malformed Finished and sends a fatal alert. |
| [Rfc6347PathMtu.test](protocol/dtls/Rfc6347PathMtu.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | In DTLS 1.2 with CID, the client sends the seven IPv4 discovery probes with DF set and without endpoint fragmentation. |
| [Rfc6347PathMtuBlackhole.test](protocol/dtls/Rfc6347PathMtuBlackhole.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A silent MTU reduction suspends forward traffic until recovery. |
| [Rfc6347PathMtuIpv4Hint.test](protocol/dtls/Rfc6347PathMtuIpv4Hint.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | After an IPv4 Packet Too Big message, DTLS 1.2 probes the suggested size and waits for the matching response before raising the application budget. |
| [Rfc6347PathMtuIpv6.test](protocol/dtls/Rfc6347PathMtuIpv6.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the configured routed IPv6 case, the forward application datagram limit remains unchanged at the reported Packet Too Big result and later rises to a size consistent with the forward MTU and protocol overhead. The reverse endpoint reports a higher limit. |
| [Rfc6347PathMtuIsolation.test](protocol/dtls/Rfc6347PathMtuIsolation.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The second association exchanges both markers while the first reports a zero send budget. |
| [Rfc6347PathMtuLifecycle.test](protocol/dtls/Rfc6347PathMtuLifecycle.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Lifecycle changes cancel pending discovery. |
| [Rfc6347PathMtuMigration.test](protocol/dtls/Rfc6347PathMtuMigration.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Both DTLS 1.2 endpoints restart their application budgets at base after the IPv4 move and confirm a lower maximum on the original handles. |
| [Rfc6347PathMtuMigrationIpv6.test](protocol/dtls/Rfc6347PathMtuMigrationIpv6.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Both DTLS 1.2 endpoints restart their application budgets at base after the IPv6 move and confirm a lower maximum on the original handles. |
| [Rfc6347PathMtuMinimumBase.test](protocol/dtls/Rfc6347PathMtuMinimumBase.test) | Baseline | Regression | 0 | 1 | 0 | Six minimum probe configurations leave 27 application bytes. |
| [Rfc6347PathMtuNoCid.test](protocol/dtls/Rfc6347PathMtuNoCid.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | In DTLS 1.2 without CID, the client sends the seven IPv4 discovery probes with DF set and without endpoint fragmentation. |
| [Rfc6347PathMtuShortQuote.test](protocol/dtls/Rfc6347PathMtuShortQuote.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | At the post-timeout check the DTLS 1.2 client has received short feedback and retains its earlier budget. |
| [Rfc6347PathMtuStaleQuote.test](protocol/dtls/Rfc6347PathMtuStaleQuote.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | At the post-timeout check the DTLS 1.2 client has received delayed feedback and retains its earlier budget. |
| [Rfc6347ReassemblyLimit.test](protocol/dtls/Rfc6347ReassemblyLimit.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A 4006-byte DTLS 1.2 Certificate fails with reassembly budgets of 1000 and 4005 bytes. Both peers establish at 4006 bytes. |
| [Rfc6347Recovery.test](protocol/dtls/Rfc6347Recovery.test) | Baseline | Regression | 0 | 1 | 0 | Handshake recovery after lost cookie challenge preserves processing counts. |
| [Rfc6347RecoveryCcsReorder.test](protocol/dtls/Rfc6347RecoveryCcsReorder.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Handshake recovery after 150 ms CCS delay preserves processing counts. |
| [Rfc6347RecoveryCertificate.test](protocol/dtls/Rfc6347RecoveryCertificate.test) | Baseline | Regression | 0 | 1 | 0 | Handshake recovery after third certificate fragment loss preserves processing counts. |
| [Rfc6347RecoveryCertificateNoCookie.test](protocol/dtls/Rfc6347RecoveryCertificateNoCookie.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Handshake recovery after third certificate fragment loss without cookies preserves processing counts. |
| [Rfc6347RecoveryServerFlight.test](protocol/dtls/Rfc6347RecoveryServerFlight.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Handshake recovery with loss rules for the first ServerHello and ServerHelloDone preserves processing counts. |
| [Rfc6347Renegotiation.test](protocol/dtls/Rfc6347Renegotiation.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the tested DTLS 1.2 PSK association, the server declines a modeled post-handshake ClientHello by sending a warning-level no_renegotiation alert. |
| [Rfc6347Replay.test](protocol/dtls/Rfc6347Replay.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The receiver delivers marker 1 once by the checkpoint in a DTLS 1.2 run configured with a prompt copy and a delayed copy of its application record. |
| [Rfc6347Resumption.test](protocol/dtls/Rfc6347Resumption.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the DTLS 1.2 PSK case configured for session tickets, both peers report the reopened association as resumed. The aggregate record counts match the sampled message types in one full and one abbreviated exchange with ticket renewal. |
| [Rfc6347ResumptionCacheAfterFinished.test](protocol/dtls/Rfc6347ResumptionCacheAfterFinished.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The retry after an incomplete handshake offers an empty ticket extension. |
| [Rfc6347ResumptionCertificate.test](protocol/dtls/Rfc6347ResumptionCertificate.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the ticket-enabled DTLS 1.2 certificate scenario, the peers report a resumed second association, and the observed packets containing NewSessionTicket have an epoch-zero legacy record header. |
| [Rfc6347ResumptionCertificateSessionId.test](protocol/dtls/Rfc6347ResumptionCertificateSessionId.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the configured DTLS 1.2 mutual-certificate reconnect with tickets disabled, both peers report resumption and the two exchanges have the sampled message counts expected for an abbreviated second handshake. |
| [Rfc6347ResumptionClientCrash.test](protocol/dtls/Rfc6347ResumptionClientCrash.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | After a client crash during resumed final-flight loss, the restarted client opens a full association without offering a stored session. |
| [Rfc6347ResumptionClientStop.test](protocol/dtls/Rfc6347ResumptionClientStop.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | After a client stop during resumed final-flight loss, the restarted client opens a full association without offering a stored session. |
| [Rfc6347ResumptionCrossVersionLegacyTicket.test](protocol/dtls/Rfc6347ResumptionCrossVersionLegacyTicket.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The dual-version server receives the DTLS 1.2 ticket in the 1.3 retry’s first PSK identity. The retry client sees a Certificate and both peers report full setup. |
| [Rfc6347ResumptionCrossVersionModernTicket.test](protocol/dtls/Rfc6347ResumptionCrossVersionModernTicket.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The dual-version server receives the DTLS 1.3 ticket in the 1.2 retry’s session ticket extension. The retry client sees a Certificate and both peers report full setup. |
| [Rfc6347ResumptionEarlyRefused.test](protocol/dtls/Rfc6347ResumptionEarlyRefused.test) | Baseline | Regression | 0 | 1 | 0 | Early data is refused while legacy resumption succeeds. |
| [Rfc6347ResumptionEviction.test](protocol/dtls/Rfc6347ResumptionEviction.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Reusing the first ticket after renewal requires full setup. |
| [Rfc6347ResumptionExpiry.test](protocol/dtls/Rfc6347ResumptionExpiry.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A resumption request after 1.1 s in this ticket-enabled run uses a full handshake. |
| [Rfc6347ResumptionFinalRetention.test](protocol/dtls/Rfc6347ResumptionFinalRetention.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The tested DTLS 1.2 PSK resumption recovers from prolonged loss of the client Finished. |
| [Rfc6347ResumptionIncompatibleOffer.test](protocol/dtls/Rfc6347ResumptionIncompatibleOffer.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Changing the resumed offer to suite 0x00a8 prevents establishment. |
| [Rfc6347ResumptionInvalidTicketWithSessionId.test](protocol/dtls/Rfc6347ResumptionInvalidTicketWithSessionId.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A session ID resumes with an empty ticket and yields full setup alongside a one-byte invalid ticket. |
| [Rfc6347ResumptionLoss.test](protocol/dtls/Rfc6347ResumptionLoss.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The repeated DTLS 1.2 renewal keeps the handshake message sequence and ticket bytes but changes the epoch-zero record number. |
| [Rfc6347ResumptionMalformedTicket.test](protocol/dtls/Rfc6347ResumptionMalformedTicket.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A client error follows receipt of a ticket with an extra array byte. Injecting those same 17 bytes into the retry leads to a full handshake. |
| [Rfc6347ResumptionServerLifecycle.test](protocol/dtls/Rfc6347ResumptionServerLifecycle.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | After each scripted server restart the client offers the preceding ticket and establishes without resuming. |
| [Rfc6347ResumptionSessionId.test](protocol/dtls/Rfc6347ResumptionSessionId.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The server echoes the original session ID offered on reconnect. After the resumed ServerHello, server then client each send ChangeCipherSpec followed by Finished. |
| [Rfc6347ResumptionSessionIdExpiry.test](protocol/dtls/Rfc6347ResumptionSessionIdExpiry.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A 1.1 s session-ID retry performs a full exchange. |
| [Rfc6347ResumptionSharedVersions.test](protocol/dtls/Rfc6347ResumptionSharedVersions.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Resuming the legacy peer preserves a second association. |
| [Rfc6347ResumptionUnknownTicket.test](protocol/dtls/Rfc6347ResumptionUnknownTicket.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The original ticket resumes the DTLS 1.2 session. Changing the first byte’s high bit leads to a full handshake instead. |
| [Rfc6347ResumptionUnsupportedExtension.test](protocol/dtls/Rfc6347ResumptionUnsupportedExtension.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The DTLS 1.2 PSK client reports alert description 110 and an error without establishing after extension 0x1234 is appended to the first ServerHello. |
| [Rfc6347RetryParameters.test](protocol/dtls/Rfc6347RetryParameters.test) | gpt-6.2-sol | Mixed | 2 | 1 | 0 | After receiving HelloVerifyRequest from the DTLS 1.2-only server, both the dual-version PSK client and the DTLS 1.2-only PSK client retain the initial ClientHello version, random, session ID, ordered cipher suites and compression methods. |
| [Rfc6347SharedVersions.test](protocol/dtls/Rfc6347SharedVersions.test) | Baseline | Regression | 0 | 1 | 0 | Closing the legacy client leaves its neighbor usable. |
| [Rfc8422PointFormatErrors.test](protocol/dtls/Rfc8422PointFormatErrors.test) | gpt-6.2-sol | Regression | 0 | 2 | 0 | In the DTLS 1.2 certificate fixture both receivers emit a typed fatal decode_error when the peer's point-format vector declares two entries but carries one. |
| [Rfc8422PointFormats.test](protocol/dtls/Rfc8422PointFormats.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | With group 23 and only point format 1 in the edited ClientHello, the DTLS 1.2 server emits fatal illegal_parameter and has no observed acceptance or establishment at the check. |
| [Rfc9146ConnectionId.test](protocol/dtls/Rfc9146ConnectionId.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | In the PSK with connection IDs profile, observed epoch-one application sends carry outer type 25, an eight-byte CID and inner type 23. |
| [Rfc9146ConnectionIdApiBounds.test](protocol/dtls/Rfc9146ConnectionIdApiBounds.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The legacy API refuses the selected modern operations and reports an error at the record limit. |
| [Rfc9146ConnectionIdCertificate.test](protocol/dtls/Rfc9146ConnectionIdCertificate.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | In the server certificate with connection IDs profile, observed epoch-one application sends carry outer type 25, an eight-byte CID and inner type 23. |
| [Rfc9146ConnectionIdClose.test](protocol/dtls/Rfc9146ConnectionIdClose.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the configured CID-enabled DTLS 1.2 association, client-initiated closure sends close_notify in a packet with a CID header and the server reports closure. |
| [Rfc9146ConnectionIdEmptyClient.test](protocol/dtls/Rfc9146ConnectionIdEmptyClient.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the tested DTLS 1.2 PSK exchange with the client configured to decline an inbound CID, the required client-to-server application record uses a CID header and the required server-to-client application record uses the legacy nonzero-epoch header. |
| [Rfc9146ConnectionIdEmptyServer.test](protocol/dtls/Rfc9146ConnectionIdEmptyServer.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the tested DTLS 1.2 exchange with inbound CID disabled at the server, the observed client application send uses a legacy record header and the observed server application send uses a CID record header. |
| [Rfc9146ConnectionIdExhaustion.test](protocol/dtls/Rfc9146ConnectionIdExhaustion.test) | Baseline | Regression | 0 | 1 | 0 | CID exhaustion leaves admission state reusable. |
| [Rfc9146ConnectionIdFatal.test](protocol/dtls/Rfc9146ConnectionIdFatal.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the established CID-enabled DTLS 1.2 case exercised, the server's outbound packet containing the modeled fatal alert also contains an epoch-one CID record header. |
| [Rfc9146ConnectionIdInnerLimit.test](protocol/dtls/Rfc9146ConnectionIdInnerLimit.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the configured DTLS 1.2 CID case, the 16384-byte inner plaintext limit leaves 16383 application bytes when the inner content type is the only overhead inside that plaintext. |
| [Rfc9146ConnectionIdInnerType.test](protocol/dtls/Rfc9146ConnectionIdInnerType.test) | Baseline | Regression | 0 | 1 | 0 | Unsupported inner type 26 is dropped. |
| [Rfc9146ConnectionIdLifecycle.test](protocol/dtls/Rfc9146ConnectionIdLifecycle.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | New server openings after stop and crash use distinct identifiers. |
| [Rfc9146ConnectionIdMissing.test](protocol/dtls/Rfc9146ConnectionIdMissing.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the tested DTLS 1.2 PSK association, the server discards a legacy application record received when it expects a nonzero CID. |
| [Rfc9146ConnectionIdPeerLength.test](protocol/dtls/Rfc9146ConnectionIdPeerLength.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | Client Finished uses the peer-selected three-byte ID. |
| [Rfc9146ConnectionIdRenegotiation.test](protocol/dtls/Rfc9146ConnectionIdRenegotiation.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The DTLS 1.2 server sends warning no_renegotiation when it receives the post-handshake ClientHello in this CID scenario. |
| [Rfc9146ConnectionIdResumption.test](protocol/dtls/Rfc9146ConnectionIdResumption.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Resumption replaces identifiers in both directions. |
| [Rfc9146ConnectionIdTags.test](protocol/dtls/Rfc9146ConnectionIdTags.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Creation-time metadata moves with the protected payload. |
| [Rfc9146ConnectionIdUnknown.test](protocol/dtls/Rfc9146ConnectionIdUnknown.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In this established DTLS 1.2 exchange, the receiver discards the application record with the altered CID and delivers the following valid record. |
| [Rfc9146ConnectionIdWrongVersion.test](protocol/dtls/Rfc9146ConnectionIdWrongVersion.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | In the mixed-version PSK run, replacing the CID in the first DTLS 1.2 application record with the captured DTLS 1.3 CID results in a server drop signal and no delivery of that marker. Later markers from both clients are delivered on distinct handles. |
| [Rfc9146Migration.test](protocol/dtls/Rfc9146Migration.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Port translation changes the return destination only after validation. |
| [Rfc9146MigrationCompeting.test](protocol/dtls/Rfc9146MigrationCompeting.test) | Baseline | Regression | 0 | 1 | 0 | The first candidate retains priority over a competing source. |
| [Rfc9146MigrationFreshResponse.test](protocol/dtls/Rfc9146MigrationFreshResponse.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the tested DTLS 1.2 CID port migration, server application traffic still targets the original port after an overtaken heartbeat reply and targets the new port after path confirmation. |
| [Rfc9146MigrationIpv6.test](protocol/dtls/Rfc9146MigrationIpv6.test) | Baseline | Regression | 0 | 1 | 0 | The existing handle migrates to 2001:db8:2::1 after rejecting an invalid address. |
| [Rfc9146MigrationNoPermission.test](protocol/dtls/Rfc9146MigrationNoPermission.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the tested DTLS 1.2 exchange, the server must pass the valid CID application record from the changed UDP source port to its application even when the record does not trigger a peer address update. |
| [Rfc9146MigrationOldRecord.test](protocol/dtls/Rfc9146MigrationOldRecord.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | After a confirmed port change the server keeps the new destination for its reply despite delayed old-path data. |
| [Rfc9146MigrationRebind.test](protocol/dtls/Rfc9146MigrationRebind.test) | Baseline | Regression | 0 | 1 | 0 | Rebinding preserves pending sends and ignores stale socket closure. |
| [Rfc9146MigrationRebindTimeout.test](protocol/dtls/Rfc9146MigrationRebindTimeout.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A rebind with all replies dropped leaves a failed handle. |
| [Rfc9146MigrationRouted.test](protocol/dtls/Rfc9146MigrationRouted.test) | Baseline | Regression | 0 | 1 | 0 | The existing handle migrates to 10.0.2.1 after rejecting an invalid address. |
| [Rfc9147AckQueuedReceive.test](protocol/dtls/Rfc9147AckQueuedReceive.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A Certificate arrives and an ACK leaves after a retry signal in the slow-output scenario. |
| [Rfc9147AggregateReassembly.test](protocol/dtls/Rfc9147AggregateReassembly.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Two incomplete ClientHellos produce overlapping reassembly charges. |
| [Rfc9147AlertDisposition.test](protocol/dtls/Rfc9147AlertDisposition.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The receiving DTLS 1.3 client treats handshake_failure as fatal despite the legacy warning level and rejects the next local application send on that association. |
| [Rfc9147AlgorithmFragmentation.test](protocol/dtls/Rfc9147AlgorithmFragmentation.test) | gpt-6.2-sol | Mixed | 2 | 1 | 0 | Each server Finished carries verify_data of the length selected by the observed suite hash. |
| [Rfc9147AlgorithmProfileCosts.test](protocol/dtls/Rfc9147AlgorithmProfileCosts.test) | Baseline | Regression | 0 | 1 | 0 | AES-256 profile costs serialize each direction independently. |
| [Rfc9147AlgorithmProfiles.test](protocol/dtls/Rfc9147AlgorithmProfiles.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | Each server Finished carries verify_data of the length selected by the observed suite hash. |
| [Rfc9147AlgorithmRetrySelection.test](protocol/dtls/Rfc9147AlgorithmRetrySelection.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Changing a retry offer from selected 0x1301 to 0x1303 prevents opening. |
| [Rfc9147AlgorithmUpdateCosts.test](protocol/dtls/Rfc9147AlgorithmUpdateCosts.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Two renumbered update copies appear in acknowledgements while the fixture counts one 30 ms charge. |
| [Rfc9147AmplificationIsolation.test](protocol/dtls/Rfc9147AmplificationIsolation.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The second peer establishes while the first peer is prevented from progressing. |
| [Rfc9147AmplificationLimit.test](protocol/dtls/Rfc9147AmplificationLimit.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the cookie-disabled certificate case, cumulative observed server DTLS output stays at or below three times the initial ClientHello packet length over the two-second observation window. |
| [Rfc9147ApplicationDatagrams.test](protocol/dtls/Rfc9147ApplicationDatagrams.test) | Baseline | Regression | 0 | 1 | 0 | Application loss and invalid sends preserve subsequent delivery. |
| [Rfc9147ApplicationReordering.test](protocol/dtls/Rfc9147ApplicationReordering.test) | Baseline | Regression | 0 | 1 | 0 | Application delivery follows arrival order. |
| [Rfc9147AssociationIsolation.test](protocol/dtls/Rfc9147AssociationIsolation.test) | Baseline | Regression | 0 | 1 | 0 | Concurrent clients receive distinct associations. |
| [Rfc9147AssociationLimit.test](protocol/dtls/Rfc9147AssociationLimit.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The DTLS 1.3 server with a one-association limit keeps the first connection usable after the second client reports an error. |
| [Rfc9147ClientAuthentication.test](protocol/dtls/Rfc9147ClientAuthentication.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In this initial certificate-profile handshake, the client transmits Certificate and then CertificateVerify after the server transmits CertificateRequest. |
| [Rfc9147ClientHello.test](protocol/dtls/Rfc9147ClientHello.test) | gpt-6.1-terra | Regression | 0 | 1 | 0 | The first offer carries the configured framing and timing. |
| [Rfc9147ClientHelloCompression.test](protocol/dtls/Rfc9147ClientHelloCompression.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The server emits illegal_parameter for a DTLS 1.3 ClientHello whose legacy compression vector contains only method 1. |
| [Rfc9147Close.test](protocol/dtls/Rfc9147Close.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | An established client emits close_notify and reports local closure when the link tap is configured to drop its first alert. |
| [Rfc9147CloseBoundary.test](protocol/dtls/Rfc9147CloseBoundary.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Neither delayed copy adds an application delivery after the receiver reports closure in this run. |
| [Rfc9147CloseDeadline.test](protocol/dtls/Rfc9147CloseDeadline.test) | Baseline | Regression | 0 | 1 | 0 | Delayed close service expires once. |
| [Rfc9147CloseDelivered.test](protocol/dtls/Rfc9147CloseDelivered.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Close notification ends remote sends. |
| [Rfc9147CoalescedAmplification.test](protocol/dtls/Rfc9147CoalescedAmplification.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | With cookies disabled, cumulative server DTLS output stays at or below three times the bytes of the single datagram carrying two identical ClientHello records in this certificate-handshake case. |
| [Rfc9147ConnectionId.test](protocol/dtls/Rfc9147ConnectionId.test) | Baseline | Regression | 0 | 1 | 0 | Five CID configurations enforce directional capacity. |
| [Rfc9147ConnectionIdEarlyBudget.test](protocol/dtls/Rfc9147ConnectionIdEarlyBudget.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | An accepted early send reports a header budget error and no epoch-1 application handoff is observed. |
| [Rfc9147ConnectionIdEarlyData.test](protocol/dtls/Rfc9147ConnectionIdEarlyData.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | After resumption each of two ordinary application records carries the receive CID advertised by its destination. |
| [Rfc9147ConnectionIdInvalid.test](protocol/dtls/Rfc9147ConnectionIdInvalid.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | For four modeled CID faults, the server drops the altered application records and subsequently delivers application records with their original CIDs carrying the same sequence-number fields across the two client associations. |
| [Rfc9147ConnectionIdLifecycle.test](protocol/dtls/Rfc9147ConnectionIdLifecycle.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Server restart replaces both tickets and identifiers. |
| [Rfc9147ConnectionIdMalformedOffer.test](protocol/dtls/Rfc9147ConnectionIdMalformedOffer.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The server emits decode_error (50) for the tested ClientHello with a truncated connection_id vector. |
| [Rfc9147ConnectionIdReuse.test](protocol/dtls/Rfc9147ConnectionIdReuse.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | An old Finished copy is dropped after tuple reuse. |
| [Rfc9147ConnectionIdUnsolicited.test](protocol/dtls/Rfc9147ConnectionIdUnsolicited.test) | Baseline | Regression | 0 | 1 | 0 | An unsolicited CID selection prevents setup. |
| [Rfc9147ConnectionIdUpdate.test](protocol/dtls/Rfc9147ConnectionIdUpdate.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the scripted CID exchange, the client uses the advertised immediate CID on its next application record. |
| [Rfc9147ConnectionIdUpdateConflict.test](protocol/dtls/Rfc9147ConnectionIdUpdateConflict.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The application record following a one-ID cid_immediate update carries the supplied ID. |
| [Rfc9147ConnectionIdUpdateExcessive.test](protocol/dtls/Rfc9147ConnectionIdUpdateExcessive.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The three-request burst produces alert 52 and one excessive-request error. |
| [Rfc9147ConnectionIdUpdateFragments.test](protocol/dtls/Rfc9147ConnectionIdUpdateFragments.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | At a configured 48-byte UDP payload limit, a fragmented NewConnectionId update can complete when the tap drops the second matching sender packet. |
| [Rfc9147ConnectionIdUpdateInputCost.test](protocol/dtls/Rfc9147ConnectionIdUpdateInputCost.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Renumbered CID update copies receive acknowledgements without repeated service. |
| [Rfc9147ConnectionIdUpdateInvalidUsage.test](protocol/dtls/Rfc9147ConnectionIdUpdateInvalidUsage.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | After receiving a NewConnectionId with usage 2 with an eight-byte CID, the client emits a fatal illegal_parameter alert. |
| [Rfc9147ConnectionIdUpdateLateFulfillment.test](protocol/dtls/Rfc9147ConnectionIdUpdateLateFulfillment.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | An ACK for the first RequestConnectionId does not permit a second request while fulfillment is outstanding. |
| [Rfc9147ConnectionIdUpdateMalformedVector.test](protocol/dtls/Rfc9147ConnectionIdUpdateMalformedVector.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | After receiving a NewConnectionId with a length of 200 for a CID with only eight bytes available, the client emits a fatal decode_error alert. |
| [Rfc9147ConnectionIdUpdateOverlap.test](protocol/dtls/Rfc9147ConnectionIdUpdateOverlap.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Ticket arrivals and a CID change accompany an admitted KeyUpdate and new-epoch data. |
| [Rfc9147ConnectionIdUpdateRequestTimeout.test](protocol/dtls/Rfc9147ConnectionIdUpdateRequestTimeout.test) | Baseline | Regression | 0 | 1 | 0 | Losing CID requests causes a nonfatal timeout. |
| [Rfc9147ConnectionIdUpdateTimeout.test](protocol/dtls/Rfc9147ConnectionIdUpdateTimeout.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | In the configured ACK-loss scenario a CID exchange times out and subsequent CID operations fail. |
| [Rfc9147ConnectionIdUpdateUnfulfilled.test](protocol/dtls/Rfc9147ConnectionIdUpdateUnfulfilled.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | An ACK for the first RequestConnectionId does not permit a second request while fulfillment is outstanding. |
| [Rfc9147ConnectionIdUpdateUnnegotiated.test](protocol/dtls/Rfc9147ConnectionIdUpdateUnnegotiated.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | With CIDs disabled and a tap configured to retag a server KeyUpdate as RequestConnectionId, the client emits unexpected_message. |
| [Rfc9147ConnectionIdUpdateZeroResponse.test](protocol/dtls/Rfc9147ConnectionIdUpdateZeroResponse.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Empty replacement vectors cannot activate a spare. |
| [Rfc9147CookieExpired.test](protocol/dtls/Rfc9147CookieExpired.test) | gpt-6.2-sol | Mixed | 2 | 1 | 0 | The client returns the complete cookie from HelloRetryRequest in its next ClientHello. |
| [Rfc9147CookieKeyShareRetry.test](protocol/dtls/Rfc9147CookieKeyShareRetry.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the configured empty-initial-share exchange, after the server sends a hello carrying cookie and key_share, the next client hello carries both extensions and has an empty legacy_cookie. |
| [Rfc9147CookieMissing.test](protocol/dtls/Rfc9147CookieMissing.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A cookie-free retry is followed by client alert 10. |
| [Rfc9147CookieRetry.test](protocol/dtls/Rfc9147CookieRetry.test) | Baseline | Regression | 0 | 1 | 0 | A cookie exchange defers acceptance. |
| [Rfc9147CookieWrongRandom.test](protocol/dtls/Rfc9147CookieWrongRandom.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the configured exchange, the server rejects the second ClientHello after one bit of its random field is flipped. |
| [Rfc9147CookieWrongSource.test](protocol/dtls/Rfc9147CookieWrongSource.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Retry with source port 4499 fails. |
| [Rfc9147DeadlineBeforeHandoff.test](protocol/dtls/Rfc9147DeadlineBeforeHandoff.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The DTLS 1.3 client times out before its delayed first send. No client lower send or handshake retry signal appears in the monitored interval. |
| [Rfc9147DuplicatePlaintextCost.test](protocol/dtls/Rfc9147DuplicatePlaintextCost.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | With duplicate plaintext messages the input service totals remain three server samples and four client samples. |
| [Rfc9147EarlyData.test](protocol/dtls/Rfc9147EarlyData.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the tested resumption, the first client application record has epoch bits 1 and the server delivers the early marker once with duplication configured. |
| [Rfc9147EarlyDataBeforeHello.test](protocol/dtls/Rfc9147EarlyDataBeforeHello.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The client reports early admission but the server shows no early marker for the record before the next ClientHello at server input. |
| [Rfc9147EarlyDataChangedSuite.test](protocol/dtls/Rfc9147EarlyDataChangedSuite.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | For the issued 0x1301 ticket, selecting 0x1303 on resumption excludes early_data from EncryptedExtensions. No early marker reaches the server driver by the delivery checkpoint. |
| [Rfc9147EarlyDataExpired.test](protocol/dtls/Rfc9147EarlyDataExpired.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The reconnect after the configured ticket lifetime is full and delivers no early marker. |
| [Rfc9147EarlyDataFailedAttempt.test](protocol/dtls/Rfc9147EarlyDataFailedAttempt.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Only the aborted reconnect delivers early data. The next reconnect resumes and delivers ordinary data. |
| [Rfc9147EarlyDataHrr.test](protocol/dtls/Rfc9147EarlyDataHrr.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | After a HelloRetryRequest the second ClientHello echoes the cookie and omits the original early_data indication. |
| [Rfc9147EarlyDataLate.test](protocol/dtls/Rfc9147EarlyDataLate.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The client reports early admission but the server shows no early marker for the record after Finished and ordinary delivery. |
| [Rfc9147EarlyDataLoss.test](protocol/dtls/Rfc9147EarlyDataLoss.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The client reports early admission but the server shows no early marker for the record with a drop at the tap. |
| [Rfc9147EarlyDataNoAllowance.test](protocol/dtls/Rfc9147EarlyDataNoAllowance.test) | Baseline | Regression | 0 | 1 | 0 | Zero allowance suppresses early output delivery. |
| [Rfc9147EarlyDataPeerLimit.test](protocol/dtls/Rfc9147EarlyDataPeerLimit.test) | Baseline | Regression | 0 | 1 | 0 | An oversized early record affects only its connection. |
| [Rfc9147EarlyDataQueuedBoundary.test](protocol/dtls/Rfc9147EarlyDataQueuedBoundary.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The second early attempt precedes Finished output and the send error follows that output. |
| [Rfc9147EarlyDataReplay.test](protocol/dtls/Rfc9147EarlyDataReplay.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Both reconnects resume, with early data delivered only on the first. |
| [Rfc9147EarlyPeerFinished.test](protocol/dtls/Rfc9147EarlyPeerFinished.test) | Baseline | Regression | 0 | 1 | 0 | An injected peer Finished cannot establish before local handoff. |
| [Rfc9147EmptyCookieExtension.test](protocol/dtls/Rfc9147EmptyCookieExtension.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | A present Cookie vector of length zero is malformed and the tested server rejects that retry before reporting acceptance or establishment. |
| [Rfc9147EpochAliasFinalAck.test](protocol/dtls/Rfc9147EpochAliasFinalAck.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In this exchange, no further client Finished is sent during the five seconds after receipt of a protected ACK naming an epoch-2 record. |
| [Rfc9147EstablishmentReassemblyRelease.test](protocol/dtls/Rfc9147EstablishmentReassemblyRelease.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The partial reassembly reservation persists until Finished input and returns to zero near establishment. |
| [Rfc9147FatalDuringClose.test](protocol/dtls/Rfc9147FatalDuringClose.test) | Baseline | Regression | 0 | 1 | 0 | An incoming failure cancels a queued close. |
| [Rfc9147FinalAckLoss.test](protocol/dtls/Rfc9147FinalAckLoss.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the configured final-ACK loss run, the client sends another Finished with a different record sequence number, followed by a server ACK. |
| [Rfc9147FinalAckRetention.test](protocol/dtls/Rfc9147FinalAckRetention.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Two late Finished inputs have different acknowledgement outcomes in equal observation windows. |
| [Rfc9147FinishedLength.test](protocol/dtls/Rfc9147FinishedLength.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In this simulated handshake, the server sends decode_error after receiving the client Finished replaced with a 31-byte body. |
| [Rfc9147FinishedUpdateOverlap.test](protocol/dtls/Rfc9147FinishedUpdateOverlap.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | When the first client Finished is lost, the client Finished observed after the server drop signal uses the original epoch bits and the server emits no ACK naming epoch 3 and the observed early KeyUpdate header number before establishing. |
| [Rfc9147FirstArrivalDeadline.test](protocol/dtls/Rfc9147FirstArrivalDeadline.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A ClientHello arriving one nanosecond before the first peer deadline waits until the deadline for the server response. A ClientHello arriving one nanosecond after gets an immediate response. |
| [Rfc9147ForbiddenRetryPsk.test](protocol/dtls/Rfc9147ForbiddenRetryPsk.test) | gpt-6.2-sol | Supported | 2 | 0 | 0 | The client sends fatal illegal_parameter (47) for an offered pre_shared_key misplaced in HelloRetryRequest. |
| [Rfc9147FragmentConflict.test](protocol/dtls/Rfc9147FragmentConflict.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In this simulated Certificate-fragment case, the client responds to a conflicting overlap with illegal_parameter and reports a handshake error, matching the receiver recommendation. |
| [Rfc9147FragmentInconsistentLength.test](protocol/dtls/Rfc9147FragmentInconsistentLength.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the tested certificate handshake, the client reports an error without establishing when a noninitial Certificate fragment advertises a total one byte larger than the first observed Certificate header. |
| [Rfc9147FragmentOutOfRange.test](protocol/dtls/Rfc9147FragmentOutOfRange.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | An offset at the message end permits later recovery. |
| [Rfc9147FragmentReassembly.test](protocol/dtls/Rfc9147FragmentReassembly.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The certificate-profile handshake establishes at both endpoints when the first server Certificate header reports a partial fragment. |
| [Rfc9147FullDuplexCosts.test](protocol/dtls/Rfc9147FullDuplexCosts.test) | Baseline | Regression | 0 | 1 | 0 | Configured protection costs serialize each direction independently. |
| [Rfc9147HalfOpenFragmentConflict.test](protocol/dtls/Rfc9147HalfOpenFragmentConflict.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In this cookie-disabled same-quartet restart with conflicting ClientHello copies, the server’s original handle still delivers application data after an illegal_parameter alert. |
| [Rfc9147HalfOpenFragmentNumbers.test](protocol/dtls/Rfc9147HalfOpenFragmentNumbers.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | Server plaintext records inspected during the duplicate ClientHello fragment scenario use distinct sequence numbers. |
| [Rfc9147HalfOpenLimit.test](protocol/dtls/Rfc9147HalfOpenLimit.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | With a one-candidate limit a later client establishes after the second client fails. |
| [Rfc9147Handshake.test](protocol/dtls/Rfc9147Handshake.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | PSK and certificate handshakes coexist. |
| [Rfc9147HandshakeBackoff.test](protocol/dtls/Rfc9147HandshakeBackoff.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The DTLS 1.3 client follows the recommended exponential backoff in the configured loss case, with a 60-second cap. |
| [Rfc9147HandshakeDeadline.test](protocol/dtls/Rfc9147HandshakeDeadline.test) | Baseline | Regression | 0 | 1 | 0 | Blocking the hello causes deadline expiry. |
| [Rfc9147HandshakeLoss.test](protocol/dtls/Rfc9147HandshakeLoss.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | With the first client UDP frame on ports 4434 to 4433 selected for loss, the next observed ClientHello has a different plaintext record sequence number, epoch 0 and handshake message_seq 0. |
| [Rfc9147Heartbeat.test](protocol/dtls/Rfc9147Heartbeat.test) | Baseline | Regression | 0 | 1 | 0 | The full-size heartbeat echoes its token at the modeled delay. |
| [Rfc9147HeartbeatAdmission.test](protocol/dtls/Rfc9147HeartbeatAdmission.test) | Baseline | Regression | 0 | 1 | 0 | Refused probe output does not block the next probe. |
| [Rfc9147HeartbeatInvalidOffer.test](protocol/dtls/Rfc9147HeartbeatInvalidOffer.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The server must send an illegal_parameter alert for the unknown Heartbeat mode 3 in the tested ClientHello offer. |
| [Rfc9147HeartbeatInvalidSelection.test](protocol/dtls/Rfc9147HeartbeatInvalidSelection.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The client responds with illegal_parameter to heartbeat mode 3 in the server EncryptedExtensions. |
| [Rfc9147HeartbeatIsolation.test](protocol/dtls/Rfc9147HeartbeatIsolation.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A second association exchanges markers through the shared server both before and after the first client reports heartbeat timeout. |
| [Rfc9147HeartbeatLifecycle.test](protocol/dtls/Rfc9147HeartbeatLifecycle.test) | Baseline | Regression | 0 | 1 | 0 | Closure cancels a pending heartbeat. |
| [Rfc9147HeartbeatMalformedLength.test](protocol/dtls/Rfc9147HeartbeatMalformedLength.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the tested probe, the first HeartbeatRequest declares 65,535 payload bytes and there is no additional typed HeartbeatResponse across the two observed requests. |
| [Rfc9147HeartbeatPermissions.test](protocol/dtls/Rfc9147HeartbeatPermissions.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Directional permissions gate probe admission. |
| [Rfc9147HeartbeatQueuedExpiry.test](protocol/dtls/Rfc9147HeartbeatQueuedExpiry.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | After timeout the second request carries a distinct payload and its echo precedes success. |
| [Rfc9147HeartbeatResumption.test](protocol/dtls/Rfc9147HeartbeatResumption.test) | Baseline | Regression | 0 | 1 | 0 | Probing remains usable after early-data resumption. |
| [Rfc9147HeartbeatTimeout.test](protocol/dtls/Rfc9147HeartbeatTimeout.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Lost replies cause bounded retries without closing data service. |
| [Rfc9147HeartbeatUnsolicited.test](protocol/dtls/Rfc9147HeartbeatUnsolicited.test) | Baseline | Regression | 0 | 1 | 0 | An extra heartbeat reply has no second result. |
| [Rfc9147HeartbeatWrongResponse.test](protocol/dtls/Rfc9147HeartbeatWrongResponse.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | With the first heartbeat response payload changed in transit, the established client reports no probe result for 500 ms and succeeds after a second request and response. |
| [Rfc9147HeldFinished.test](protocol/dtls/Rfc9147HeldFinished.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the delayed client Finished case, the server does not deliver the early application marker through establishment and delivers it when a later copy arrives. |
| [Rfc9147IdenticalOverlap.test](protocol/dtls/Rfc9147IdenticalOverlap.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The certificate handshake completes with an identical copy of the first matching server Certificate fragment sent under a different record sequence number, and the client acknowledges the copy in this run. |
| [Rfc9147ImplicitLength.test](protocol/dtls/Rfc9147ImplicitLength.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The server accepts the omitted length form of the unified header for one application record and delivers all 32 bytes. |
| [Rfc9147InflatedClientHello.test](protocol/dtls/Rfc9147InflatedClientHello.test) | Baseline | Regression | 0 | 1 | 0 | An inflated hello body fails before admission. |
| [Rfc9147InnerPadding.test](protocol/dtls/Rfc9147InnerPadding.test) | Baseline | Regression | 0 | 1 | 0 | Inner padding limits preserve later record reuse. |
| [Rfc9147InputQueueLimit.test](protocol/dtls/Rfc9147InputQueueLimit.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | At the configured input limit, only the first of two 1177-byte payloads delivers, while two smaller payloads both deliver. |
| [Rfc9147InvalidRecord.test](protocol/dtls/Rfc9147InvalidRecord.test) | Baseline | Regression | 0 | 1 | 0 | An invalid epoch avoids input service. |
| [Rfc9147InvalidRecordTimer.test](protocol/dtls/Rfc9147InvalidRecordTimer.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | With the ClientHello traffic dropped, injecting the tested truncated epoch-0 record does not postpone the client retransmission beyond its expected window. |
| [Rfc9147Ipv6.test](protocol/dtls/Rfc9147Ipv6.test) | Baseline | Regression | 0 | 1 | 0 | IPv6 endpoints can exchange application data. |
| [Rfc9147KeyUpdate.test](protocol/dtls/Rfc9147KeyUpdate.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | Under the configured ACK-drop rule, the client repeats KeyUpdate with unchanged epoch bits before an observed server ACK and an application record with the next epoch's bit pattern. |
| [Rfc9147KeyUpdateAutomatic.test](protocol/dtls/Rfc9147KeyUpdateAutomatic.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Automatic updates occur after setup. |
| [Rfc9147KeyUpdateBusy.test](protocol/dtls/Rfc9147KeyUpdateBusy.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Busy update rejection preserves backoff. |
| [Rfc9147KeyUpdateEmptyFragment.test](protocol/dtls/Rfc9147KeyUpdateEmptyFragment.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The server skips the damaged record in its ACKs and acknowledges a distinct KeyUpdate retry. |
| [Rfc9147KeyUpdateImpossibleLength.test](protocol/dtls/Rfc9147KeyUpdateImpossibleLength.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The server acknowledges the complete KeyUpdate retry with the matching epoch and record number. |
| [Rfc9147KeyUpdateImpossibleOffset.test](protocol/dtls/Rfc9147KeyUpdateImpossibleOffset.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The server acknowledges the complete KeyUpdate retry with the matching epoch and record number. |
| [Rfc9147KeyUpdateInputCost.test](protocol/dtls/Rfc9147KeyUpdateInputCost.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Renumbered KeyUpdate copies receive acknowledgements with one 30 ms delay sample in the three-second watch. |
| [Rfc9147KeyUpdateInvalidFlag.test](protocol/dtls/Rfc9147KeyUpdateInvalidFlag.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The DTLS server sends an illegal_parameter alert after receiving a post-handshake KeyUpdate with request_update set to 2. |
| [Rfc9147KeyUpdateOldEpoch.test](protocol/dtls/Rfc9147KeyUpdateOldEpoch.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the tested single-update exchange, the server delivers one delayed pre-update application marker after emitting an ACK with an epoch-3 entry and before the client sends its first post-update marker. |
| [Rfc9147LargeFlight.test](protocol/dtls/Rfc9147LargeFlight.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The certificate-profile exchange observes a timed client ACK followed by further server Certificate output. |
| [Rfc9147LargeRecordHandshake.test](protocol/dtls/Rfc9147LargeRecordHandshake.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | With a configured 20,000-byte server certificate and UDP payload limit, the first observed offset-zero server Certificate fragment reports 16,372 body bytes and a larger total message length. |
| [Rfc9147LaterResponseImplicitAck.test](protocol/dtls/Rfc9147LaterResponseImplicitAck.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The server ACKs the record carrying an out-of-order Finished fragment during the certificate client-authentication handshake. |
| [Rfc9147LegacyCookie.test](protocol/dtls/Rfc9147LegacyCookie.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The modeled DTLS 1.3 server emits illegal_parameter for the tested initial ClientHello with a one-byte legacy_cookie. |
| [Rfc9147MalformedCurrentHandshakeQueued.test](protocol/dtls/Rfc9147MalformedCurrentHandshakeQueued.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The server rejects a repeated application record number after delivering the first valid use once. |
| [Rfc9147MalformedCurrentHandshakeSync.test](protocol/dtls/Rfc9147MalformedCurrentHandshakeSync.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The server rejects a repeated application record number after delivering the first valid use once. |
| [Rfc9147MalformedInner.test](protocol/dtls/Rfc9147MalformedInner.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Invalid inner type cannot consume a future number. |
| [Rfc9147MalformedRetainedHandshakeQueued.test](protocol/dtls/Rfc9147MalformedRetainedHandshakeQueued.test) | Baseline | Regression | 0 | 1 | 0 | Malformed retained handshake bytes permit recovery with queued service. |
| [Rfc9147MalformedRetainedHandshakeSync.test](protocol/dtls/Rfc9147MalformedRetainedHandshakeSync.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Malformed retained handshake bytes permit recovery with zero-delay service. |
| [Rfc9147MalformedRetryShare.test](protocol/dtls/Rfc9147MalformedRetryShare.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The client emits decode_error for the tested HelloRetryRequest with a key_share length of one byte. |
| [Rfc9147Migration.test](protocol/dtls/Rfc9147Migration.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The server changes its ordinary return port after receiving the matching heartbeat response in one modeled rebinding. |
| [Rfc9147MigrationCompeting.test](protocol/dtls/Rfc9147MigrationCompeting.test) | Baseline | Regression | 0 | 1 | 0 | The first candidate retains priority over a competing source. |
| [Rfc9147MigrationFreshResponse.test](protocol/dtls/Rfc9147MigrationFreshResponse.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | An overtaken heartbeat response cannot immediately confirm migration. |
| [Rfc9147MigrationIpv6.test](protocol/dtls/Rfc9147MigrationIpv6.test) | Baseline | Regression | 0 | 1 | 0 | The existing handle migrates to 2001:db8:2::1 after rejecting an invalid address. |
| [Rfc9147MigrationKeyUpdate.test](protocol/dtls/Rfc9147MigrationKeyUpdate.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | An update and port move coexist under ACK loss. |
| [Rfc9147MigrationMalformedRecord.test](protocol/dtls/Rfc9147MigrationMalformedRecord.test) | Baseline | Regression | 0 | 1 | 0 | Malformed translated input cannot establish a path. |
| [Rfc9147MigrationMultihomed.test](protocol/dtls/Rfc9147MigrationMultihomed.test) | Baseline | Regression | 0 | 1 | 0 | Migration moves traffic to the second local interface. |
| [Rfc9147MigrationNoPermission.test](protocol/dtls/Rfc9147MigrationNoPermission.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A record with the denied path’s observed epoch bits and sequence number still delivers on the original port in this run. |
| [Rfc9147MigrationOccupiedPort.test](protocol/dtls/Rfc9147MigrationOccupiedPort.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Rebinding the established client to its driver port 14434 ends the run with a UDP bind conflict on host1. |
| [Rfc9147MigrationOldRecord.test](protocol/dtls/Rfc9147MigrationOldRecord.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | After a confirmed port change the server keeps the new destination for its reply despite delayed old-path data. |
| [Rfc9147MigrationRebind.test](protocol/dtls/Rfc9147MigrationRebind.test) | Baseline | Regression | 0 | 1 | 0 | Rebinding preserves pending sends and ignores stale socket closure. |
| [Rfc9147MigrationRebindMultiple.test](protocol/dtls/Rfc9147MigrationRebindMultiple.test) | Baseline | Regression | 0 | 1 | 0 | A shared client socket rejects rebinding. |
| [Rfc9147MigrationRebindProbe.test](protocol/dtls/Rfc9147MigrationRebindProbe.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | One heartbeat precedes the rebind call. A heartbeat from port 4438 reaches the tap after that call. |
| [Rfc9147MigrationRebindTimeout.test](protocol/dtls/Rfc9147MigrationRebindTimeout.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A rebind with all replies dropped leaves a failed handle. |
| [Rfc9147MigrationRouted.test](protocol/dtls/Rfc9147MigrationRouted.test) | Baseline | Regression | 0 | 1 | 0 | The existing handle migrates to 10.0.2.1 after rejecting an invalid address. |
| [Rfc9147MigrationTimeout.test](protocol/dtls/Rfc9147MigrationTimeout.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The drivers can exchange application data in both directions after a port-change probe times out, with no server path-change callback in the run. |
| [Rfc9147MigrationUnidirectional.test](protocol/dtls/Rfc9147MigrationUnidirectional.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The server changes its ordinary return port after receiving the matching heartbeat response in one modeled rebinding. |
| [Rfc9147MinimumBudgetHandshake.test](protocol/dtls/Rfc9147MinimumBudgetHandshake.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A 40-byte UDP budget supports a fragmented handshake. |
| [Rfc9147MissingCertificateExtensions.test](protocol/dtls/Rfc9147MissingCertificateExtensions.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the certificate-profile case, the server sends missing_extension (109) after receiving the first ClientHello with signature_algorithms removed. At the final check the server driver has observed neither acceptance nor establishment. |
| [Rfc9147MissingKeyShareExtension.test](protocol/dtls/Rfc9147MissingKeyShareExtension.test) | Baseline | Regression | 0 | 1 | 0 | Removing extension 51 prevents acceptance. |
| [Rfc9147ModeledCorruption.test](protocol/dtls/Rfc9147ModeledCorruption.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Only the unmarked marker is delivered through the final snapshot. |
| [Rfc9147Multihomed.test](protocol/dtls/Rfc9147Multihomed.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | One DTLS server reports distinct association handles for two opens from the same client address and port to different server addresses on port 4433. |
| [Rfc9147NegotiationFailure.test](protocol/dtls/Rfc9147NegotiationFailure.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The PSK-only server rejects wrong-peer with fatal handshake_failure (40). The matching inet identity allows both peers to establish. |
| [Rfc9147ObsoletePlainAlert.test](protocol/dtls/Rfc9147ObsoletePlainAlert.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The established DTLS server remains able to deliver application data after one epoch-zero plaintext fatal alert on the same UDP tuple, consistent with the earlier-epoch discard recommendation. |
| [Rfc9147PackedClientHello.test](protocol/dtls/Rfc9147PackedClientHello.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The server accepts the tested initial ClientHello with two contiguous fragments in one plaintext record and the handshake reaches establishment. |
| [Rfc9147PackedClientHelloConflict.test](protocol/dtls/Rfc9147PackedClientHelloConflict.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The server emits illegal_parameter for a ClientHello whose two fragments conflict at offset zero within the same plaintext record. |
| [Rfc9147PackedClientHelloMalformed.test](protocol/dtls/Rfc9147PackedClientHelloMalformed.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The server does not explicitly acknowledge the epoch-0 record containing a ClientHello fragment with a missing body during the three-second guard. |
| [Rfc9147PackedProtectedHandshake.test](protocol/dtls/Rfc9147PackedProtectedHandshake.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the explicit-ACK profile, both endpoints establish when the Finished envelope shares the protected EncryptedExtensions record and matching standalone Finished packets are dropped. |
| [Rfc9147PackedProtectedMalformed.test](protocol/dtls/Rfc9147PackedProtectedMalformed.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The client omits the tested protected record with a truncated trailing Finished from its ACKs during the 3 s observation window. |
| [Rfc9147PartialRetryImplicitAck.test](protocol/dtls/Rfc9147PartialRetryImplicitAck.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The server emits no handshake-retransmission signal during the 1.05 s after receiving the initial fragment of the retry ClientHello in this loss scenario. |
| [Rfc9147PathMtu.test](protocol/dtls/Rfc9147PathMtu.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | In DTLS 1.3 with CID, the client sends the seven IPv4 discovery probes with DF set and without endpoint fragmentation. |
| [Rfc9147PathMtuAuthPause.test](protocol/dtls/Rfc9147PathMtuAuthPause.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | No server probe output or result is observed from the authentication request through the success check. |
| [Rfc9147PathMtuBlackhole.test](protocol/dtls/Rfc9147PathMtuBlackhole.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Forward application output stops between the zero-budget callback and physical MTU restoration. |
| [Rfc9147PathMtuIpv4Hint.test](protocol/dtls/Rfc9147PathMtuIpv4Hint.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | After an IPv4 Packet Too Big message, DTLS 1.3 probes the suggested size and waits for the matching response before raising the application budget. |
| [Rfc9147PathMtuIpv4HintOptions.test](protocol/dtls/Rfc9147PathMtuIpv4HintOptions.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The option-bearing IPv4 probe case leaves the forward application budget at 738 bytes at the Packet Too Big check and subsequently reaches 766 bytes. |
| [Rfc9147PathMtuIpv6.test](protocol/dtls/Rfc9147PathMtuIpv6.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | IPv6 discovery distinguishes the two path directions. |
| [Rfc9147PathMtuIsolation.test](protocol/dtls/Rfc9147PathMtuIsolation.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The second handle reports no budget reduction through the reverse delivery check. |
| [Rfc9147PathMtuLateAck.test](protocol/dtls/Rfc9147PathMtuLateAck.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Authentication succeeds with a delayed ACK after resizing. |
| [Rfc9147PathMtuLifecycle.test](protocol/dtls/Rfc9147PathMtuLifecycle.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Lifecycle changes cancel pending discovery. |
| [Rfc9147PathMtuMigration.test](protocol/dtls/Rfc9147PathMtuMigration.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | After IPv4 migration both endpoints report budgets of 482 then 562 bytes on their original handles, below the original 1170 bytes. |
| [Rfc9147PathMtuOrdinaryQuote.test](protocol/dtls/Rfc9147PathMtuOrdinaryQuote.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The tap sees router feedback after an oversized send with no client size callback for 300 ms. |
| [Rfc9147PathMtuRaise.test](protocol/dtls/Rfc9147PathMtuRaise.test) | Baseline | Regression | 0 | 1 | 0 | Raising the routed limit permits later growth. |
| [Rfc9147PathMtuRouted.test](protocol/dtls/Rfc9147PathMtuRouted.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The routed fixture with ICMP fragmentation-needed filtering reports a forward probe timeout and usable asymmetric DTLS datagram budgets. |
| [Rfc9147PathMtuSearchLoss.test](protocol/dtls/Rfc9147PathMtuSearchLoss.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the configured search, losing the larger probes exhausts the default three-attempt budget and leaves the previous datagram budget in effect at the timeout result. |
| [Rfc9147PathMtuShortQuote.test](protocol/dtls/Rfc9147PathMtuShortQuote.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | At the post-timeout check the DTLS 1.3 client has received short feedback and retains its earlier budget. |
| [Rfc9147PathMtuStaleQuote.test](protocol/dtls/Rfc9147PathMtuStaleQuote.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | At the post-timeout check the DTLS 1.3 client has received delayed feedback and retains its earlier budget. |
| [Rfc9147PathMtuUnsupported.test](protocol/dtls/Rfc9147PathMtuUnsupported.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Unsupported discovery leaves only base capacity. |
| [Rfc9147PeerRequestActiveProtection.test](protocol/dtls/Rfc9147PeerRequestActiveProtection.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | During a peer update the test counts four 20 ms charges and observes the two pending markers after the response ACK. |
| [Rfc9147PeerRequestedUpdate.test](protocol/dtls/Rfc9147PeerRequestedUpdate.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In this overlap scenario, the observed client KeyUpdate response has a different handshake sequence and uses update_not_requested before the observed application-data send and marker delivery. |
| [Rfc9147PendingQueueLimit.test](protocol/dtls/Rfc9147PendingQueueLimit.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A full pending queue produces separate error events after one-byte and empty sends. |
| [Rfc9147PlainAlertLocalIdentity.test](protocol/dtls/Rfc9147PlainAlertLocalIdentity.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the tested pre-ServerHello case, the client completes the handshake after receiving an epoch-zero fatal alert without a CID addressed to a different local IP with the same peer and UDP ports. |
| [Rfc9147PostHandshakeAuth.test](protocol/dtls/Rfc9147PostHandshakeAuth.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | Successive post-handshake requests use distinct contexts. |
| [Rfc9147PostHandshakeAuthAbsentCapability.test](protocol/dtls/Rfc9147PostHandshakeAuthAbsentCapability.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The server refuses a post-handshake authentication request when the client setting is disabled. |
| [Rfc9147PostHandshakeAuthAckLoss.test](protocol/dtls/Rfc9147PostHandshakeAuthAckLoss.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Under ACK loss two authentication requests succeed with six observed 30 ms charges in total. |
| [Rfc9147PostHandshakeAuthClose.test](protocol/dtls/Rfc9147PostHandshakeAuthClose.test) | Baseline | Regression | 0 | 1 | 0 | Closing during a lost response ends the pending request. |
| [Rfc9147PostHandshakeAuthDeadline.test](protocol/dtls/Rfc9147PostHandshakeAuthDeadline.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | With client Certificate responses dropped, both the negative authentication result and the server error occur exactly two seconds after the request action. |
| [Rfc9147PostHandshakeAuthDisabledServer.test](protocol/dtls/Rfc9147PostHandshakeAuthDisabledServer.test) | Baseline | Regression | 0 | 1 | 0 | Authentication is unavailable with disabled server authentication. |
| [Rfc9147PostHandshakeAuthDuplicateContext.test](protocol/dtls/Rfc9147PostHandshakeAuthDuplicateContext.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | With a repeated request context the client reports an error and the second authentication fails. |
| [Rfc9147PostHandshakeAuthEmptyCertificate.test](protocol/dtls/Rfc9147PostHandshakeAuthEmptyCertificate.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | A client without a post-handshake certificate returns an empty certificate list and echoes the request context. |
| [Rfc9147PostHandshakeAuthEpochSix.test](protocol/dtls/Rfc9147PostHandshakeAuthEpochSix.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | In each direction the three KeyUpdate records receive matching ACKs in epochs 3, 4 and 5 before observed protected sends use the next epoch bits. The authentication exchange uses the bits for epoch 6. |
| [Rfc9147PostHandshakeAuthExternalPsk.test](protocol/dtls/Rfc9147PostHandshakeAuthExternalPsk.test) | Baseline | Regression | 0 | 1 | 0 | Authentication is unavailable with an external PSK. |
| [Rfc9147PostHandshakeAuthIsolation.test](protocol/dtls/Rfc9147PostHandshakeAuthIsolation.test) | Baseline | Regression | 0 | 1 | 0 | Authentication does not stall the second handle. |
| [Rfc9147PostHandshakeAuthMigration.test](protocol/dtls/Rfc9147PostHandshakeAuthMigration.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Path validation waits for authentication. |
| [Rfc9147PostHandshakeAuthMutualSnapshot.test](protocol/dtls/Rfc9147PostHandshakeAuthMutualSnapshot.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Before requesting fresh authentication on a new resumed handle, the server sees the original authenticated identity sensor-42 and no post-handshake result. |
| [Rfc9147PostHandshakeAuthOrdering.test](protocol/dtls/Rfc9147PostHandshakeAuthOrdering.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the configured fragmented post-handshake authentication exchange, the first handshake header exposed at each client DTLS handoff from the first observed Certificate through the first Finished belongs to the authentication response types. The recorded Certificate, CertificateVerify and Finished message sequences are consecutive. |
| [Rfc9147PostHandshakeAuthOverlap.test](protocol/dtls/Rfc9147PostHandshakeAuthOverlap.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Authentication survives overlapping lost exchanges. |
| [Rfc9147PostHandshakeAuthProbePause.test](protocol/dtls/Rfc9147PostHandshakeAuthProbePause.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | In the configured lost-response run, the server reports successful authentication with no observed HeartbeatRequest or driver error in the checked interval, then reports probe success. |
| [Rfc9147PostHandshakeAuthPskTicket.test](protocol/dtls/Rfc9147PostHandshakeAuthPskTicket.test) | Baseline | Regression | 0 | 1 | 0 | A PSK ticket permits later authentication. |
| [Rfc9147PostHandshakeAuthRequestBudget.test](protocol/dtls/Rfc9147PostHandshakeAuthRequestBudget.test) | Baseline | Regression | 0 | 1 | 0 | Tight retention capacity refuses new control exchanges. |
| [Rfc9147PostHandshakeAuthResponseBudget.test](protocol/dtls/Rfc9147PostHandshakeAuthResponseBudget.test) | Baseline | Regression | 0 | 1 | 0 | Insufficient response capacity fails mandatory authentication. |
| [Rfc9147PostHandshakeAuthTicketSnapshot.test](protocol/dtls/Rfc9147PostHandshakeAuthTicketSnapshot.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The client offers the pre-authentication ticket first and the resumed server still sees an anonymous peer. |
| [Rfc9147PostHandshakeAuthWrongContext.test](protocol/dtls/Rfc9147PostHandshakeAuthWrongContext.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The client echoes the nonempty post-handshake CertificateRequest context in its Certificate before the tap edits the response. |
| [Rfc9147PostHandshakeAuthWrongIdentity.test](protocol/dtls/Rfc9147PostHandshakeAuthWrongIdentity.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The client echoes the nonempty post-handshake CertificateRequest context in its Certificate before the tap edits the response. |
| [Rfc9147PrevalidationProcessingExpiry.test](protocol/dtls/Rfc9147PrevalidationProcessingExpiry.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A competing client establishes before 1.1 s despite the earlier fragmented offer. |
| [Rfc9147ProcessingQueueLimit.test](protocol/dtls/Rfc9147ProcessingQueueLimit.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Output refusal preserves record numbering. |
| [Rfc9147ProtectedAlertBeforeHello.test](protocol/dtls/Rfc9147ProtectedAlertBeforeHello.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The opening client discards the represented epoch-2 fatal alert received before ServerHello and subsequently establishes the association. |
| [Rfc9147ProtectedBeforeHello.test](protocol/dtls/Rfc9147ProtectedBeforeHello.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | After protected EncryptedExtensions arrives the client emits no typed ACK for 20 ms before observing ServerHello. |
| [Rfc9147ProtectionBeforeRetry.test](protocol/dtls/Rfc9147ProtectionBeforeRetry.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the delayed-output case, the client emits a Finished retry one sampled timeout after the observed Finished handoff. |
| [Rfc9147PskHandshake.test](protocol/dtls/Rfc9147PskHandshake.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The PSK scenario sends ServerHello in epoch zero and both Finished messages with epoch bits 2. The server receives the client Finished before delivering the application packet submitted during setup. |
| [Rfc9147PskResumption.test](protocol/dtls/Rfc9147PskResumption.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the configured PSK scenario, both peers report resumption after two NewSessionTicket sends with different header sequence values, and the server receives the application marker. |
| [Rfc9147QueuedApplication.test](protocol/dtls/Rfc9147QueuedApplication.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | An early ordinary send waits for establishment. |
| [Rfc9147QueuedEpochTransition.test](protocol/dtls/Rfc9147QueuedEpochTransition.test) | Baseline | Regression | 0 | 1 | 0 | Queued input follows the pending epoch transition. |
| [Rfc9147QueuedFlightBudget.test](protocol/dtls/Rfc9147QueuedFlightBudget.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Ten handshake outputs follow the sampled protected ACK in the configured queued flight. |
| [Rfc9147QueuedRetryDeadline.test](protocol/dtls/Rfc9147QueuedRetryDeadline.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The queued retry straddles the two-second boundary with no acceptance or establishment by the later check. |
| [Rfc9147ReassemblyLimit.test](protocol/dtls/Rfc9147ReassemblyLimit.test) | Baseline | Regression | 0 | 1 | 0 | A 4000-byte certificate exceeds the 1000-byte limit. |
| [Rfc9147RecordOverhead.test](protocol/dtls/Rfc9147RecordOverhead.test) | Baseline | Regression | 0 | 1 | 0 | Output cost spaces successive 32-byte payloads. |
| [Rfc9147RecordParsing.test](protocol/dtls/Rfc9147RecordParsing.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The server reports two epoch-zero acceptances before dropping the malformed tail and another epoch-zero acceptance after the next datagram. |
| [Rfc9147RecordSizeLimits.test](protocol/dtls/Rfc9147RecordSizeLimits.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The tested DTLS endpoint discards a received record with a ciphertext length of 16641 bytes and still delivers the next valid record with the same sequence field. |
| [Rfc9147ReplayWindow.test](protocol/dtls/Rfc9147ReplayWindow.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the configured single-association replay case, the server application receives the first marker once through the final delivery check. |
| [Rfc9147ReplayWindow8.test](protocol/dtls/Rfc9147ReplayWindow8.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the configured eight-record replay scenario, the receiver delivers marker 1 once through the final observation. |
| [Rfc9147ReservedAck.test](protocol/dtls/Rfc9147ReservedAck.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A premature ACK naming epoch two, record zero is followed by the first EncryptedExtensions send with epoch bits 2 and sequence zero. |
| [Rfc9147Resumption.test](protocol/dtls/Rfc9147Resumption.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | In the resumed 0x1301 example the client offers only psk_dhe_ke and both peers supply a X25519 key share. The server selects the single offered identity. |
| [Rfc9147ResumptionExpired.test](protocol/dtls/Rfc9147ResumptionExpired.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A delayed reconnect after a nonempty ticket reaches the client produces a full handshake. |
| [Rfc9147ResumptionIssuerIsolation.test](protocol/dtls/Rfc9147ResumptionIssuerIsolation.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The server receives the other server’s distinct 16-byte ticket on reconnection. A Certificate reaches the client and both peers report a second, non-resumed setup. |
| [Rfc9147ResumptionReceiveDeadline.test](protocol/dtls/Rfc9147ResumptionReceiveDeadline.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A 100 ms ticket processing sample accompanies a matching offer and resumption. With 1 s processing the retry has no detected PSK extension and both peers report full setup. |
| [Rfc9147ResumptionServerLifecycle.test](protocol/dtls/Rfc9147ResumptionServerLifecycle.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | After each scripted server restart the client offers the preceding ticket and establishes without resuming. |
| [Rfc9147ResumptionTimeout.test](protocol/dtls/Rfc9147ResumptionTimeout.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | After a ticket drop and timeout the server reports a send error following a send to the targeted handle while the second peer delivers data. |
| [Rfc9147ResumptionUnknown.test](protocol/dtls/Rfc9147ResumptionUnknown.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The server receives the issued ticket with the high bit of its first byte flipped on reconnection. A Certificate reaches the client and both peers report a second, non-resumed setup. |
| [Rfc9147RttTimeout.test](protocol/dtls/Rfc9147RttTimeout.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the tested certificate handshake, the server's retransmission signal follows the last observed first handoff of an epoch-2 fragment range by 1.5 times the measured EncryptedExtensions RTT, within 1 ms. |
| [Rfc9147SameTupleReplacement.test](protocol/dtls/Rfc9147SameTupleReplacement.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A rejected retry produces no server closure callback before the next open. A successful replacement closes the old handle and leaves the other peer able to send. |
| [Rfc9147SecondRetrySequence.test](protocol/dtls/Rfc9147SecondRetrySequence.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The client aborts with unexpected_message when the first retry body is delivered again as the next logical handshake message. |
| [Rfc9147SelectiveAck.test](protocol/dtls/Rfc9147SelectiveAck.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | A partial ACK reaches the server for at least one surviving Certificate fragment. The server repeats the missing first range with its original message sequence and a new record number, avoiding acknowledged ranges. |
| [Rfc9147Sha384EarlyData.test](protocol/dtls/Rfc9147Sha384EarlyData.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The first early application record has epoch bits 1, and its marker is delivered once despite tap duplication in the resumed exchange. |
| [Rfc9147Sha384Resumption.test](protocol/dtls/Rfc9147Sha384Resumption.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | In the resumed 0x1302 example the client offers only psk_dhe_ke and both peers supply a secp256r1 key share. The server selects the single offered identity. |
| [Rfc9147SharedPortClose.test](protocol/dtls/Rfc9147SharedPortClose.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | An established DTLS association with one UDP peer remains usable in both directions after the server closes the association with another peer on the same local port. |
| [Rfc9147ShortSequence.test](protocol/dtls/Rfc9147ShortSequence.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The server accepts the short sequence number form of the unified header for one application record and delivers all 32 bytes. |
| [Rfc9147ShortSequenceWrap.test](protocol/dtls/Rfc9147ShortSequenceWrap.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The server receives 260 application records with one-byte sequence fields across the 255 to 0 wrap and delivers the ordered one-byte markers. |
| [Rfc9147SimultaneousUpdates.test](protocol/dtls/Rfc9147SimultaneousUpdates.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | With both peers requesting KeyUpdate in the same simulated instant, each sends an update_not_requested response before the fixture sends its next application marker. |
| [Rfc9147SmallDatagramLimit.test](protocol/dtls/Rfc9147SmallDatagramLimit.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A 256-byte cap allows 234 application bytes. |
| [Rfc9147TrailingClientHello.test](protocol/dtls/Rfc9147TrailingClientHello.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | A DTLS 1.3 ClientHello with a single trailing byte inside the declared body violates the ClientHello syntax. If an alert is sent for this parse error, decode_error is the specified description. |
| [Rfc9147UnexpectedHandshakeType.test](protocol/dtls/Rfc9147UnexpectedHandshakeType.test) | Baseline | Regression | 0 | 1 | 0 | A certificate in place of extensions fails. |
| [Rfc9147UnofferedSelection.test](protocol/dtls/Rfc9147UnofferedSelection.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | With the first tapped ServerHello suite replaced by 0xffff, the client emits an illegal_parameter description and reports one error and zero establishments at the delayed check. |
| [Rfc9147UnsentAck.test](protocol/dtls/Rfc9147UnsentAck.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | After an ACK naming only sequence 65535 reaches the server, the server retries its offset-zero Certificate fragment with a different record sequence and eventually establishes. |
| [Rfc9147UnsupportedSuite.test](protocol/dtls/Rfc9147UnsupportedSuite.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The configured server rejects the ClientHello offering only the unsupported suite 0xffff, using handshake_failure in this scenario. |
| [Rfc9147UnsupportedVersion.test](protocol/dtls/Rfc9147UnsupportedVersion.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The configured server does not establish a DTLS 1.3 association from a ClientHello whose supported_versions extension offers only DTLS 1.2. |
| [Rfc9147UpdateDeadline.test](protocol/dtls/Rfc9147UpdateDeadline.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | With update ACK loss configured the client reports an error without handing off queued data. |
| [Rfc9147UpdatePeerIsolation.test](protocol/dtls/Rfc9147UpdatePeerIsolation.test) | Baseline | Regression | 0 | 1 | 0 | A stalled update permits progress on another handle. |
| [Rfc9147UpdateRequestGuard.test](protocol/dtls/Rfc9147UpdateRequestGuard.test) | Baseline | Regression | 0 | 1 | 0 | An older update copy cannot release a pending request. |
| [Rfc9147VersionNegotiation.test](protocol/dtls/Rfc9147VersionNegotiation.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Reversed version preferences select modern framing. |
| [Rfc9147VersionNegotiationCertificateFallback.test](protocol/dtls/Rfc9147VersionNegotiationCertificateFallback.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | A certificate-profile client configured for DTLS 1.3 and 1.2 can establish with a DTLS 1.2-only server in the tested configuration. |
| [Rfc9147VersionNegotiationDowngrade.test](protocol/dtls/Rfc9147VersionNegotiationDowngrade.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | With both peers configured for DTLS 1.3 and 1.2, stripping supported_versions from the first ClientHello is followed by a server downgrade sentinel and client rejection. |
| [Rfc9147VersionNegotiationFallback.test](protocol/dtls/Rfc9147VersionNegotiationFallback.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A client configured for DTLS 1.3 and 1.2 establishes with a DTLS 1.2-only server, then both drivers signal application delivery. |
| [Rfc9147VersionNegotiationFragmented.test](protocol/dtls/Rfc9147VersionNegotiationFragmented.test) | gpt-6.2-sol | Mixed | 2 | 1 | 0 | The 57-byte profile sends the initial ClientHello in contiguous, nonoverlapping fragments with a common message sequence and total length. |
| [Rfc9147VersionNegotiationLargeHello.test](protocol/dtls/Rfc9147VersionNegotiationLargeHello.test) | gpt-6.2-sol | Mixed | 2 | 1 | 0 | Run 1 at 83 bytes sends the initial ClientHello in contiguous, nonoverlapping fragments with a common message sequence and total length. |
| [Rfc9147VersionNegotiationLegacyClient.test](protocol/dtls/Rfc9147VersionNegotiationLegacyClient.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | A DTLS 1.3-capable server negotiating DTLS 1.2 with a DTLS 1.2-only client sends the DTLS 1.2 downgrade sentinel in ServerHello.random. |
| [Rfc9147VersionNegotiationNoCookie.test](protocol/dtls/Rfc9147VersionNegotiationNoCookie.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | With cookies disabled, the observed legacy negotiation proceeds without a detected HelloVerifyRequest. |
| [Rfc9147VersionNegotiationOnly13.test](protocol/dtls/Rfc9147VersionNegotiationOnly13.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the DTLS 1.3-only client case, the initial ClientHello carries supported_versions and the observed handshake includes a unified record header and no plaintext ChangeCipherSpec. |
| [Rfc9147VersionNegotiationReject12.test](protocol/dtls/Rfc9147VersionNegotiationReject12.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | A DTLS 1.3-only server rejects the configured DTLS 1.2-only client with a protocol_version alert. |
| [Rfc9147VersionNegotiationReject13.test](protocol/dtls/Rfc9147VersionNegotiationReject13.test) | Baseline | Regression | 0 | 1 | 0 | A 1.3-only client cannot establish without version overlap. |
| [Rfc9147VersionNegotiationTimeout.test](protocol/dtls/Rfc9147VersionNegotiationTimeout.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | With server traffic dropped, every observed ClientHello retains supported_versions through client timeout. |
| [Rfc9147VersionNegotiationUnoffered.test](protocol/dtls/Rfc9147VersionNegotiationUnoffered.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | A DTLS 1.3 client offered only DTLS 1.3 but received DTLS 1.2 in supported_versions. It must abort and any alert sent for that selection must be illegal_parameter. |
| [Rfc9147WrongSequenceImplicitAck.test](protocol/dtls/Rfc9147WrongSequenceImplicitAck.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A ClientHello retry is observed after receipt of the partial sequence-20 ServerHello. |
| [package.ned](protocol/dtls/package.ned) | gpt-6.1-terra | Regression | 0 | 1 | 0 | The test directory declares the NED package inet.protocoltest.dtls. |

### `tests/protocol/ieee802154`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [Ieee802154Admission.test](protocol/ieee802154/Ieee802154Admission.test) | gpt-6.2-sol | Mixed | 3 | 1 | 0 | Nine legacy O-QPSK addressing layouts reject a 128-octet MPDU with FRAME_TOO_LONG and transmit the 127-octet counterpart. |
| [Ieee802154Association.test](protocol/ieee802154/Ieee802154Association.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the selected successful joins, the device stores 0x0042 when allocated a short address or 0xFFFE when no short address is allocated, and the submitted DATA is delivered with the corresponding source address. In the selected device- and coordinator-initiated leaves, the device reports the five default PAN-related PIB attributes after leaving. |
| [Ieee802154BeaconClock.test](protocol/ieee802154/Ieee802154BeaconClock.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | For the tested on-demand 2.4 GHz O-QPSK beacons, a receiver reporting macSyncSymbolOffset = 10 timestamps its beacon notice in local-clock symbol periods at reception start. The sender reports the boundary ten symbols after transmission start as macBeaconTxTime for each tested request. |
| [Ieee802154BeaconReconfiguration.test](protocol/ieee802154/Ieee802154BeaconReconfiguration.test) | gpt-6.2-sol | Supported | 4 | 0 | 0 | In scenario 49, the tracked child starts its periodic beacon at the scheduled target despite receiving a data frame requesting an ACK 292 µs before that target. |
| [Ieee802154BeaconSchedule.test](protocol/ieee802154/Ieee802154BeaconSchedule.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The first two periodic beacon starts are separated by 960 × 2^BO local-clock symbols in the tested uninterrupted schedules with BO 0, 3 and 14. The BO 3/SO 15 case reports no outgoing CAP transition between the two beacons. |
| [Ieee802154BeaconSynchronization.test](protocol/ieee802154/Ieee802154BeaconSynchronization.test) | Baseline | Regression | 0 | 1 | 0 | Tracking distinguishes acquisition, a missed beacon, persistent loss and cancellation. |
| [Ieee802154Broadcast.test](protocol/ieee802154/Ieee802154Broadcast.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | When an on-demand beacon releases queued broadcast data in this fixture, the coordinator advertises it with Frame Pending set and sends broadcast Data frames with the acknowledgment request bit clear. |
| [Ieee802154Contention.test](protocol/ieee802154/Ieee802154Contention.test) | Baseline | Regression | 0 | 1 | 0 | Each of two or five contenders gets one permitted terminal result within the observation window. |
| [Ieee802154DataAck.test](protocol/ieee802154/Ieee802154DataAck.test) | gpt-6.2-sol | Supported | 6 | 0 | 0 | For the direct acknowledged DATA request with macMaxFrameRetries set to two, the matched DATA retries retain DSN 7. The request succeeds with an unmodified matching ACK after the first or second attempt, and reports NO_ACK after retry exhaustion when every ACK is dropped or carries a wrong DSN. |
| [Ieee802154EnhancedAck.test](protocol/ieee802154/Ieee802154EnhancedAck.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Version 2 ACK matching and interruption determine retry counts and returned content. |
| [Ieee802154EnhancedAckTiming.test](protocol/ieee802154/Ieee802154EnhancedAckTiming.test) | Baseline | Regression | 0 | 1 | 0 | The sender accepts the modeled ACK start boundaries and rejects arrivals a tick outside them. |
| [Ieee802154EnhancedBeacon.test](protocol/ieee802154/Ieee802154EnhancedBeacon.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The response observed in the tested enhanced active scan is a version-2 Beacon addressed to the extended-address requester, with Destination PAN ID 0x1234 and no Source PAN ID. The tested on-demand Enhanced Beacons set the IE Present flag and follow the requested sequence suppression setting. |
| [Ieee802154EnhancedData.test](protocol/ieee802154/Ieee802154EnhancedData.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the selected version-2 DATA exchanges, the receiver observes the requested sequence suppression and delivers the two requested 0x5A payload octets. The selected MLME payload IE decodes as one short and one long vendor-specific nested IE with their original content. |
| [Ieee802154EnhancedFrameGate.test](protocol/ieee802154/Ieee802154EnhancedFrameGate.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The receiver observes mutated version 2 frames without transmitting or delivering DATA during the monitored interval. |
| [Ieee802154EnhancedSuperframe.test](protocol/ieee802154/Ieee802154EnhancedSuperframe.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Periodic operation supports a contention transfer and subsequent guaranteed transfers in both directions. |
| [Ieee802154GtsAllocation.test](protocol/ieee802154/Ieee802154GtsAllocation.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the descriptor withholding case the device reports NO_DATA within the four-superframe limit. |
| [Ieee802154GtsData.test](protocol/ieee802154/Ieee802154GtsData.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | For the tested device transmit GTS, the enhanced acknowledged exchange is sent in the current grant at the tested fit boundary and one simulation tick earlier, and is deferred one tick past the boundary. In the tested direct GTS exchanges with ACK reception suppressed, retries keep the original DATA sequence number. |
| [Ieee802154GtsDeallocation.test](protocol/ieee802154/Ieee802154GtsDeallocation.test) | gpt-6.2-sol | Mixed | 3 | 1 | 0 | After two devices associate and begin tracking, the PAN coordinator allocates their three two-slot GTSs and advertises contiguous grants at the end of the superframe. |
| [Ieee802154GtsExpiry.test](protocol/ieee802154/Ieee802154GtsExpiry.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the idle device-transmit GTS cases at beacon orders 0, 8 and 9, the coordinator reports removal at the end of the final GTS opportunity in the respective 512-, 2- and 2-superframe inactivity intervals. |
| [Ieee802154Indirect.test](protocol/ieee802154/Ieee802154Indirect.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | After an indirect DATA acknowledgment is lost the coordinator waits for another Data Request from the same device before sending that DATA again with DSN 7. |
| [Ieee802154InterframeSpacing.test](protocol/ieee802154/Ieee802154InterframeSpacing.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Sender MAC handoff intervals follow the short and long spacing expectations for 18- and 19-octet DATA frames. |
| [Ieee802154Lifecycle.test](protocol/ieee802154/Ieee802154Lifecycle.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Cancellation, reset, stop or crash retire the first request before a successful replacement. |
| [Ieee802154Orphan.test](protocol/ieee802154/Ieee802154Orphan.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A recovered device reports the replacement PAN and PHY channel and exchanges DATA. |
| [Ieee802154PanConflict.test](protocol/ieee802154/Ieee802154PanConflict.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | After association, the foreign same-PAN coordinator beacon triggers one conflict command requesting acknowledgment and one conflict indication per role in the baseline. With matching ACK delivery suppressed, the device sends two retries with the original DSN and issues no conflict indication. |
| [Ieee802154PhyLifecycle.test](protocol/ieee802154/Ieee802154PhyLifecycle.test) | Baseline | Regression | 0 | 1 | 0 | Stopping the PHY interrupts active work while preserving ownership on refused calls and allowing a replacement. |
| [Ieee802154PhyPib.test](protocol/ieee802154/Ieee802154PhyPib.test) | gpt-6.2-sol | Mixed | 6 | 1 | 0 | MLME-SET rejects writes to macExtendedAddress and phyMaxTxPower with READ_ONLY and preserves the values. |
| [Ieee802154PibIndexedSet.test](protocol/ieee802154/Ieee802154PibIndexedSet.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | An out-of-range hierarchical index in an MLME-SET request produces INVALID_INDEX. |
| [Ieee802154Reassociation.test](protocol/ieee802154/Ieee802154Reassociation.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A second join retains its replacement address despite stale response input. |
| [Ieee802154ReceiveSecurity.test](protocol/ieee802154/Ieee802154ReceiveSecurity.test) | gpt-6.2-sol | Mixed | 10 | 1 | 0 | The MAC rejects frame type 4 and DATA version 3 while delivering and acknowledging the unmodified local DATA control. |
| [Ieee802154ReceiverEnable.test](protocol/ieee802154/Ieee802154ReceiverEnable.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | For the selected non-superframe cases, a finite absolute RX enable permits probe delivery, a start just beyond half the timestamp counter period without deferral returns PAST_TIME, and requesting ranging from the non-ranging fixture returns RANGING_NOT_SUPPORTED. |
| [Ieee802154SequenceWrap.test](protocol/ieee802154/Ieee802154SequenceWrap.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | One sender uses a device-wide DSN that wraps across two alternating unicast destinations. In the first-ACK-loss case, the repeated MSDU indication retains DSN 255. |
| [Ieee802154SlottedAccess.test](protocol/ieee802154/Ieee802154SlottedAccess.test) | Baseline | Regression | 0 | 1 | 0 | Two or five synchronized children settle their requests and transmit on the configured grid. |
| [Ieee802154SlottedBusy.test](protocol/ieee802154/Ieee802154SlottedBusy.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the fixture’s first- and second-CCA busy scenarios, the reported backoff count advances from zero to one and the contention window is reported at two after the busy assessment. |
| [Ieee802154SlottedClock.test](protocol/ieee802154/Ieee802154SlottedClock.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | In the tested drifting-clock scenarios, each observed child DATA start falls on its beacon-reception-relative backoff grid, and its end leaves room for the fixture's interframe spacing before the projected CAP end. |
| [Ieee802154SlottedFit.test](protocol/ieee802154/Ieee802154SlottedFit.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | An ACK completing exactly at the configured deadline succeeds and one completing a tick later does not. |
| [Ieee802154SlottedIfs.test](protocol/ieee802154/Ieee802154SlottedIfs.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | After DATA reception and an ACK, the first clear transition occurs on a later assessment grid without a second draw. |
| [Ieee802154SlottedLateAck.test](protocol/ieee802154/Ieee802154SlottedLateAck.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The sender accepts a later grid-aligned ACK and one ending at the guarded deadline, but rejects a one-tick overrun. |
| [Ieee802154SlottedLifecycle.test](protocol/ieee802154/Ieee802154SlottedLifecycle.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Reset or stop prevents further transmission of the interrupted request during the observed retirement window. |
| [Ieee802154SlottedManagement.test](protocol/ieee802154/Ieee802154SlottedManagement.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The ordinary run reaches two device cycles and the reserved run checks DATA inside the advertised slots. |
| [Ieee802154SlottedManagementBoundary.test](protocol/ieee802154/Ieee802154SlottedManagementBoundary.test) | gpt-6.2-sol | Supported | 2 | 0 | 0 | For the configured PAN coordinator, a single timed receive request produces a receiver-off indication at the predicted end in the clocked cases. A request ending exactly at the beacon interval returns ON_TIME_TOO_LONG, and a late request with deferral disabled returns PAST_TIME. |
| [Ieee802154SlottedPriority.test](protocol/ieee802154/Ieee802154SlottedPriority.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The coordinator starts its next beacon on schedule in the tested late-DATA and missing-ACK cases. |
| [Ieee802154SlottedRetry.test](protocol/ieee802154/Ieee802154SlottedRetry.test) | gpt-6.2-sol | Supported | 2 | 0 | 0 | For the fixture’s direct acknowledgment-requested transfer with macMaxFrameRetries=2, dropping the first ACK causes one retry and SUCCESS, while dropping all ACKs causes two retries and NO_ACK. Each retry retains the initial DSN. |
| [Ieee802154SlottedSearch.test](protocol/ieee802154/Ieee802154SlottedSearch.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Unsent work can fall back to unslotted access after loss while a transmitted attempt waits for cancellation or resumed beacons. |
| [Ieee802154SlottedTooLong.test](protocol/ieee802154/Ieee802154SlottedTooLong.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the final-slot-15 case, the late acknowledgment-requesting submission does not start transmission in the current CAP. |
| [Ieee802154UnslottedAccess.test](protocol/ieee802154/Ieee802154UnslottedAccess.test) | gpt-6.2-sol | Supported | 2 | 0 | 0 | For the direct request with macMinBe and macMaxCsmaBackoffs both zero, the idle setting yields a DATA send and SUCCESS, and the busy setting yields CHANNEL_ACCESS_FAILURE with no lower send in the monitored window. |

### `tests/protocol/ieee802154/fixtures`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [ReceiveCases.h](protocol/ieee802154/fixtures/ReceiveCases.h) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The receive table supplies 33 base cases. Ieee802154ReceiveSecurity overrides the ACK expectations in 15 and 26 and relabels 31 for cleared AR. |

### `tests/protocol/mqtt`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [Mqtt311Admission.test](protocol/mqtt/Mqtt311Admission.test) | gpt-6.2-sol | Supported | 14 | 0 | 0 | For one alphanumeric ClientId at each length 1 through 23, the broker starts the TCP response with a successful CONNACK. |
| [Mqtt311BrokerFailures.test](protocol/mqtt/Mqtt311BrokerFailures.test) | gpt-6.2-sol | Supported | 3 | 0 | 0 | A level 4 broker closes without CONNACK for a configured refusal without an applicable return code. |
| [Mqtt311ClientStream.test](protocol/mqtt/Mqtt311ClientStream.test) | gpt-6.2-sol | Supported | 6 | 0 | 0 | The client opens a single TCP connection and sends CONNECT first, setting CleanSession for a configured empty ClientId. |
| [Mqtt311Delivery.test](protocol/mqtt/Mqtt311Delivery.test) | gpt-6.2-sol | Supported | 12 | 0 | 0 | For SUBSCRIBE 41 with a/#, a/+ and b, the broker returns one SUBACK with identifier 41 and the ordered grants 1, 2 and 0, and applies all three filters. |
| [Mqtt311FirstPing.test](protocol/mqtt/Mqtt311FirstPing.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In this idle exchange the first post-CONNACK PINGREQ must be sent within the one-second Keep Alive interval measured from CONNECT, including the time spent waiting for CONNACK. |
| [Mqtt311SessionState.test](protocol/mqtt/Mqtt311SessionState.test) | gpt-6.2-sol | Supported | 6 | 0 | 0 | The broker keeps a persistent subscription active and resumes it by ClientId after a disconnect and a change of host. |
| [Mqtt5DisconnectFlags.test](protocol/mqtt/Mqtt5DisconnectFlags.test) | gpt-6.2-sol | Supported | 2 | 0 | 0 | The active MQTT 5 broker distinguishes all fifteen nonzero DISCONNECT flag combinations from flags zero and for each invalid form the probe receives a Malformed Packet DISCONNECT and observes a peer TCP close without a socket failure. |
| [Mqtt5FlowControl.test](protocol/mqtt/Mqtt5FlowControl.test) | gpt-6.2-sol | Supported | 5 | 0 | 0 | Both sending roles start with positive publication credit within the peer's Receive Maximum of one or two. |
| [Mqtt5NegotiatedProperties.test](protocol/mqtt/Mqtt5NegotiatedProperties.test) | gpt-6.2-sol | Mixed | 6 | 1 | 0 | For outbound PUBLISH, both MQTT 5 roles honor an advertised 30-byte packet maximum. The broker drops an oversized QoS 1 delivery and uses its one-credit window for the following eligible publication. |
| [Mqtt5Stream.test](protocol/mqtt/Mqtt5Stream.test) | gpt-6.2-sol | Regression | 0 | 2 | 0 | The broker returns mixed per-filter results in request order for three level 5 packets in one scripted send. |
| [MqttAuthentication.test](protocol/mqtt/MqttAuthentication.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A present empty password admits alice while the wrong password is refused. |
| [MqttBoundaryCases.test](protocol/mqtt/MqttBoundaryCases.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The broker distinguishes admission failures, wildcard matches and overlapping filters. |
| [MqttBrokerLiveness.test](protocol/mqtt/MqttBrokerLiveness.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the configured 2 s Keep Alive cases, one peer observes closure about 3 s after CONNACK despite sending an incomplete PUBLISH. The other observes closure about 3 s after the PINGRESP it receives in response to a complete PINGREQ. |
| [MqttBrokerPersistence.test](protocol/mqtt/MqttBrokerPersistence.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Graceful shutdown produces one live Will during the initial window. After restart the same source ID reconnects without a prior session and the observer receives two retained copies each of the value and Will. |
| [MqttBrokerRecovery.test](protocol/mqtt/MqttBrokerRecovery.test) | gpt-6.2-sol | Supported | 2 | 0 | 0 | The broker resends an unacknowledged QoS 1 PUBLISH and, on a separate persistent reconnect, an unacknowledged QoS 2 PUBREL with their original subscriber-side identifiers. |
| [MqttClientCrash.test](protocol/mqtt/MqttClientCrash.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Crash recovery keeps Clean Session set through a refused and an accepted reset connection before restoring the configured persistent behavior. |
| [MqttClientRecovery.test](protocol/mqtt/MqttClientRecovery.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The client acknowledges a repeated QoS 2 PUBLISH before release without a second handoff and answers a repeated PUBREL with another PUBCOMP. |
| [MqttConnect.test](protocol/mqtt/MqttConnect.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | The broker accepts a clean CONNECT for publisher and replies with Session Present clear. |
| [MqttDefaults.test](protocol/mqtt/MqttDefaults.test) | Baseline | Regression | 0 | 1 | 0 | A default client without a destination remains silent for one second. |
| [MqttFailureHandling.test](protocol/mqtt/MqttFailureHandling.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | For the tested CONNECT header with reserved bit 0 set and Remaining Length zero, the peer observes TCP peer closure and the broker emits no packetSentToLower signal during the guard window. |
| [MqttIdentifierExhaustion.test](protocol/mqtt/MqttIdentifierExhaustion.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | On persistent reconnect the client retransmits all 65,535 outstanding QoS 1 messages in their original order with their original identifiers and DUP set. |
| [MqttInvalidServer.test](protocol/mqtt/MqttInvalidServer.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The debug client reaches its workload PUBLISH at the final counter value of the scripted invalid-server matrix. |
| [MqttKeepAlive.test](protocol/mqtt/MqttKeepAlive.test) | Baseline | Regression | 0 | 1 | 0 | An idle connection exchanges a ping and stays active afterward. |
| [MqttLifecycle.test](protocol/mqtt/MqttLifecycle.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The subscriber sees Session Present clear, set after subscriber restart and clear after broker crash, with one delivery each of 41, 42, 43 and 44 hex in order. |
| [MqttMissingPingResponse.test](protocol/mqtt/MqttMissingPingResponse.test) | Baseline | Regression | 0 | 1 | 0 | The unanswered ping deadline starts at the first PINGREQ. |
| [MqttPartitionWill.test](protocol/mqtt/MqttPartitionWill.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the configured link partition, the reachable observer receives a delayed PUBLISH with the publisher’s configured binary Will topic, payload and QoS. |
| [MqttQos1.test](protocol/mqtt/MqttQos1.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the fault-free QoS 1 exchange the broker and subscriber each acknowledge the PUBLISH identifier on their own leg. |
| [MqttQos2.test](protocol/mqtt/MqttQos2.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | Both QoS 2 legs carry a nonzero PUBLISH identifier through PUBREC, PUBREL and PUBCOMP in order, and the subscriber hands off byte 41 hex once. |
| [MqttQos2PublishRetry.test](protocol/mqtt/MqttQos2PublishRetry.test) | gpt-6.2-sol | Supported | 2 | 0 | 0 | Both the publishing client and forwarding broker resend a QoS 2 PUBLISH with DUP and the original identifier after persistent reconnect before PUBREC. |
| [MqttQos2Reconnect.test](protocol/mqtt/MqttQos2Reconnect.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The broker forwards one copy of a QoS 2 publication repeated before PUBREL across persistent reconnect and treats identifier 17 as new after PUBCOMP. |
| [MqttReferenceVectors.h](protocol/mqtt/MqttReferenceVectors.h) | Baseline | Regression | 0 | 1 | 0 | Stored MQTT bytes supply a fixed codec input set. |
| [MqttRetained.test](protocol/mqtt/MqttRetained.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | An empty retained PUBLISH clears the earlier retained value for a later subscriber, while the existing subscriber receives the empty live publication with RETAIN clear. |
| [MqttRouting.test](protocol/mqtt/MqttRouting.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | After an acknowledged unsubscribe the broker receives another matching publication but emits no second PUBLISH within the observed window. |
| [MqttScriptedPeer.cc](protocol/mqtt/MqttScriptedPeer.cc) | Baseline | Regression | 0 | 1 | 0 | The TCP peer presents complete decoded packets to test responders. |
| [MqttScriptedPeer.h](protocol/mqtt/MqttScriptedPeer.h) | Baseline | Regression | 0 | 1 | 0 | TCP scripts can inject arbitrary bytes or typed packets and retain observations. |
| [MqttSession.test](protocol/mqtt/MqttSession.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | After a CleanSession=0 reconnect, the subscriber receives the two same-topic QoS 1 messages published during its disconnect in broker receive order. The fixture additionally expects omission of the intervening QoS 0 publication during the observed replay window after CONNACK. |
| [MqttWill.test](protocol/mqtt/MqttWill.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The broker publishes the configured Will after the scripted publisher closes its TCP connection without DISCONNECT. |
| [MqttWireFormat.test](protocol/mqtt/MqttWireFormat.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | With assertions enabled, one literal TCP write is decoded as CONNECT with ClientId c followed by PINGREQ. |
| [capture-reference.py](protocol/mqtt/capture-reference.py) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The reference generator separates captured directions by connection and produces a sorted set of distinct wire vectors. |
| [reference-exchanges.json](protocol/mqtt/reference-exchanges.json) | gpt-6.1-terra | Regression | 0 | 1 | 0 | The stored MQTT 3.1.1 sample contains twelve connections and twelve recorded commands. |

### `tests/protocol/mqttsn`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [MqttSnAdmission.h](protocol/mqttsn/MqttSnAdmission.h) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The scripted peer accepts the shared gateway first and answers a separate sensor CONNECT with the selected refusal in run 0 or success in run 1. |
| [MqttSnAuthentication.test](protocol/mqttsn/MqttSnAuthentication.test) | gpt-6.2-sol | Regression | 0 | 3 | 0 | The gateway sends two credentialed MQTT CONNECTs, first as gateway and then as sensor. Each is followed by a successful MQTT CONNACK before the sensor receives acceptance. |
| [MqttSnBrokerRefusal.test](protocol/mqttsn/MqttSnBrokerRefusal.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The gateway directly answers a no-Will CONNECT with CONNACK carrying the rejection reason 3 (not supported) or 0 (accepted). |
| [MqttSnBrokerRefusal1.test](protocol/mqttsn/MqttSnBrokerRefusal1.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The gateway directly answers a no-Will CONNECT with CONNACK carrying the rejection reason 3 (not supported) or 0 (accepted). |
| [MqttSnBrokerRefusal2.test](protocol/mqttsn/MqttSnBrokerRefusal2.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The gateway directly answers a no-Will CONNECT with CONNACK carrying the rejection reason 3 (not supported) or 0 (accepted). |
| [MqttSnBrokerRefusal3.test](protocol/mqttsn/MqttSnBrokerRefusal3.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The gateway directly answers a no-Will CONNECT with CONNACK carrying the rejection reason 1 (congestion) or 0 (accepted). |
| [MqttSnBrokerRefusal4.test](protocol/mqttsn/MqttSnBrokerRefusal4.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The gateway directly answers a no-Will CONNECT with CONNACK carrying the rejection reason 3 (not supported) or 0 (accepted). |
| [MqttSnBrokerSessionLoss.test](protocol/mqttsn/MqttSnBrokerSessionLoss.test) | gpt-6.2-sol | Regression | 0 | 2 | 0 | After interruption following PUBREC, a new broker session reuses upstream QoS 2 identifier 7. The sensor receives A then B exactly once each. |
| [MqttSnChangedPort.test](protocol/mqttsn/MqttSnChangedPort.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The gateway acknowledges each accepted registration by the current endpoint with its request message identifier, an assigned topic identifier and success. |
| [MqttSnCleanSessionDiscard.test](protocol/mqttsn/MqttSnCleanSessionDiscard.test) | Baseline | Regression | 0 | 1 | 0 | Clean reconnect discards the previous QoS 2 release phase. |
| [MqttSnClientQosTwoDuplicate.test](protocol/mqttsn/MqttSnClientQosTwoDuplicate.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | In the MIoT early-delivery profile for accepted QoS 2 input the sensor acknowledges both copies of A, answers both releases, and treats B under the completed identifier as new. Each payload reaches the upper interface once. |
| [MqttSnCongestion.test](protocol/mqttsn/MqttSnCongestion.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | After a congestion PUBACK the client stops publishing for at least the configured TWAIT in both QoS 1 runs. |
| [MqttSnConnect.test](protocol/mqttsn/MqttSnConnect.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The gateway directly accepts a no-Will CONNECT with a successful CONNACK in both production broker runs. |
| [MqttSnConnectRetry.test](protocol/mqttsn/MqttSnConnectRetry.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | A silent peer sees a bounded CONNECT burst. |
| [MqttSnDiscovery.test](protocol/mqttsn/MqttSnDiscovery.test) | gpt-6.2-sol | Mixed | 2 | 1 | 0 | The gateway broadcasts an ADVERTISE carrying its identifier and configured interval after receiving broker acceptance. |
| [MqttSnDiscoveryBackoff.test](protocol/mqttsn/MqttSnDiscoveryBackoff.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The client gives the network layer the radius carried in every one-hop SEARCHGW in the unanswered search sequences. |
| [MqttSnDiscoveryExpiry.test](protocol/mqttsn/MqttSnDiscoveryExpiry.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Gateway information expires before the advertised candidate. |
| [MqttSnDuplicateConnect.test](protocol/mqttsn/MqttSnDuplicateConnect.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The gateway accepts a repeated no-Will CONNECT after acceptance without another per-sensor MQTT setup, including when a duplicate already arrived during setup. |
| [MqttSnGatewayFailover.test](protocol/mqttsn/MqttSnGatewayFailover.test) | gpt-6.2-sol | Mixed | 2 | 2 | 0 | After unanswered pings and two retries, the client tries the other gateway first, following the recommended recovery order. |
| [MqttSnGatewayPing.test](protocol/mqttsn/MqttSnGatewayPing.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | A client with autonomous keepalive disabled answers a gateway ping. |
| [MqttSnGatewayQosOne.test](protocol/mqttsn/MqttSnGatewayQosOne.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | For the short topic tt, the gateway sends a QoS 1 PUBLISH with DUP clear, then repeats the publication with DUP set while the sensor withholds PUBACK. |
| [MqttSnGatewayQosTwo.test](protocol/mqttsn/MqttSnGatewayQosTwo.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Downlink QoS 2 retries the release phase after PUBREC. |
| [MqttSnGatewayQosTwoDuplicate.test](protocol/mqttsn/MqttSnGatewayQosTwoDuplicate.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | For the scripted MQTT-SN client-to-gateway exchange, the gateway responds to initial and repeated QoS 2 PUBLISH with PUBREC and to initial and repeated PUBREL with PUBCOMP for MsgId 7. After completion, reuse of MsgId 7 with a different payload yields a second observer delivery. |
| [MqttSnGatewayQosZeroCongestion.test](protocol/mqttsn/MqttSnGatewayQosZeroCongestion.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The gateway uses message identifier zero for both QoS 0 publications to the subscribed client. |
| [MqttSnGatewayQosZeroNamespace.test](protocol/mqttsn/MqttSnGatewayQosZeroNamespace.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | After a QoS 0 invalid-topic PUBACK for predefined ID 1, the gateway forwards the next publication for registered normal ID 1 without a new REGISTER in this script. |
| [MqttSnGatewayQosZeroRepair.test](protocol/mqttsn/MqttSnGatewayQosZeroRepair.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | After the invalid-topic response the gateway registers the same normal topic with a different ID before the next QoS 0 downlink. |
| [MqttSnGatewayRediscovery.test](protocol/mqttsn/MqttSnGatewayRediscovery.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The same gateway accepts a later CONNECT after retry exhaustion and another after disconnect. |
| [MqttSnIpv6.test](protocol/mqttsn/MqttSnIpv6.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The configured QoS 1 IPv6 sensor path carries both binary values. |
| [MqttSnIpv6Qos0.test](protocol/mqttsn/MqttSnIpv6Qos0.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The configured QoS 0 IPv6 sensor path carries both binary values. |
| [MqttSnKeepAlive.test](protocol/mqttsn/MqttSnKeepAlive.test) | gpt-6.2-sol | Mixed | 2 | 1 | 0 | The client retries an unanswered PINGREQ after the configured 100 ms and stops those retries after receiving PINGRESP. |
| [MqttSnKeepAlive60.test](protocol/mqttsn/MqttSnKeepAlive60.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A silent 60-second session expires near 90 seconds. |
| [MqttSnKeepAlive61.test](protocol/mqttsn/MqttSnKeepAlive61.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A silent 61-second session expires near 67.1 seconds. |
| [MqttSnMalformedDatagrams.test](protocol/mqttsn/MqttSnMalformedDatagrams.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Malformed UDP input leaves the first normal topic slot available. |
| [MqttSnMalformedInput.test](protocol/mqttsn/MqttSnMalformedInput.test) | Baseline | Regression | 0 | 1 | 0 | A refused protocol version does not block the next connection. |
| [MqttSnPacketChecks.h](protocol/mqttsn/MqttSnPacketChecks.h) | gpt-6.1-terra | Regression | 0 | 1 | 0 | The sentBy and receivedBy patterns assert the complete expected byte vector on the selected lower-interface packet. |
| [MqttSnPartialConnack.test](protocol/mqttsn/MqttSnPartialConnack.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | When the broker sends a partial CONNACK and closes, the gateway returns congestion to the sensor. Only the run with a new sensor CONNECT within two seconds shows a replacement upstream CONNECT and acceptance. |
| [MqttSnPollRetry.test](protocol/mqttsn/MqttSnPollRetry.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The client sends a second PINGREQ after one QoS 2 exchange when the scripted gateway withholds the drain PINGRESP. |
| [MqttSnPredefinedPersistent.test](protocol/mqttsn/MqttSnPredefinedPersistent.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | After the first CONNECT with CleanSession clear, the scripted client can publish at QoS 1 using configured predefined topic ID 5 without registration and receive an accepted PUBACK with matching IDs. |
| [MqttSnQosMinusOne.test](protocol/mqttsn/MqttSnQosMinusOne.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | A connectionless sensor uses QoS −1 with a predefined topic ID and a short topic name, without session setup, registration, subscription or teardown. |
| [MqttSnQosOne.test](protocol/mqttsn/MqttSnQosOne.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The client retransmits the first unacknowledged QoS 1 PUBLISH with the same message ID and data and sets DUP. The scripted gateway observes the second PUBLISH only after sending PUBACK for the first. |
| [MqttSnQosTwo.test](protocol/mqttsn/MqttSnQosTwo.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In this client exchange, QoS 2 PUBLISH is repeated with DUP set, PUBREL carries the original message ID and is repeated, and the next PUBLISH appears after PUBCOMP. |
| [MqttSnQosTwoCongestion.test](protocol/mqttsn/MqttSnQosTwoCongestion.test) | gpt-6.2-sol | Mixed | 2 | 1 | 0 | After congestion feedback for a QoS 2 publication the client pauses publishing toward that gateway for at least TWAIT. |
| [MqttSnQosTwoErrors.test](protocol/mqttsn/MqttSnQosTwoErrors.test) | gpt-6.2-sol | Mixed | 2 | 1 | 0 | After an invalid-topic PUBACK the client registers value again before publishing on that name and uses the newly assigned identifier. |
| [MqttSnQosZeroCongestion.test](protocol/mqttsn/MqttSnQosZeroCongestion.test) | gpt-6.2-sol | Mixed | 2 | 1 | 0 | After congestion feedback for a QoS 0 publication the client pauses publishing toward that gateway for at least TWAIT. |
| [MqttSnQosZeroNamespace.test](protocol/mqttsn/MqttSnQosZeroNamespace.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | For client QoS 0 PUBLISH with numeric ID 1, the TopicIdType flag distinguishes the registered normal topic from the configured predefined topic. |
| [MqttSnQosZeroRepair.test](protocol/mqttsn/MqttSnQosZeroRepair.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A normal-topic error triggers client registration repair. |
| [MqttSnQueuedWill.test](protocol/mqttsn/MqttSnQueuedWill.test) | gpt-6.2-sol | Mixed | 2 | 1 | 0 | For a clean CONNECT requesting a Will, the gateway prompts for topic and message in sequence before accepting the client. |
| [MqttSnRegistrationRefusal.test](protocol/mqttsn/MqttSnRegistrationRefusal.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | Rejecting the gateway REGISTER for data/one under data/+ still permits delivery of the subsequent data/two publication under that wildcard. |
| [MqttSnRegistrationRetry.test](protocol/mqttsn/MqttSnRegistrationRetry.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | For the first publication matching data/+, the peer observes PUBLISH with the registered topic ID only after sending the corresponding accepted REGACK. |
| [MqttSnRetainedReplay.test](protocol/mqttsn/MqttSnRetainedReplay.test) | Baseline | Regression | 0 | 1 | 0 | Duplicate and fresh subscriptions have different retained replay effects. |
| [MqttSnRouting.test](protocol/mqttsn/MqttSnRouting.test) | gpt-6.2-sol | Mixed | 2 | 1 | 0 | The sensor and gateway use message ID zero for QoS 0 PUBLISH in both directions. The MQTT hops carry initial QoS 0 publications without publication acknowledgments. |
| [MqttSnRoutingChecks.h](protocol/mqttsn/MqttSnRoutingChecks.h) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The routing helper checks three successive PUBLISH receipts per direction, the configured exchange on each hop and one exact upper delivery per destination. |
| [MqttSnRoutingQos1.test](protocol/mqttsn/MqttSnRoutingQos1.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | Both MQTT-SN PUBACKs accept the corresponding QoS 1 publication with matching topic and message IDs. On each MQTT hop PUBACK echoes the positive PUBLISH identifier. |
| [MqttSnRoutingQos2.test](protocol/mqttsn/MqttSnRoutingQos2.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | In both directions the QoS 2 acknowledgment sequence preserves the publication identifier on each MQTT-SN and MQTT hop. |
| [MqttSnSessionRecovery.test](protocol/mqttsn/MqttSnSessionRecovery.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The client sends a new CONNECT to the same gateway after an unsolicited gateway DISCONNECT during the scripted QoS 2 exchange. |
| [MqttSnSleep.test](protocol/mqttsn/MqttSnSleep.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the scripted sleep case, the gateway sends the matching QoS 2 publication after receiving the client-ID poll and sends PINGRESP after receiving PUBCOMP. |
| [MqttSnSleepAckRetry.test](protocol/mqttsn/MqttSnSleepAckRetry.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | A publication buffered during sleep survives a repeated sleep request and reaches the scripted client once before PINGRESP. |
| [MqttSnSleepChangeDuration.test](protocol/mqttsn/MqttSnSleepChangeDuration.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | A client can extend its sleep, poll after the prior interval and then disconnect normally or expire after renewed supervision. |
| [MqttSnSleepClientActive.test](protocol/mqttsn/MqttSnSleepClientActive.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The sleeping client uses CONNECT to return to active publishing before its original sleep duration elapses. |
| [MqttSnSleepDrainArrival.test](protocol/mqttsn/MqttSnSleepDrainArrival.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The gateway drains data arriving both before and during a poll. |
| [MqttSnSleepLatePubrec.test](protocol/mqttsn/MqttSnSleepLatePubrec.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In this exchange, the peer observes PUBREL only after polling the sleeping session with its ClientId. |
| [MqttSnSleepPendingPubrel.test](protocol/mqttsn/MqttSnSleepPendingPubrel.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | For the tested QoS 2 exchange, the sleeping peer receives no PUBREL during the 400 ms after sleep acknowledgement and receives PUBREL with the original message ID after its poll, before PINGRESP. |
| [MqttSnSleepWill.test](protocol/mqttsn/MqttSnSleepWill.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | In the scripted sleep scenario the observer receives byte B once between simulation times 1.9 and 3.5 s. |
| [MqttSnSleepZero.test](protocol/mqttsn/MqttSnSleepZero.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The gateway expires a zero-duration sleep at the request timestamp and returns DISCONNECT to the next poll. |
| [MqttSnStaleAndWrongPeer.test](protocol/mqttsn/MqttSnStaleAndWrongPeer.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Unmatched, wrong-source and stale PUBACKs leave the publication pending until a timed retransmission and matching reply. |
| [MqttSnSubackChecks.h](protocol/mqttsn/MqttSnSubackChecks.h) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The helper verifies one specified subscription at both upstream endpoints and the scripted broker response on TCP before the expected downstream reply. |
| [MqttSnSubackHigherGrant.test](protocol/mqttsn/MqttSnSubackHigherGrant.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | After the broker sends a grant of 2 above requested QoS 1, the sensor receives DISCONNECT. |
| [MqttSnSubackLowerGrant.test](protocol/mqttsn/MqttSnSubackLowerGrant.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | After the broker sends a lower grant of 1 for requested QoS 2, the sensor receives an accepted SUBACK granting QoS 1. |
| [MqttSnSubackRefusal.test](protocol/mqttsn/MqttSnSubackRefusal.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | After the broker sends refusal code 128, the sensor receives a refused SUBACK with code 3. |
| [MqttSnSubackWrongCount.test](protocol/mqttsn/MqttSnSubackWrongCount.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | After the broker sends an empty result list for one filter, the sensor receives DISCONNECT. |
| [MqttSnSubackWrongId.test](protocol/mqttsn/MqttSnSubackWrongId.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | After the broker sends a reply for ID 2 instead of 1, the sensor receives DISCONNECT. |
| [MqttSnSubscriptionRetries.test](protocol/mqttsn/MqttSnSubscriptionRetries.test) | Baseline | Regression | 0 | 1 | 0 | Retry flags distinguish subscribe from unsubscribe. |
| [MqttSnTopicIsolation.test](protocol/mqttsn/MqttSnTopicIsolation.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | Two clients use the same normal topic identifier for different names without aliasing their publications. |
| [MqttSnTopics.test](protocol/mqttsn/MqttSnTopics.test) | Baseline | Regression | 0 | 1 | 0 | Repeated REGISTER returns a stable mapping and invalid topic use receives an error. |
| [MqttSnUnavailableBroker.test](protocol/mqttsn/MqttSnUnavailableBroker.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | When the broker is unavailable the sensor receives congestion refusals across initial setup and retry. |
| [MqttSnUnsubscribeReuse.test](protocol/mqttsn/MqttSnUnsubscribeReuse.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Reusing unsubscribe ID 2 after resubscription produces a second broker unsubscribe and a second matching sensor acknowledgment. |
| [MqttSnWill.test](protocol/mqttsn/MqttSnWill.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | Live topic and message updates replace the original Will. |
| [MqttSnWillClean.test](protocol/mqttsn/MqttSnWillClean.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | After a clean reconnect without a new Will the observer receives no original Will through the loss window. |
| [MqttSnWillClient.test](protocol/mqttsn/MqttSnWillClient.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | With a configured Will, the client requests Will prompting and answers both prompts. In the scripted connection it sends a Will topic update followed by a Will message update. |
| [MqttSnWillClientRetry.test](protocol/mqttsn/MqttSnWillClientRetry.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the scripted unicast exchange, the client sends a second WILLTOPICUPD and a second WILLMSGUPD when the scripted gateway withholds the corresponding response to the first update. |
| [MqttSnWillDelete.test](protocol/mqttsn/MqttSnWillDelete.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | After an empty Will topic on persistent reconnect the observer receives no original Will through the loss window. |
| [MqttSnWillPersistent.test](protocol/mqttsn/MqttSnWillPersistent.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | A persistent reconnect without renegotiation retains the old Will until supervision expires. |
| [MqttSnWillReplace.test](protocol/mqttsn/MqttSnWillReplace.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | Renegotiating the Will on persistent reconnect replaces A with B. |
| [MqttSnWillRetry.test](protocol/mqttsn/MqttSnWillRetry.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | After one retry of each unanswered Will prompt the gateway accepts setup and completes a subscription. |
| [MqttSnWireFormat.test](protocol/mqttsn/MqttSnWireFormat.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The codec accepts and re-encodes short and extended WILLMSG lengths at 255 and 256 total octets. |

### `tests/protocol/rpl`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [RplHopLimit.test](protocol/rpl/RplHopLimit.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | For active RH3 unicast UDP at the relay, Hop Limits 0 and 1 cause rejection and submission of Time Exceeded code 0. Hop Limit 2 selects the expected outgoing interface and next hop. |
| [RplRankAndSourceRoute.test](protocol/rpl/RplRankAndSourceRoute.test) | gpt-6.2-sol | Supported | 6 | 0 | 0 | The relay supports the recommended OF0 rank factor setting. The observed ranks follow the unit-step example for each factor from 1 to 4. |

### `tests/protocol/thread`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [Rfc6762MulticastResponseId.test](protocol/thread/Rfc6762MulticastResponseId.test) | gpt-6.2-sol | Supported | 2 | 0 | 0 | The registrar sends a multicast browse response with DNS ID zero. |

### `tests/quality`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [check_standards.py](quality/check_standards.py) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The standards checker cross-checks the live register against review records, current verdicts and historical requirements. |
| [report.py](quality/report.py) | gpt-6.2-sol | Regression | 0 | 2 | 0 | The review inventory includes the classifier, the live requirement register, the gallery replay runner, five application INIs and the firmware XML when selected by Git. |
| [requirements.csv](quality/requirements.csv) | gpt-6.2-sol | Regression | 0 | 2 | 0 | All 638 earlier topics and their direct links remain. Two formerly unsupported topics gain examples and one DTLS retry requirement joins the register. |

### `tests/runner`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [ProbeAssertions.h](runner/ProbeAssertions.h) | gpt-6.1-terra | Regression | 0 | 1 | 0 | A release probe assertion evaluates its condition and throws on failure. |
| [check_controls.py](runner/check_controls.py) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The application controls require rejection of five altered showcase measurements and two DTLS callback transcripts. |
| [check_model_mutations.py](runner/check_model_mutations.py) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The release mutation driver requires each selected original fixture to pass and each isolated source substitution to produce an expected fixture diagnostic. |
| [check_mutations.py](runner/check_mutations.py) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The release mutation job requires passing originals and targeted failures of seven temporary probe variants. |
| [check_probe.py](runner/check_probe.py) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The release control requires two assertion side effects and rejects a deliberately false assertion. |
| [check_runs.py](runner/check_runs.py) | gpt-6.2-sol | Regression | 0 | 2 | 0 | Explicit ranges and protocol verdicts require ordered, contiguous run starts and the expected completion count in each successful run. |
| [check_selection.py](runner/check_selection.py) | gpt-6.2-sol | Regression | 0 | 3 | 0 | With a valid integration list and a comparable base, the selector adds current native fixture paths changed directly or named by changed claims. Recognized shared inputs select all native fixtures. |
| [framework_cache.py](runner/framework_cache.py) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The helper reports six input digests and derives the framework cache key independently of unrelated workflow text. |
| [test_framework_cache.py](runner/test_framework_cache.py) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Synthetic runner records exercise exact v1 key compatibility and sensitivity to changes in the recipe, seven build flags, runner fields and tool outputs. |
| [test_quality.py](runner/test_quality.py) | gpt-6.2-sol | Regression | 0 | 9 | 0 | Discovery includes tracked and untracked tests and C++ helpers. |
| [test_runs.py](runner/test_runs.py) | gpt-6.2-sol | Regression | 0 | 3 | 0 | Synthetic protocol transcripts distinguish missing, repeated, out-of-order and conflicting results from complete runs. |
| [test_selection.py](runner/test_selection.py) | gpt-6.2-sol | Regression | 0 | 3 | 0 | The CI selection controls exercise a rename, deletion, additions, a claim edit and shared-input changes against temporary Git commits. |
| [test_standards.py](runner/test_standards.py) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Synthetic mutations exercise the standards gate and distinguish a related claim from a direct example. |

### `tests/serializer`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [serializer_ieee802154.test](serializer/serializer_ieee802154.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The four legacy packets produced by the PCAP reader must reserialize unchanged. |
| [serializer_ieee802154_enhanced.test](serializer/serializer_ieee802154_enhanced.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The enhanced and opaque-security packets produced by the PCAP reader round-trip. |

### `tests/serializer/lib/fillers`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [ChunkFillers_mqtt.cc](serializer/lib/fillers/ChunkFillers_mqtt.cc) | gpt-6.1-terra | Regression | 0 | 1 | 0 | MQTT fillers exercise type-specific content and a refusal. |
| [ChunkFillers_mqttsn.cc](serializer/lib/fillers/ChunkFillers_mqttsn.cc) | Baseline | Regression | 0 | 1 | 0 | MQTT-SN fillers derive packet input from literal vectors. |

### `tests/serializer/pcap/generated`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [ieee802154-e102-no-fcs.pcap](serializer/pcap/generated/ieee802154-e102-no-fcs.pcap) | gpt-6.1-terra | Regression | 0 | 1 | 0 | The capture contains 13 complete records under link type 230. |
| [ieee802154-e102-with-fcs.pcap](serializer/pcap/generated/ieee802154-e102-with-fcs.pcap) | gpt-6.1-terra | Regression | 0 | 1 | 0 | The capture contains 13 complete records under link type 195. |
| [ieee802154-m1-no-fcs.pcap](serializer/pcap/generated/ieee802154-m1-no-fcs.pcap) | gpt-6.1-terra | Regression | 0 | 1 | 0 | The capture contains 2 complete records under link type 230. |
| [ieee802154-m1-with-fcs.pcap](serializer/pcap/generated/ieee802154-m1-with-fcs.pcap) | gpt-6.1-terra | Regression | 0 | 1 | 0 | The capture contains 2 complete records under link type 195. |

### `tests/serializer/tools`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [generate_ieee802154_enhanced_vectors.py](serializer/tools/generate_ieee802154_enhanced_vectors.py) | gpt-6.1-terra | Regression | 0 | 1 | 0 | The generator writes paired capture streams from the same literal enhanced-frame list. |
| [generate_ieee802154_vectors.py](serializer/tools/generate_ieee802154_vectors.py) | gpt-6.1-terra | Regression | 0 | 1 | 0 | The generator constructs two captures of an ACK and a data frame with and without a computed FCS. |

### `tests/unit`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [BleChannelMap.test](unit/BleChannelMap.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The LE channel centers match the physical index table and CSA #1 retains the unmapped sequence across a change of map. |
| [BlePacket.test](unit/BlePacket.test) | gpt-6.1-terra | Mixed | 2 | 3 | 0 | An LE 1M advertising packet has a one-octet preamble followed by the advertising Access Address and the supplied PDU fields. |
| [BlePeerPackets.test](unit/BlePeerPackets.test) | gpt-6.1-terra | Mixed | 10 | 3 | 0 | A modeled legacy SCAN_REQ represents random scanner and advertiser addresses in scanner-first order. |
| [BleTwoChannelSelection.test](unit/BleTwoChannelSelection.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | For a fixed two-channel map CSA #1 keeps used indices and remaps unused indices by parity in increasing channel order. |
| [CoapOptionBoundaries.test](unit/CoapOptionBoundaries.test) | gpt-6.1-terra | Supported | 2 | 0 | 0 | Option Delta is relative to the preceding number. Both delta and length change representation at 13 and 269. |
| [Dtls12CidSerializer_1.test](unit/Dtls12CidSerializer_1.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | For the tested CID sizes, serialization places the 48-bit sequence number before the CID and the CID before the length; parsing recovers the sequence number, CID size and length. |
| [Dtls12HandshakeSerializer_1.test](unit/Dtls12HandshakeSerializer_1.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In PSK ClientKeyExchange, an empty identity vector is encoded as 00 00. The body 00 01 is truncated because its length declares one identity byte. |
| [Dtls12RecordSerializer_1.test](unit/Dtls12RecordSerializer_1.test) | Baseline | Regression | 0 | 1 | 0 | Legacy record and nonce encodings preserve wide fields. |
| [Dtls12SessionStore_1.test](unit/Dtls12SessionStore_1.test) | gpt-6.1-terra | Regression | 0 | 1 | 0 | Legacy session IDs and tickets remain scoped by version and role. |
| [DtlsAckVector.test](unit/DtlsAckVector.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | An ACK vector uses a two-octet byte length and complete pairs of 64-bit epoch and sequence number fields. |
| [DtlsConnectionIdUpdateSerializer_1.test](unit/DtlsConnectionIdUpdateSerializer_1.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | The tested NewConnectionId and RequestConnectionId bodies use the RFC 9147 Section 9 vector and field framing. |
| [DtlsHandshakeFlight_1.test](unit/DtlsHandshakeFlight_1.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the flight unit, an ACK can cover previously handed-off handshake bytes after the sender divides the range into smaller fragments. |
| [DtlsHandshakeReassembly_1.test](unit/DtlsHandshakeReassembly_1.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The three tested conflicts on the five-byte message preserve its reservation and missing prefix. |
| [DtlsHeartbeatSerializer_1.test](unit/DtlsHeartbeatSerializer_1.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | For the tested heartbeat vector, decoding uses the declared payload length to separate two payload bytes from 16 padding bytes. |
| [DtlsRecordSerializer_1.test](unit/DtlsRecordSerializer_1.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | Selected plaintext and unified header fields serialize in the RFC 9147 record formats. |
| [DtlsRecordState_1.test](unit/DtlsRecordState_1.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | Direct record-state checks observe the recommended nearest-next reconstruction in the tested 8-bit and 16-bit rollover cases. The sampled sliding-window checks admit an unseen in-window value and reject repeated or too-old values. |
| [DtlsSessionStore_1.test](unit/DtlsSessionStore_1.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Client ticket lookup and selection filter the tested role and peer context. Server early admission permits the owning attempt and rejects changed ownership and exact expiry. |
| [DtlsTicketSelection_1.test](unit/DtlsTicketSelection_1.test) | gpt-6.1-terra | Regression | 0 | 1 | 0 | An empty key-share offer still requires a retry on each certificate fallback. |
| [Ieee802154AckFields.test](unit/Ieee802154AckFields.test) | gpt-6.1-terra | Supported | 2 | 0 | 0 | The immediate ACK with Frame Control 0x0002 carries its sequence number and two-octet FCS over the header. |
| [Ieee802154Address_1.test](unit/Ieee802154Address_1.test) | gpt-6.1-terra | Regression | 0 | 1 | 0 | Parsing, comparison and hashed-container lookup distinguish missing, short and full extended identities. |
| [Ieee802154Beacons_1.test](unit/Ieee802154Beacons_1.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | Legacy beacon content uses the specified octet layout in the tested packed Superframe Specification, GTS Info and Pending Address examples. |
| [Ieee802154Capture_1.test](unit/Ieee802154Capture_1.test) | gpt-6.1-terra | Regression | 0 | 1 | 0 | Stock INET round-trips two complete IEEE 802.15.4 ACK records with and without FCS. |
| [Ieee802154Commands_1.test](unit/Ieee802154Commands_1.test) | Baseline | Regression | 0 | 1 | 0 | Selected command contents match known octets and classify missing or surplus bytes. |
| [Ieee802154EnhancedPib_1.test](unit/Ieee802154EnhancedPib_1.test) | Baseline | Regression | 0 | 1 | 0 | Enhanced beacon settings are gated by profile and copied across writes. |
| [Ieee802154EnhancedSuperframeWire_1.test](unit/Ieee802154EnhancedSuperframeWire_1.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | For one input, the Simplified Superframe content and two GTS descriptors use the specified field layouts and direction bits. |
| [Ieee802154ExchangeTiming_1.test](unit/Ieee802154ExchangeTiming_1.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | For the supplied PHY and period arguments, the timing helper returns SIFS for 18 octets and LIFS for 19 octets; its fit predicate accepts equality and rejects a one-tick overrun. |
| [Ieee802154Fcs_1.test](unit/Ieee802154Fcs_1.test) | gpt-6.1-terra | Mixed | 1 | 1 | 0 | The two-octet FCS for the illustrated ACK header 02 00 6a is e4 79 in transmission octet order. |
| [Ieee802154FrameLayout_1.test](unit/Ieee802154FrameLayout_1.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | For the tested version-2 addressing and compression combinations, layout and decoded field presence match Table 7-2, and sequence presence matches the suppression flag. |
| [Ieee802154FrameWire_1.test](unit/Ieee802154FrameWire_1.test) | gpt-6.1-terra | Mixed | 1 | 1 | 0 | With legacy version 0 or 1 and the specified compression bit, the serialized header includes only the addressed PAN for one address, both PANs when different and only the destination PAN when equal. |
| [Ieee802154GtsState_1.test](unit/Ieee802154GtsState_1.test) | Baseline | Regression | 0 | 1 | 0 | Grants and advertisements share seven reservations but age separately. |
| [Ieee802154GtsWire_1.test](unit/Ieee802154GtsWire_1.test) | gpt-6.1-terra | Regression | 0 | 1 | 0 | Request flags survive reserved-bit injection and descriptor overflow is atomic. |
| [Ieee802154InformationElements_1.test](unit/Ieee802154InformationElements_1.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | For the tested version 2 frames, the parser reports bounded regions and the codec preserves the secured frame bytes on re-encode. |
| [Ieee802154MacPib_1.test](unit/Ieee802154MacPib_1.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The MAC PIB rejects a minimum backoff exponent of 9 with the maximum set to 8 and preserves the 56 sampled values. Retaining reset preserves the sampled values, and default reset restores them to the values of a fresh PIB with matching identity, sequence input and CCA duration. |
| [Ieee802154NestedElements_1.test](unit/Ieee802154NestedElements_1.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | The selected short and long Nested IE encodings use the specified descriptor fields and lengths within an MLME IE. |
| [Ieee802154PendingScale.test](unit/Ieee802154PendingScale.test) | gpt-6.2-sol | Regression | 0 | 2 | 0 | A full 1024-entry store refuses another transaction, distinguishes short and extended address 1 and excludes the expired head at time 5. The expiration batch follows insertion order. |
| [Ieee802154PendingTransactions_1.test](unit/Ieee802154PendingTransactions_1.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Repeated store lookups select the same FIFO entry per PAN and address and exclude it at its expiry time. |
| [Ieee802154SuperframeTiming_1.test](unit/Ieee802154SuperframeTiming_1.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | For the tested conventional orders, geometry returns the specified beacon, active and slot durations in symbols; BO 15 ignores SO and SO 15 has no active duration. A selected 24-bit timestamp conversion wraps at 2^24 16-microsecond periods. |
| [Ieee802154UnsecuredData.test](unit/Ieee802154UnsecuredData.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | An unsecured short-address data header encodes a clear Security Enabled bit with no auxiliary header. Frame Pending occupies bit four. |
| [Ipv6NdRegistrationWire.test](unit/Ipv6NdRegistrationWire.test) | gpt-6.1-terra | Regression | 0 | 1 | 0 | DAR and DAC vectors retain ownership fields. Raw options 99 and 255 and the selected Neighbor Solicitation vector survive the tested rewrites. |
| [LoRaWan.test](unit/LoRaWan.test) | gpt-6.2-sol | Regression | 0 | 5 | 0 | Selected DR5 symbol steps and DR5/DR0 downlink durations match the explicit-header LoRa calculation. |
| [LoRaWanFrameOptions.test](unit/LoRaWanFrameOptions.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | FOptsLen counts the options before application port 223, through the fifteen-octet limit. |
| [LoRaWanOptionLengths.test](unit/LoRaWanOptionLengths.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | FOptsLen represents zero through fifteen octets. Nonempty FOpts exclude FPort zero. A nonempty application payload has a port after the options. |
| [LoRaWanPeerPackets.test](unit/LoRaWanPeerPackets.test) | gpt-6.1-terra | Mixed | 6 | 3 | 0 | The Join-Request codec writes and reads FType 000, distinct 64-bit JoinEUI and DevEUI and a two-octet DevNonce in wire order. |
| [LowpanDatagramTags.test](unit/LowpanDatagramTags.test) | gpt-6.1-terra | Regression | 0 | 1 | 0 | The tag allocator blocks reuse until the guard expires even across wrap. |
| [LowpanDispatchAndIid.test](unit/LowpanDispatchAndIid.test) | gpt-6.2-sol | Supported | 4 | 0 | 0 | The prefix parser preserves page one across a second dispatch, restores page zero on F0, starts a new packet on zero and distinguishes IPHC 7F from ESC 40. |
| [LowpanExtensionNhcWire.test](unit/LowpanExtensionNhcWire.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | Selected extension NHC encodings preserve their EID and body bytes. The tested length boundary encodes a 255-octet body and rejects a 256-octet body. |
| [LowpanFragmentation.test](unit/LowpanFragmentation.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | For the tested sizes and modeled budgets, fragment plans cover the original datagram contiguously, align nonfinal ends, and fit the calculated wire budget. |
| [LowpanIphc.test](unit/LowpanIphc.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | The selected stateless IPHC encodings recover traffic class, flow label and link-local addresses. |
| [LowpanIphcAcceptMatrix.test](unit/LowpanIphcAcceptMatrix.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The decoder reconstructs the tested stateless link-local unicast pair across the four source and destination address modes, with or without a CID extension. |
| [LowpanLinkAddressMap.test](unit/LowpanLinkAddressMap.test) | gpt-6.1-terra | Regression | 0 | 1 | 0 | Alias lookup is reversible and next hops are interface specific. |
| [LowpanMeshWire.test](unit/LowpanMeshWire.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | For the six supplied Mesh headers, decoding and serializing fresh headers preserves the address-width choices, hop values and exact bytes. |
| [LowpanNativeAddress.test](unit/LowpanNativeAddress.test) | gpt-6.1-terra | Regression | 0 | 1 | 0 | The two extended endpoints retain their address mode through tag copying and serialization. |
| [LowpanNativeFrame.test](unit/LowpanNativeFrame.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | Native frame headers match the selected data and ACK vectors. |
| [LowpanNhcChains.test](unit/LowpanNhcChains.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | For the selected IPv6-in-IPv6 datagram, LOWPAN_NHC uses EID 7 with NH zero followed by LOWPAN_IPHC. For the selected extension chains, compressed headers are contiguous and UDP uses four-bit port suffixes with the checksum carried inline and the length omitted. The exact byte comparisons enforce the local choice to elide trailing padding and restore PadN on decode for the selected Hop-by-Hop and Destination Options headers. For the selected Hop-by-Hop header whose next-header value is 51, the extension uses NH zero and carries 51 inline. |
| [LowpanPagingWire.test](unit/LowpanPagingWire.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | The paging dispatch encodes page numbers in one octet and ESC is followed by a one-octet extension type. |
| [LowpanReassembly.test](unit/LowpanReassembly.test) | gpt-6.1-terra | Regression | 0 | 1 | 0 | Reassembly separates conflicts from overlap and enforces expiry. |
| [LowpanRecoveryPartition.test](unit/LowpanRecoveryPartition.test) | gpt-6.1-terra | Regression | 0 | 1 | 0 | Recovery partitioning constrains accepted ranges and selected edge sizes. |
| [LowpanRecoveryTags.test](unit/LowpanRecoveryTags.test) | gpt-6.1-terra | Regression | 0 | 1 | 0 | The recovery tag pool exhausts and reopens at the guard boundary. |
| [LowpanRecoveryWire.test](unit/LowpanRecoveryWire.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | The literal RFRAG vector decodes the tag, flags, sequence, size, and offset shown by the RFC 8931 header layout. |
| [LowpanRegistrationInfo.test](unit/LowpanRegistrationInfo.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Registration metadata distinguishes owner length and unknown transaction history. |
| [LowpanStatefulContexts.test](unit/LowpanStatefulContexts.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | For the supplied RFC 6282 stateful address vectors, a present CID extension carries the separate source and destination selectors and CID clear selects context zero. The decoder reconstructs both IPv6 addresses from the selected contexts and the applicable inline or link-layer bits. |
| [LowpanUdpNhc.test](unit/LowpanUdpNhc.test) | gpt-6.1-terra | Mixed | 1 | 1 | 0 | With C=0 each tested UDP NHC port mode carries the expected inline port bits and checksum octets while omitting the UDP length. |
| [LowpanUncompressedDispatch.test](unit/LowpanUncompressedDispatch.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | The uncompressed IPv6 dispatch is the single octet 0x41. |
| [Lwm2mSenmlValues.test](unit/Lwm2mSenmlValues.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | SenML CBOR represents names and numeric, string, Boolean and opaque values with integer labels 0, 2, 3, 4 and 8 respectively. String and opaque data use distinct CBOR types. |
| [MiotPcapReader.test](unit/MiotPcapReader.test) | gpt-6.1-terra | Regression | 0 | 3 | 0 | MIoT returns only captured bytes and marks truncated chunks incomplete. |
| [Mqtt311Fields.test](unit/Mqtt311Fields.test) | gpt-6.1-terra | Supported | 10 | 0 | 0 | The level 4 encoder uses fixed flags 0010 on PUBREL, SUBSCRIBE and UNSUBSCRIBE, and 0000 on CONNECT, SUBACK and DISCONNECT. |
| [Mqtt311TopicBytes.test](unit/Mqtt311TopicBytes.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | A QoS 0 PUBLISH retains the UTF-8 bytes for U+FEFF in its leading length-prefixed Topic Name. |
| [Mqtt5FieldBoundaries.test](unit/Mqtt5FieldBoundaries.test) | gpt-6.1-terra | Supported | 3 | 0 | 0 | Each defined non-PUBLISH control packet requires the specified reserved flag values. |
| [Mqtt5RemainingLength.test](unit/Mqtt5RemainingLength.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | The MQTT 5 codec emits the shortest Remaining Length encoding on either side of 128 and 16384. |
| [MqttPeerPackets.test](unit/MqttPeerPackets.test) | gpt-6.1-terra | Supported | 29 | 0 | 0 | The CONNECT codec preserves Receive Maximum, Maximum Packet Size, Topic Alias Maximum and both information-request flags. |
| [MqttSnExtendedLength.test](unit/MqttSnExtendedLength.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | The three-octet Length includes the whole WILLMSG, supports short messages and represents at most 65535 octets. |
| [PeerExchange.test](unit/PeerExchange.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | MIoT serializes MQTT CONNECT and QoS 1 PUBLISH at levels 4 and 5 and a CoAP GET and a DTLS 1.2 ClientHello, and parses the paired response vectors. |
| [PeerHeaders.test](unit/PeerHeaders.test) | gpt-6.1-terra | Supported | 4 | 0 | 0 | A first OpenSSL handshake record yields the expected content type, wire version, zero epoch and sequence, and 119-byte length. |
| [Rfc6282MulticastHeader.test](unit/Rfc6282MulticastHeader.test) | gpt-6.2-sol | Supported | 2 | 0 | 0 | Stateless eight-bit multicast IPHC expands to ff02::00XX. |
| [Rfc9147InnerContent.test](unit/Rfc9147InnerContent.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The modeled DTLS receiver removes trailing zero padding and returns application type 23 while preserving zero-valued content bytes. |
| [RplControlProfile.test](unit/RplControlProfile.test) | gpt-6.2-sol | Supported | 16 | 0 | 0 | An unsecured DIO carries its instance, version, rank, mode, DTSN and DODAGID in the base format. |
| [SchcDatagrams.test](unit/SchcDatagrams.test) | gpt-6.1-terra | Regression | 0 | 3 | 0 | The parsed uplink rule and default downlink rule map two fixed 60-byte IPv6/UDP datagrams to port 30 with exact 14- and 15-byte residues and reconstruct the original bytes. |
| [SchcSessionIid.test](unit/SchcSessionIid.test) | gpt-6.1-terra | Mixed | 1 | 3 | 0 | For the Figure 6 DevEUI and AppSKey, rule 30 selects the first eight octets of the specified CMAC as the device IID in both directions. |
| [SixTischConcurrentRequest.test](unit/SixTischConcurrentRequest.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The responder queues RC_RESET for a second same-direction Request received before the first Response is sent. Its schedule links match the original at the checked points. |
| [SixTischJoinReserved.test](unit/SixTischJoinReserved.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | The receiver ignores reserved bits in Join Information. The encoder follows the recommendation to clear those bits. The optional proxy IID occupies eight octets and network ID at most sixteen. |
| [SixTischPeerSchedules.test](unit/SixTischPeerSchedules.test) | gpt-6.2-sol | Supported | 3 | 0 | 0 | A three-step ADD completes with the same cell in complementary directions at the two peers. A concurrent same-direction COUNT elicits RC_RESET before the initiator processes the ADD response. |
| [SixTischProfile.test](unit/SixTischProfile.test) | gpt-6.2-sol | Mixed | 12 | 1 | 0 | A 6P responder returns a version-zero error Response to an unsupported version Request. |
| [ThreadMleMessages.test](unit/ThreadMleMessages.test) | gpt-6.1-terra | Regression | 0 | 2 | 0 | Six local MLE message bodies for commands 9 through 14 decode with counter 0x01020304 and re-encode byte for byte. |
| [TlsHandshakeParameters_1.test](unit/TlsHandshakeParameters_1.test) | gpt-6.1-terra | Regression | 0 | 1 | 0 | Certificate selection honors local preference order among compatible offered choices. |
| [TlsHandshakeSerializer_1.test](unit/TlsHandshakeSerializer_1.test) | Baseline | Regression | 0 | 1 | 0 | TLS and DTLS bodies preserve different cookie framing and selected lengths. |
| [TlsNewSessionTicket_1.test](unit/TlsNewSessionTicket_1.test) | gpt-6.1-terra | Regression | 0 | 1 | 0 | Session ticket serialization preserves fields and rejects truncation. |
| [TschProfile.test](unit/TschProfile.test) | gpt-6.2-sol | Supported | 7 | 0 | 0 | The three-slot transmit link recurs at ASNs 4 and 7 when the five-slot link is inactive. |
| [TschScheduleChanges.test](unit/TschScheduleChanges.test) | gpt-6.2-sol | Regression | 0 | 2 | 0 | At ASN 0 without backoff, selection favors the shared link initially and the dedicated link after removing and re-adding the shared link. With backoff the dedicated link wins and the skip flag reflects whether the shared link is present. |

### `tests/validation/ieee802154`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [check_captures.py](validation/ieee802154/check_captures.py) | gpt-6.1-terra | Supported | 1 | 0 | 0 | For a selected --ack-fcs capture, the helper checks for one complete record containing the immediate ACK and two-octet FCS of the IEEE example. |
| [check_managed_example.py](validation/ieee802154/check_managed_example.py) | Baseline | Regression | 0 | 1 | 0 | Exactly one typed and one serialized run report the selected managed exchange totals. |
| [check_slotted_capture.py](validation/ieee802154/check_slotted_capture.py) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the supplied capture, the expected number of DATA records and every ACK record carry the same data sequence number (DSN). |

### `tests/validation/lorawan`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [check_uplinks.py](validation/lorawan/check_uplinks.py) | gpt-6.2-sol | Supported | 3 | 0 | 0 | Three new uplinks span the 16-bit boundary without resetting the server counter. |
