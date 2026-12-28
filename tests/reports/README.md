# Independent test reviews

A fixture may have changed since a review. For current claims, check
[test status](../STATUS.md). For changes, follow the [review
workflow](../quality/README.md). Each report records the sources the
reviewers saw, what they checked and where the evidence stopped.

| Review | Scope | Findings |
| --- | --- | --- |
| [47 · Suite audit and qualification, 28 December 2026](black-box/47/README.md) | 923 files and 1,338 claims at `eed9b6b` | All [803 fixtures](black-box/47/native.csv) passed both builds. [130 claims challenged](black-box/47/findings.csv). [540 of 604 decisions](black-box/47/coverage.csv) retain an unchallenged example. |
| [46 · Live codec exchanges](black-box/46/README.md) | Five MQTT and CoAP requests and a DTLS ClientHello | MIoT decoded the loopback replies in debug and release. |
| [45 · Standards boundaries](black-box/45/README.md) | Ten native fixtures and seven additional register entries | Both builds passed. A first-octet discard check also supplies a direct example for a previously open decision. |
| [44 · Remaining regression findings](black-box/44/README.md) | 19 MQTT, MQTT-SN, CoAP and IEEE 802.15.4 fixtures | Both builds passed. All 165 challenges from review 36 now have individual dispositions. |
| [43 · DTLS regression evidence](black-box/43/README.md) | 45 DTLS fixtures and one shared helper | Both builds passed. Ticket, path and record checks now compare actual inputs and outcomes. |
| [42 · Probe assertions in both builds](black-box/42/README.md) | 28 6LoWPAN and MQTT family fixtures | All passed debug and release, including stricter tag reuse timing. |
| [41 · Unit test boundaries](black-box/41/README.md) | Six regression findings and one updated register fingerprint | All six fixtures passed both builds. |
| [40 · Regression checks across events and restarts](black-box/40/README.md) | 20 findings, 17 native fixtures, two scenario checkers and runner controls | All native fixtures, five protocol groups and 55 LoRaWAN cases passed both builds. |
| [39 · Protocol observations and timing](black-box/39/README.md) | 29 fixtures and a shared helper | All priority-two and priority-three findings adjudicated. Four priority-four findings also addressed. |
| [38 · Production faults and verification controls](black-box/38/README.md) | Four native fixtures, seven isolated faults and 25 Python tests | Each original passed and each fault triggered its expected diagnostic in release. |
| [37 · Priority-one corrections](black-box/37/README.md) | 18 findings across 14 fixtures affecting 26 decisions | All passed in both builds and all 14 release controls rejected the altered expectation. |
| [36 · Suite audit and qualification, 27 December 2026](black-box/36/README.md) | All 910 files and 1,319 claims, including the 374 files from the review 32 baseline | All 793 native fixtures passed both builds. [165 claims challenged](black-box/36/findings.csv). [546 of 597 decisions](black-box/36/coverage.csv) retain an unchallenged example. |
| [35 · MQTT 5 malformed DISCONNECT, 27 December 2026](black-box/35/README.md) | 16 runs in each build | Both receiving roles now distinguish all 15 invalid flag values from the valid form. |
| [34 · Packet evidence and model corrections, 27 December 2026](black-box/34/README.md) | 25 files and 122 claims | 571 of 596 entries have examples. All 792 native fixtures passed both builds and seven release mutations were detected. |
| [33 · Standards gaps and model corrections, 27 December 2026](black-box/33/README.md) | 182 claims in 33 files | 478 of 507 entries have direct examples. All 783 native fixtures passed both builds. Five additional probes exposed IPv6 discrepancies. |
| [32 · Full debug and release qualification, 27 December 2026](black-box/32/README.md) | 768 native fixtures, examples, showcases and controls | All 1,536 native invocations passed. The report explains how to count retries in packet captures. |
| [31 · Reviewing shared test inputs, 27 December 2026](black-box/31/README.md) | 49 claims in 38 files | The review gate now covers shared networks, capture vectors, the integration list and the verification workflow. |
| [30 · Release probes and continuous verification, 27 December 2026](black-box/30/README.md) | 12 claims in 8 files | The runner enables assertions inside temporary release probes while retaining the release libraries. |
| [29 · Standards examples and DTLS correction, 27 December 2026](black-box/29/README.md) | 11 claims in 9 files | The reviewed examples below cover individual decisions in specified profiles. |
| [28 · Application delivery and endpoint identity, 27 December 2026](black-box/28/README.md) | 25 claims in 15 files | The DTLS demonstrations require callbacks from both endpoints. |
| [27 · DTLS lifecycle and selection, 27 December 2026](black-box/27/README.md) | 4 claims in 4 files | Each restarted client offered the external identity. |
| [26 · Lifecycle and release checks, 27 December 2026](black-box/26/README.md) | 4 claims in 4 files | The MQTT publisher connected again after each restart. |
| [25 · MQTT-SN length encoding, 27 December 2026](black-box/25/README.md) | 2 claims in 1 files | Both 255- and 256-byte WILLMSG datagrams round-tripped. |
| [24 · MQTT-SN Will delivery, 27 December 2026](black-box/24/README.md) | 6 claims in 6 files | The observer distinguished a retained Will from a replacement and saw no original Will in the clean and deletion cases. |
| [23 · MQTT-SN topic isolation and recovery, 27 December 2026](black-box/23/README.md) | 3 claims in 3 files | Two clients used the same topic number for different names. |
| [22 · MQTT-SN acknowledgements, 27 December 2026](black-box/22/README.md) | 7 claims in 7 files | The client retried after stale and wrong-peer acknowledgements. |
| [21 · MQTT-SN sleep supervision, 27 December 2026](black-box/21/README.md) | 4 claims in 4 files | A second sleep request retained the queued publication across the original deadline. |
| [20 · MQTT-SN routing and Will recovery, 27 December 2026](black-box/20/README.md) | Five fixtures, one helper and [seven standards examples](black-box/20/evidence.csv) | Both builds passed all six cases. The Will used the restored shared connection. Each binary publication crossed three hops at its configured QoS. |
| [19 · MQTT-SN congestion and recovery, 27 December 2026](black-box/19/README.md) | Six fixtures, one helper and [nine standards examples](black-box/19/evidence.csv) | Both builds passed all 11 cases. The gateway received B during the pause and sent it at expiry. |
| [18 · MQTT-SN discovery and failover, 27 December 2026](black-box/18/README.md) | Four fixtures and [five standards examples](black-box/18/evidence.csv) | Both builds passed all eight cases. Only the partitioned sensor switched gateways and renewed its subscription. |
| [17 · MQTT-SN recovery and congestion, 27 December 2026](black-box/17/README.md) | Four fixtures and [three standards examples](black-box/17/evidence.csv) | Both builds passed all six cases. Checks distinguish duplicate delivery from identifier reuse, exercise a stale port and measure both congestion waits from receipt. |
| [16 · MQTT-SN gateway admission, 27 December 2026](black-box/16/README.md) | Seven fixtures, one helper and [six standards examples](black-box/16/evidence.csv) | Both builds passed all 13 cases. The tests distinguish the direct CONNACK requirement from MIoT’s choice of rejection reason for each broker code. |
| [15 · DTLS deadlines and rejection paths, 27 December 2026](black-box/15/README.md) | Seven fixtures, two helpers and [four standards examples](black-box/15/evidence.csv) | Both builds met all 12 fixture expectations. An offered PSK in HelloRetryRequest triggers alert 110 where RFC 8446 calls for 47. |
| [14 · DTLS fragmentation, reassembly and malformed handshakes, 26 December 2026](black-box/14/README.md) | Nine fixtures, four helpers and [eleven standards examples](black-box/14/evidence.csv) | All 25 cases passed in both builds, including 13 unchanged callers. All 17 release controls were detected. |
| [13 · DTLS post-handshake authentication, connection IDs and ACKs, 26 December 2026](black-box/13/README.md) | Twelve fixtures, two helpers and [eight standards examples](black-box/13/evidence.csv) | All 13 cases passed in both builds. All 13 release controls failed, including a one-byte overlap with an acknowledged fragment. |
| [12 · DTLS early data and resumption, 26 December 2026](black-box/12/README.md) | Thirteen fixtures, two helpers and [five standards examples](black-box/12/evidence.csv) | All 16 cases passed in both builds. All 13 release controls failed, including three failures caught by the per-run checker. |
| [11 · DTLS 1.3 ticket resumption, 26 December 2026](black-box/11/README.md) | Four fixtures, one helper and [two PSK selection examples](black-box/11/evidence.csv) | Both builds passed. All four release controls failed at the expected receiver. |
| [10 · DTLS path MTU discovery, 26 December 2026](black-box/10/README.md) | Twelve fixtures, two helpers and [RFC 8899 examples](black-box/10/requirements.csv) | Both builds passed. All 14 release controls failed as intended, including both cases with missing ICMP feedback. |
| [09 · DTLS delivery, timers and association isolation, 26 December 2026](black-box/09/README.md) | Sixteen fixtures, a shared helper and [updated examples](black-box/09/requirements.csv) | All 16 passed in both builds and rejected their release controls. Nine standards examples and ten local checks were reviewed. |
| [08 · CoAP and CoAP over DTLS, 26 December 2026](black-box/08/README.md) | Thirteen revised fixtures and the [updated matrix](black-box/08/requirements.csv) | All 13 passed in both builds. The reviews distinguish 13 standards examples from 14 local regression checks. |
| [07 · IEEE 802.15.4 and 6LoWPAN, 26 December 2026](black-box/07/README.md) | Fifteen revised fixtures and the [updated matrix](black-box/07/requirements.csv) | All 57 cases passed in both builds. The 15 release controls failed as intended. Reviewed examples cover 34 of 97 IEEE entries and 17 of 26 RFC 6282 entries. |
| [06 · PCAP reader, 26 December 2026](black-box/06/README.md) | Stock complete records and opt-in MIoT capture boundaries | Both fixtures passed in debug and release. The original truncated-record failure remains reproducible with INET 4.8.0. |
| [05 · MQTT 3.1.1, 26 December 2026](black-box/05/README.md) | Twelve revised fixtures and the [MQTT matrix](black-box/05/requirements.csv) | [756 of 757 baseline fixtures passed in debug](black-box/05/native.csv). All 12 revisions passed in both builds and rejected their negative controls. Reviewed examples cover 26 of 139 catalog entries. |
| [04 · DTLS and CoAP reruns, 26 December 2026](black-box/04/README.md) | Model changes with unchanged tests | All three protocol failures from review 03 passed in debug and release. The stock INET capture failure persists. |
| [03 · Individual standards reviews, 26 December 2026](black-box/03/README.md) | 231 fresh file reviews and a [matrix of 481 catalog entries](black-box/03/requirements.csv) | [749 of 753 debug fixtures passed](black-box/03/native.csv). Three fixtures expose DTLS and CoAP discrepancies. One INET failure persists. |
| [02 · Standards audit, 26 December 2026](black-box/02/README.md) | 828 claims across 789 files in eight independent batches | [233 direct checks, 255 partial checks, 193 model or tool checks and 147 gaps](black-box/02/assessments.csv). All 254 focused debug reruns passed. |
| [01 · 26 December 2026](black-box/01/README.md) | 785 existing files, then individual reviews of 17 changed and four new files | [751 of 752 debug fixtures passed](black-box/01/native.csv). One stock INET capture issue and 156 weak claims remained. |

For a new suite review, add the next numbered directory under `black-box/`.
Include the input revision, evidence, reference editions where relevant,
execution environment and limitations. Keep follow-ups with that review.
Link the new report here and in the introduction to [STATUS.md](../STATUS.md).
