# Standards review 03

**224 claims directly check a standards rule for the tested inputs.**
The [requirements matrix](requirements.csv) links reviewed examples to
131 of 481 selected catalog entries. Some standards have no catalog here.

**749 of 753 native fixtures passed in debug.** The version-only DTLS
negotiation test now passes. Three fixtures expose [DTLS and CoAP
discrepancies](#expectations-and-observations) with the model unchanged.
The [capture-reader failure](../01/README.md#what-failed) remains a
separate INET issue. A **supported** claim describes what an assertion
requires. [Run results](#run-results) tell you whether the simulator
satisfies it.

## How to use the evidence

1. Start with a requirement ID or topic in [requirements.csv](requirements.csv).
   The `examples` column lists claims that demonstrate a specific part of that
   topic. The `related` column points to other checks worth investigating.
2. Look up a claim ID in [evidence.csv](evidence.csv). Read the exact
   proposition, citation and limits. For example, `radio-ack-fcs` checks
   the two frame check sequence (FCS) octets for one acknowledgement
   (ACK) header. It cannot establish that a
   receiver discards every frame with a bad checksum.
3. Look up the file in [native.csv](native.csv) for the outcome and
   [reviews.csv](reviews.csv) for the independent review. The live
   [claim register](../../../quality/claims.csv) and
   [status report](../../../STATUS.md) may change after this snapshot.

A search by document in `reference` also finds checks beyond the catalogs.
For example, the two revised DTLS 1.2 tests for empty connection IDs
cite RFC 9146, which has no catalog here.

## Requirements by source

The table counts **catalog entries**. Each may link to several tests.
An **example** checks at least one case under the topic. It can fail
at runtime. **Related only**
means the links provide leads, without a verified example for this entry.
An **unlinked** row has no identified link in this review. A relevant
fixture may exist with a different claim. The four **outside profile**
entries apply to WebSockets. The [MQTT model](../../../../doc/project/evidence/model/mqtt/requirements.md)
uses TCP. Applicability of the other entries needs a separate assessment.

| Source | Example | Related only | Unlinked | Outside profile | Total |
| --- | ---: | ---: | ---: | ---: | ---: |
| IEEE 802.15.4-2024 | 22 | 44 | 31 | 0 | 97 |
| MQTT-SN 1.2 | 11 | 10 | 0 | 0 | 21 |
| MQTT 3.1.1 | 7 | 25 | 103 | 4 | 139 |
| RFC 4944 | 13 | 4 | 3 | 0 | 20 |
| RFC 6282 | 14 | 5 | 7 | 0 | 26 |
| RFC 6690 | 0 | 2 | 1 | 0 | 3 |
| RFC 6775 | 8 | 3 | 11 | 0 | 22 |
| RFC 7252 | 17 | 5 | 4 | 0 | 26 |
| RFC 7641 | 3 | 2 | 2 | 0 | 7 |
| RFC 7959 | 4 | 1 | 2 | 0 | 7 |
| RFC 8025 | 4 | 0 | 3 | 0 | 7 |
| RFC 8066 | 4 | 0 | 3 | 0 | 7 |
| RFC 8200 | 2 | 6 | 24 | 0 | 32 |
| RFC 8446 | 5 | 1 | 0 | 0 | 6 |
| RFC 8505 | 2 | 5 | 12 | 0 | 19 |
| RFC 8930 | 0 | 4 | 5 | 0 | 9 |
| RFC 8931 | 1 | 5 | 12 | 0 | 18 |
| RFC 9147 | 13 | 0 | 0 | 0 | 13 |
| RFC 9175 | 1 | 0 | 1 | 0 | 2 |
| **All catalog entries** | 131 | 122 | 224 | 4 | 481 |

The [19 catalog revisions](../02/catalogs.csv) select particular topics.
For instance, the IEEE catalog covers selected base-standard rules.
The separate enhanced-frame catalog was outside this inventory.
The MQTT catalog enumerates 139 numbered identifiers. The model's
clause-level mapping gives useful starting points for them, but a clause
can contain several independent requirements. We only count a numbered
MQTT example when the reviewed claim names that identifier.

Use `catalog_locator` to navigate the historical catalog. The reference
on the claim gives the primary clause used in the review. The topic
summaries correct two issues from [review 02](../02/README.md).
Request-Tag uses option number 292, and the Observe entry describes
recommended timing when refreshing. The original standards take precedence
over catalog wording. Neither the catalogs nor the examples establish a
percentage of protocol conformance.

One example shows the difference between case count and topic count.
[LowpanIphcReceiveMatrix](../../../module/LowpanIphcReceiveMatrix.test)
supplies 1,280 literal compressed IPv6 inputs. The combinations vary the
traffic class and flow label fields, hop limit, source and destination
address modes and context identifier. A single supported claim,
`lowpan-071`, points to several RFC 6282 topics. Its evidence is limited
to the tested receive path and address combinations.

Use the limits in each row to decide what to test next. In
[mqtt-024](../../../protocol/mqtt/MqttFailureHandling.test) the receiver closes
after a CONNECT header with an invalid flag and a zero Remaining Length.
This checks the closure outcome for that input. A receiver that rejects
only the length could also pass. To isolate flag handling, first establish
a valid CONNECT control and then change just the reserved bit.

For `RFC7252-MATCH-1` the example checks client response matching.
The historical catalog also suggests silence for unmatched Non-confirmable
responses. [RFC 7252 §4.3](https://www.rfc-editor.org/rfc/rfc7252.html#section-4.3)
allows a matching Reset when rejecting one. The
[matching test](../../../protocol/coap/Rfc7252ResponseMatching.test)
observes that permitted choice for two rejected replies.

## What changed after individual review

The [batch audit](../02/README.md) identified 233 direct checks. Seven
already had individual support, and a separate FCS claim had been split
out of a broader check. The remaining 226 findings span 223 files.

Of these 226 findings, **206** now have a supported claim,
**15** record a narrower regression check and **5** have a
counterexample. The register as a whole contains 224 supported claims,
434 regression checks and 173 weak claims. All three previously
unresolved expectations now have a decision. A weak claim includes a
suggested next check in the evidence table.

- [dtls-246](../../../protocol/dtls/Rfc9147PackedClientHelloConflict.test)
  checks two conflicting fragments sent together. The cited
  [retransmission guidance](https://www.rfc-editor.org/rfc/rfc9147.html#section-5.5)
  concerns bytes sent again later. This case records a regression check.
- [dtls-060](../../../protocol/dtls/Rfc6347ResumptionSessionId.test)
  counts handshake messages across two connections. A single
  ServerHelloDone on the second connection could satisfy the totals.
  The abbreviated handshake claim stays open until the test separates
  the two connections and compares session identifiers.

The input was candidate Git tree
`725ad2a0fb86ba218777578c40f9eed170bee9d4`. Its claims and reviews
matched the registers at the start of this follow-up. Compared with that
tree, eleven existing fixtures changed and one was added. Four of the
twelve also had direct findings in the batch audit. The eight other
files bring the total to 231 fresh file reviews.

Reviewers worked independently from the final test snapshot, test-side
helpers and [primary references](../02/standards.csv). They derived the
stimulus, observable result and limitations before reading the draft
claims. Each [review record](reviews.csv) binds the source and all the
file's claims to a fingerprint. This snapshot includes earlier individual
reviews for unchanged files as well. Files without a record retain their
[original batch review](../01/README.md).

The `assessment_02` column in [evidence.csv](evidence.csv) records the
prior assessment by ID. Compare the earlier wording in the
[original table](../02/assessments.csv). A blank means the claim was
added later. For changes, follow the [review workflow](../../../quality/README.md).

## Expectations and observations

| Case | What the test isolates | Debug observation |
| --- | --- | --- |
| [dtls-351](../../../protocol/dtls/Rfc9147VersionNegotiationUnoffered.test) | A DTLS 1.3-only client receives a ServerHello with version FE FD. The suite stays unchanged. | **Pass.** The client sends illegal_parameter (47), as [RFC 8446 §4.2.1](https://www.rfc-editor.org/rfc/rfc8446.html#section-4.2.1) requires. The old fixture also replaced the suite and expected 70. |
| [dtls-088](../../../protocol/dtls/Rfc9146MigrationNoPermission.test) | After a successful control delivery the tap changes only the next client packet's UDP source port. Probing is disallowed. | **Fail.** Marker 1 reaches the server DTLS input on port 5534 with a CID header. The one-second wait for upper delivery expires. [RFC 9146 §6](https://www.rfc-editor.org/rfc/rfc9146.html#section-6) separates delivery of verified data from accepting a path change. The test does not independently verify record protection. |
| [dtls-354](../../../unit/Dtls12HandshakeSerializer_1.test) | A declared one-byte identity without a body must fail. A zero-length identity has the wire form `00 00` under [RFC 4279 §2](https://www.rfc-editor.org/rfc/rfc4279.html#section-2). | **Fail.** The codec reports an invalid vector length on the empty identity. This is a framing check. No peer needs to accept the identity for authentication. |
| [Block1 control](../../../protocol/coap/CoapBlock1ElectiveOptions.test) | Two blocks contain 32 A bytes and 10 B bytes. | **Pass in run 0.** The server replies 2.31 then 2.04 and stores the exact 42 bytes. |
| [coap-size-estimate](../../../protocol/coap/CoapBlock1ElectiveOptions.test) | The first block advertises Size1 of 60. The final block clears M after byte 42. [RFC 7959 §4](https://www.rfc-editor.org/rfc/rfc7959.html#section-4) defines Size1 as an estimate. | **Fail in run 1.** The server replies 4.08 to the final block. |
| [coap-overlong-tag](../../../protocol/coap/CoapBlock1ElectiveOptions.test) | The last block carries a nine-byte Request-Tag. [RFC 9175 §3.2.1](https://www.rfc-editor.org/rfc/rfc9175.html#section-3.2.1) and [RFC 7252 §§5.4.1 and 5.4.3](https://www.rfc-editor.org/rfc/rfc7252.html#section-5.4.3) require the recipient to ignore the out-of-range elective option. | **Fail in run 2.** The server replies 4.02. |

Run any case with `tests/run-test` and the linked path from the repository
root. The three Block1 runs share one fixture. Its checks reject a failing
run even if a different run passes. No simulator code changed.

## Strengthened observations

- The [128-byte Block1 limit](../../../protocol/coap/Rfc7959BlockErrorsAndGc.test)
  now has successful and oversized uploads without Size1. The test checks
  the stored value after both attempts and the advertised limit on rejection.
- The [tagged client](../../../protocol/coap/Rfc9175RequestTag.test) must
  start both PUTs before either final block. Each body keeps its tag, and
  the two tags must differ. The raw peer still tests server-side isolation.
- When the [client](../../../protocol/dtls/Rfc9146ConnectionIdEmptyClient.test)
  or [server](../../../protocol/dtls/Rfc9146ConnectionIdEmptyServer.test)
  declines an inbound connection ID, each direction now has a required
  application record with a separate header assertion. The old optional
  filter could match zero events after a failed comparison.
- The [DTLS 1.2 handshake](../../../protocol/dtls/Rfc6347Handshake.test)
  compares all 1,100 bytes at the server and 700 at the client. Reading
  only the first byte would miss truncation. These are application
  observations and cannot establish the record boundaries on the wire.
- The [MQTT-SN gateway retry](../../../protocol/mqttsn/MqttSnGatewayQosOne.test)
  checks both flag bytes, QoS 1, the short topic `tt`, message ID and
  payload. The DUP bit changes on retry.
- The [freshness test](../../../protocol/coap/Rfc7641ObserveFreshness.test)
  reads Max-Age from the matching response. It measures the client's next
  send from expiry, then checks the token, non-ETag options and local
  deadline at the server. Three seeds cannot establish a distribution.
- The [malformed CoAP requests](../../../protocol/coap/Rfc7252MalformedDatagrams.test)
  require an exact four-byte Reset for each of five messages. The earlier
  decoder checks allowed extra bytes. The server now has a single resource
  definition for the final successful GET.

## How the checks were challenged

Nine negative controls ran against temporary copies of the debug fixtures.
Each change broke the expected comparison. The simulator and the retained
test sources stayed unchanged during these runs.

| Changed expectation or observation | Detected by |
| --- | --- |
| Apply the old alert 70 expectation to the version-only input | The client actually sends 47. |
| Require CID framing toward the client that declined it | The server's required application send fails its header assertion. |
| Require CID framing toward the server that declined it | The client's required application send fails its header assertion. |
| Add eleven seconds to the observed arrival before comparing with 26.05 seconds | The server rejects the late refresh in all three seeds. |
| Shift every expected block byte by one in the 128-byte value | The first committed body comparison fails. |
| Require the two client Request-Tags to be equal | The outgoing block comparison fails. |
| Send just the first byte of the 1,100-byte datagram | The server delivery fails its packet assertion. |
| Expect topic 29813 on the retry | The sensor reports the actual topic 29812 at step five. |
| Require a fifth byte after the Reset Message ID | The first Reset fails the exact length and content comparison. |

## Run results

[Native results](native.csv) list a SHA-256 digest and one result per
fixture. With OMNeT++ 6.5.0 and INET 4.8.0, **749 of 753 passed in debug**.
The four failing fixtures are the three in the
[DTLS and CoAP results](#expectations-and-observations) and
[Ieee802154Capture_1](../../../unit/Ieee802154Capture_1.test). The
release rerun covered the twelve changed fixtures. **Nine passed and the
same three failed**. A blank release cell means the fixture was outside
that rerun. Use debug for conformance checks because the release build
removes native `ASSERT` expressions.

Scapy 2.8.0 independently decoded both reference captures and the six
sender captures from the [slotted retry test](../../../protocol/ieee802154/Ieee802154SlottedRetry.test).
All eight captures passed. The two reference captures exercise the
presence and absence of an FCS, the frame check sequence. The six sender
captures come in pairs with one, two or three DATA attempts. The first
two pairs contain ACKs and the last pair contains none.
The standalone ACK checks also passed on copies containing only the
first record of each reference capture. See [how to run the checks](../../../README.md).
