# MIoT standards review 02

**233 of 828 existing claims directly check a standards rule for the
tested inputs.** Another 255 check part of a rule or combine it with a
local choice. A test can, for example, check a response code without
checking when the response arrives or what the other fields contain.

The review started with the claims in place on 26 December 2026.
Requirements without a corresponding test never entered the count.
These results can't tell you what fraction of a standard MIoT implements.

Use the [assessment register](assessments.csv) to find the test path,
original claim, applicable clause and observation. Filter `assessment` by
`direct` for standards examples or by `gap` for counterexamples and
conflicts. Search for a number such as `RFC 7252` in `reference` to see
cases for a particular document. The [live register](../../../quality/claims.csv)
records separately reviewed changes.

## Results by batch

| Batch | Files | Claims | Direct | Partial | Model or tool | Gap |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| `dtls1` · DTLS 1.3, first group | 101 | 101 | 32 | 42 | 15 | 12 |
| `dtls2` · DTLS 1.3, second group | 159 | 159 | 49 | 65 | 27 | 18 |
| `dtls3` · DTLS 1.2, modules, helpers and codecs | 139 | 139 | 37 | 40 | 42 | 20 |
| `lowpan` · 6LoWPAN and dependencies | 115 | 116 | 38 | 25 | 43 | 10 |
| `ieee` · IEEE 802.15.4 and capture checks | 93 | 99 | 36 | 38 | 22 | 3 |
| `coap` · CoAP and CoAP over DTLS | 39 | 55 | 16 | 11 | 8 | 20 |
| `mqtt` · MQTT and MQTT-SN | 126 | 126 | 25 | 29 | 14 | 58 |
| `other` · scenarios and runners | 17 | 33 | 0 | 5 | 22 | 6 |
| **Total** | **789** | **828** | **233** | **255** | **193** | **147** |

A **direct** check distinguishes a specified behavior for the selected
role and inputs. It can cover one branch of an optional feature or a
recommendation. **Partial** means the test measures a related outcome or
combines a requirement with additional local expectations. **Model** covers
a local contract, scenario, tool or policy. **Gap** means a counterexample
can pass or an expectation conflicts with the reference. Some gaps concern
purely local behavior. Blank references indicate no specific standards
clause was assigned.

A test can cover several claims, and a rule can appear in several tests.
Each original claim counts once, even when it combines several checks.

## Changes to the live register

Of the 147 gaps, 126 were already marked weak. Fresh reviewers examined
all 21 additional findings. **18 claims became weak and three became
unresolved**. The unresolved cases concern DTLS port changes, the alert
for an unoffered version and the encoding of an empty identity. The
review also clarified the local deadline in `radio-070`.

The [individual review records](../../../quality/reviews.csv) cover 30
files for this follow-up, including eight selected standards examples.
Seven existing claims became supported and one checksum claim was added,
bringing the live register to 829 claims. The other direct findings remain
visible in the audit table with their previous live verdicts. A batch finding
alone does not qualify as a fresh review of changed claim text. No fixture
or model code changed during this standards review.

## What a direct check looks like

| Claim | What must happen for this case to pass | Limit |
| --- | --- | --- |
| [lowpan-053](../../../unit/LowpanUncompressedDispatch.test) | The serializer emits exactly `41` in hexadecimal and the parser consumes an independently supplied `41`. This is the uncompressed IPv6 dispatch in [RFC 4944 §5.1](https://www.rfc-editor.org/rfc/rfc4944.html#section-5.1). | The single octet says nothing about the IPv6 packet that follows. The comparisons require debug. |
| [lowpan-038](../../../unit/LowpanIphc.test) | Four literal IPv6 header encodings exercise the traffic class and flow label combinations in [RFC 6282 §3.2.1](https://www.rfc-editor.org/rfc/rfc6282.html#section-3.2.1), catalog entry `RFC6282-TF-1`. | The debug checks cover selected field values and link-local addresses. |
| [radio-053](../../../protocol/coap/Rfc7252ConfirmableRetry.test) | A silent IPv4 peer forces sends with the same Message ID at offsets T, 3T, 7T and 15T. Successive waits therefore double as in [RFC 7252 §4.2](https://www.rfc-editor.org/rfc/rfc7252.html#section-4.2), catalog entry `RFC7252-CON-1`. | T is the measured initial wait. Three seeds cannot establish its probability distribution. The IPv6 case only requires completion. |
| [mqtt-038](../../../protocol/mqtt/MqttWill.test) | After TCP closure without DISCONNECT, a subscriber receives the Will on `factory/status` with byte `ff`. See [MQTT 3.1.1 §3.1.2.5](https://docs.oasis-open.org/mqtt/mqtt/v3.1.1/os/mqtt-v3.1.1-os.html), `MQTT-3.1.2-8`. | This exercises one cause of connection loss and a bounded observation period. |
| [mqtt-061](../../../protocol/mqttsn/MqttSnGatewayQosTwoDuplicate.test) | The gateway replies to repeated QoS 2 messages and allows identifier 7 to be reused. A downstream observer receives one `41` and one `42` in hexadecimal. See [MQTT-SN 1.2 §§5.4.14 and 6.6](https://www.oasis-open.org/committees/download.php/66091/MQTT-SN_spec_v1.2.pdf). | The sensor injects duplicates. The count is measured at the observer, with no count at the gateway handoff. |
| [dtls-272](../../../protocol/dtls/Rfc9147PostHandshakeAuth.test) | Two post-handshake CertificateRequest contexts on one connection differ as required by [RFC 8446 §4.3.2](https://www.rfc-editor.org/rfc/rfc8446.html#section-4.3.2). | Two different values cannot establish unpredictability. |
| [dtls-078](../../../protocol/dtls/Rfc9146ConnectionIdPeerLength.test) | The client Finished record carries the peer-selected identifier `a1 a2 a3` as in [RFC 9146 §§3–4](https://www.rfc-editor.org/rfc/rfc9146.html#section-3). | The check covers a single identifier length and direction. |

One broad claim can mix several kinds of evidence. For example,
[radio-106](../../../unit/Ieee802154Fcs_1.test) includes the known frame
check sequence for an acknowledgement and how a decoder preserves corrupt
bytes. The batch rated the combination partial. The live register splits out
`radio-ack-fcs` for the one checksum vector in IEEE Std 802.15.4-2024
§7.2.11, catalog entry `IEEE802154-WIRE-14`. For header octets `02 00 6a`
the expected checksum octets in transmission order are `e4 79`.

## Where a passing run can mislead

### Expectations to resolve first

- [dtls-351](../../../protocol/dtls/Rfc9147VersionNegotiationUnoffered.test)
  expects alert 70. For an unoffered version selected in
  `supported_versions`, [RFC 8446 §4.2.1](https://www.rfc-editor.org/rfc/rfc8446.html#section-4.2.1)
  specifies alert 47. The tap also rewrites the cipher suite. Require the
  version edit to reach the client, keep the suite fixed and test an
  unoffered suite separately. A server finding no common version is a
  different case.
- [dtls-088](../../../protocol/dtls/Rfc9146MigrationNoPermission.test)
  expects a drop after a port change and delivery only on reuse of the
  record number. [RFC 9146 §6](https://www.rfc-editor.org/rfc/rfc9146.html#section-6)
  preserves delivery of verified records even when the peer address stays
  unchanged. Check the first record's validity and correlate the drop
  with that record before inferring why it was discarded.
- [dtls-354](../../../unit/Dtls12HandshakeSerializer_1.test) treats
  `00 00` as a decoding error for a pre-shared key identity.
  [RFC 4279 §2](https://www.rfc-editor.org/rfc/rfc4279.html#section-2)
  permits a length of zero in that field. Separate the ability to parse
  the value from a local policy to refuse an unknown identity.
- [radio-083](../../../protocol/coap/Rfc9175RequestTag.test) directly checks
  two independent tagged commits. An additional case expects 4.02 for a
  nine-octet Request-Tag. [RFC 9175 §3.2.1](https://www.rfc-editor.org/rfc/rfc9175.html#section-3.2.1)
  makes the option elective with a maximum length of eight.
  [RFC 7252 §§5.4.1 and 5.4.3](https://www.rfc-editor.org/rfc/rfc7252.html#section-5.4.3)
  call for ignoring such an option in a request. Also, the historical
  `RFC9175-RTAG-1` catalog lists option 38. The assigned number is 292.
- [radio-079](../../../protocol/coap/Rfc7959BlockErrorsAndGc.test)
  exercises a declared size over the local limit without assembling an
  oversized body. A separate case expects 4.08 for a final ten-byte block
  with Size1 equal to 20. [RFC 7959 §4](https://www.rfc-editor.org/rfc/rfc7959.html#section-4)
  treats Size1 as an estimate. The M bit determines whether more blocks
  follow. Test finality independently of the size estimate.

### Missing observations

- [radio-070](../../../protocol/coap/Rfc7641ObserveFreshness.test) describes
  a 26.05 s ceiling and accepts a matching refresh at 26.5 s. The predicate
  allows 27 s. [RFC 7641 §3.3.1](https://www.rfc-editor.org/rfc/rfc7641.html#section-3.3.1)
  recommends waiting at least a randomized interval of 5–15 s after expiry.
  The absolute deadline is local. The catalog entry `RFC7641-FRESH-1`
  overstates the obligation to refresh.
- [mqtt-059](../../../protocol/mqttsn/MqttSnGatewayQosOne.test) checks QoS
  and topic on the first PUBLISH. On retry it checks only the duplicate
  flag, identifier and payload. A different topic could pass.
- [dtls-010](../../../protocol/dtls/Rfc6347Handshake.test) checks markers for
  two large datagrams. The driver records the first byte. Truncation after
  that byte could pass. Compare both lengths and all bytes in each direction.
- [app-008](../../../../showcases/applications/drone/scenario.py) counts
  20 deliveries within contact windows. A repeated sample can hide a missing
  one. In an isolated replay the checker accepted equal-length events
  without sample identities. This finding concerns the Python check.

## Sources and verification

Eight independent reviewers worked in batches on the same candidate Git
tree `8db48c5c9175646f63005db12227b271c9136285`, based on
`012a9cadfa026728244e95446f1a45f8c32651c6`. The [file list](files.csv)
pins the SHA-256 of every reviewed file even if the temporary tree is
unavailable. The [input register](../01/claims.csv) and
[previous reviews](../01/reviews.csv) preserve the starting point.

Reviewers examined fixtures, active configurations, scripted peers,
test-side helpers and assertion behavior before comparing the claims.
They received no previous verdicts or model implementation. Reconciliation
retained concrete counterexamples from review 01. For example, an unchanged
receiver marker would still pass if a tap never shortened a record header
in `dtls-326`. Each original ID and path was matched to exactly one assessment.
The eight batches have disjoint file lists.

The [source manifest](standards.csv) identifies the RFC Editor texts,
OASIS MQTT standard, IBM MQTT-SN specification and the unamended IEEE
802.15.4-2024 PDF. The [catalog manifest](catalogs.csv) identifies the
historic INET requirement catalogs used as a guide. In an INET checkout
with the listed objects, use `git show COMMIT:PATH` with that row's
`inet_commit` and `path`. The original specification takes precedence.
Section checks used RFC headings, IEEE clause labels and table or figure
identifiers, and MQTT section and requirement identifiers. A matching
identifier tells you the reference exists. To decide whether the rule
applies, check the role and inputs the test exercises.

### Execution

All **254 native debug reruns passed** with OMNeT++ 6.5.0 and INET 4.8.0.
These include the native files with direct findings, the newly identified
gaps and selected follow-ups. A blank `debug_rerun` in [files.csv](files.csv)
means no new native run was counted. The [full debug results](../01/native.csv)
still include the [capture reader failure](../01/README.md#what-failed).
Native `ASSERT` checks require debug. No release conformance is inferred.

Scapy 2.8.0 also checked both legacy capture vectors and all six sender
captures from the slotted retry fixture. All 20 application traces matched
the saved gallery in release. See the [run instructions](../../../README.md).
Counterexamples describe what the assertions allow. They do not establish
that the simulator produced those outcomes.
