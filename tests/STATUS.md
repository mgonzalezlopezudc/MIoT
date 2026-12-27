# MIoT test status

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

Files with a [per-file review](quality/reviews.csv) · **415**. Files matching the [initial batch audit](quality/baseline.sha256) · **405**.

| Classification | Files | Claims |
| --- | ---: | ---: |
| Supported | 237 | 335 |
| Regression | 481 | 615 |
| Mixed | 70 | — |
| Weak | 32 | 32 |
| Unresolved | 0 | 0 |
| **Total** | **820** | **982** |

## Open claims

**app-004** · [verify.py](../examples/dtls/verify.py) · weak

Both endpoints independently report resumption or path validation. · Reconnect and migration callbacks, lines 63–70

The log count accepts two matching messages from one endpoint while the peer never reports the event. Establishment totals cannot identify which side resumed or validated a path. Require one matching event per endpoint and expected association, with the expected port for migration. Reject a duplicated client event in place of the server event.

**app-008** · [scenario.py](../showcases/applications/drone/scenario.py) · weak

The connectionless run accounts for 20 distinct samples within modeled contacts, four per sensor, while discovery records fewer. · MIoT contact windows and MQTT-SN 1.2 §6.8

The checker counts 20 subscriber delivery events, four per sensor within modeled contacts. A repeated sample can hide a missing sample. Discovery must record between 1 and 19 events. QoS −1 does not guarantee delivery. Compare received sample identifiers per sensor against the four transmitted identifiers within each contact.

**app-009** · [scenario.py](../showcases/applications/fire/scenario.py) · weak

Staggered deliveries account for all twelve sensors. · Alarm receipt comparison, lines 7–62

The checker requires twelve distinct alarm numbers and agreement with gateway arrival times. Replacing sensor 11 with number 12 keeps the count and bypasses the per-sensor timing check for the missing alarm. Require keys in 0 through 11 and exact equality to that set for the staggered run. Test an out-of-range replacement.

**app-011** · [scenario.py](../showcases/applications/firmware/scenario.py) · weak

The delivered firmware is the complete image in the configured block order. · Block2 reconstruction, lines 36–64

The code assigns offsets from the loop index and checks only packet sizes above the inferred payload size and final timestamp. A duplicated full block replacing another can retain every checked measurement. Check delivered block numbers, final flag and concatenated payload against the resource, or compare the client’s final image bytes.

**app-012** · [scenario.py](../showcases/applications/greenhouse/scenario.py) · weak

Observe delivers the hot readings that polling misses. · Greenhouse readings, lines 33–59 and 83

The script infers temperatures from the latest server update at receipt time. A stale response arriving after an update appears fresh even if the received bytes still encode the previous value. Packet counts and the one-versus-zero miss check cannot detect this. Read the delivered value or version at each client event and test a response that crosses an update in flight.

**app-014** · [scenario.py](../showcases/applications/port/scenario.py) · weak

The persistent session recovers a spike missed during disconnection. · Container reading comparison, lines 6–28

The delivery lengths must be 3, 9, 4 versus 3, 4. Arrival before reconnection would pass because the 2–7 second outage is drawn from constants and never compared to the spike times. Check the actual disconnect and reconnect events and require publication while offline and spike receipt only after reconnection.

**dtls-389** · [DtlsRestartLifecycle_1.test](module/DtlsRestartLifecycle_1.test) · weak

Restart after stop and crash preserves graceful close timing. · MIoT DTLS restart lifecycle

Four establishments must accompany only two decoded close notifications at 2.6 and 8.55 s. Parse failures are ignored and could hide unexpected output during crash. Track every protected output in the crash interval and reject unparseable candidates.

**dtls-391** · [DtlsSessionLifecycle_1.test](module/DtlsSessionLifecycle_1.test) · weak

Client lifecycle clears previously acquired tickets. · MIoT DTLS session lifecycle

All four openings must report no resumption. A client that never acquired a ticket satisfies every check. Observe client receipt and successful reuse before teardown, then verify the post-restart offer lacks that ticket.

**mqtt-002** · [mqtt_lifecycle.test](module/mqtt_lifecycle.test) · weak

Application cycling should cancel pending timers and dispose of objects. · MIoT MQTT lifecycle (L16–46)

Reaching eight seconds and finding no leak text can pass if stale timers execute silently. The postrun search also suppresses command failure. Fail on search errors and observe sends during each down interval plus a fresh session after restart.

**mqtt-014** · [mqttsn_topic_capacity.test](module/mqttsn_topic_capacity.test) · weak

Topic and message identifier exhaustion is local to the session. · MQTT-SN 1.2 §§5.3.7, 5.3.11, 7.3

The independent session is checked only for a topic entry. Its message ID allocator could also fail during exhaustion of the first session. Allocate an independent message ID in the second session while the first remains exhausted.

**mqtt-093** · [MqttSnSleepAckRetry.test](protocol/mqttsn/MqttSnSleepAckRetry.test) · weak

Repeated sleep requests should be idempotent. · MIoT MQTT-SN Sleep ACK Retry (L12–27)

Two acknowledgements and a successful poll 200 ms later allow an implementation that resets the sleep deadline or loses all queued data. Queue a distinct publication and probe the deadline across duplicate requests while checking single delivery.

**mqtt-094** · [MqttSnSleepChangeDuration.test](protocol/mqttsn/MqttSnSleepChangeDuration.test) · weak

A replacement sleep duration should govern expiry and ordinary disconnect should end sleep. · MIoT MQTT-SN Sleep Change Duration (L13–29)

After changing one second to three the poll succeeds after 1.7 seconds. An indefinite extension would pass and the final acknowledgement alone cannot show cleanup. Probe after the revised deadline in one run and after ordinary disconnect in another.

**mqtt-095** · [MqttSnSleepClientActive.test](protocol/mqttsn/MqttSnSleepClientActive.test) · weak

New work should cancel the old sleep relationship. · MIoT MQTT-SN Sleep Client Active (L13–29)

After a sleep request the script expects CONNECT and A under ID 1. It never tests whether the previous sleep timer later disturbs the active session. Verify the duration field and send a second publication after the original sleep deadline without reconnect.

**mqtt-100** · [MqttSnSleepZero.test](protocol/mqttsn/MqttSnSleepZero.test) · weak

Zero-duration sleep should expire without delay. · MIoT MQTT-SN Sleep Zero (L12–28)

After acknowledging duration zero the gateway must return DISCONNECT to a poll 10 ms later. A synthetic five-millisecond delay would pass. Observe the expiry timestamp or poll at the earliest distinguishable event after acknowledgement.

**mqtt-101** · [MqttSnStaleAndWrongPeer.test](protocol/mqttsn/MqttSnStaleAndWrongPeer.test) · weak

A wrong peer and stale identifiers should not release outstanding data. · MIoT MQTT-SN Stale And Wrong Peer (L13–43)

DUP retransmissions of IDs 1 and 2 follow invalid acknowledgements. A second peer sends ID 1 at 150 ms, but its arrival during the pending interval is unchecked. Loss before the client would pass. Observe that ACK at the sensor from the second address before the first duplicate and valid acknowledgement.

**mqtt-102** · [MqttSnSubackHigherGrant.test](protocol/mqttsn/MqttSnSubackHigherGrant.test) · weak

An upstream grant above the requested QoS should cause disconnect without sensor acceptance. · MIoT MQTT-SN Suback Higher Grant (L20–42)

The broker conditionally grants 2 for a request configured at 1. The test only forbids success for 0.5 seconds and requires DISCONNECT by one second. A disconnect before SUBSCRIBE could pass. Require the upstream request and excessive grant before DISCONNECT and guard acceptance throughout.

**mqtt-103** · [MqttSnSubackLowerGrant.test](protocol/mqttsn/MqttSnSubackLowerGrant.test) · weak

A lower broker grant should reduce the sensor subscription to QoS 1. · MIoT MQTT-SN Suback Lower Grant (L20–39)

The broker script responds with 1 to a configured request for 2. An accepted sensor SUBACK with QoS 1 could also result from the gateway changing the request before forwarding. Verify upstream requested QoS 2 and match the actual returned grant and both identifiers.

**mqtt-104** · [MqttSnSubackRefusal.test](protocol/mqttsn/MqttSnSubackRefusal.test) · weak

Upstream refusal should map only to a refused sensor SUBACK. · MIoT MQTT-SN Suback Refusal (L20–39)

The broker offers result 128 and the test looks for code 3. A preceding sensor acceptance would be skipped by that filter. Require the first matching sensor SUBACK to refuse and forbid accepted responses for the same request.

**mqtt-105** · [MqttSnSubackWrongCount.test](protocol/mqttsn/MqttSnSubackWrongCount.test) · weak

A missing upstream grant should force disconnect without acceptance. · MIoT MQTT-SN Suback Wrong Count (L20–42)

The scripted SUBACK contains only the identifier. A disconnect before the broker ever sees SUBSCRIBE can satisfy the downstream failure and 0.5-second exclusion. Confirm the malformed response was sent for that request and exclude success until disconnect.

**mqtt-106** · [MqttSnSubackWrongId.test](protocol/mqttsn/MqttSnSubackWrongId.test) · weak

A mismatched upstream identifier should terminate the subscription attempt. · MIoT MQTT-SN Suback Wrong Id (L20–42)

The broker increments the received identifier before responding. A premature disconnect also satisfies the one-second deadline and half-second acceptance exclusion. Require the mismatched response before disconnect and guard against successful SUBACK throughout.

**mqtt-108** · [MqttSnTopicIsolation.test](protocol/mqttsn/MqttSnTopicIsolation.test) · weak

Two sensors should independently receive normal topic ID 1. · MIoT MQTT-SN Topic Isolation (L15–36)

Both topic and payload pairs and their upper handoffs are counted. Two REGACKs with ID 1 from the gateway are pooled. Duplicate acknowledgements to one sensor and a different ID for the other could pass. Require one accepted REGACK with topic 1 at each sensor and correlate each subsequent PUBLISH.

**mqtt-110** · [MqttSnUnavailableBroker.test](protocol/mqttsn/MqttSnUnavailableBroker.test) · weak

Unavailable broker setup should never admit the sensor. · MIoT MQTT-SN Unavailable Broker (L11–21)

Code 1 must appear within a second but acceptance is forbidden only for the first half-second. Acceptance after the guard before a later refusal can pass. Keep the acceptance guard active for the whole attempt and a bounded retry window.

**mqtt-111** · [MqttSnUnsubscribeReuse.test](protocol/mqttsn/MqttSnUnsubscribeReuse.test) · weak

Reusing an unsubscribe ID should issue another upstream unsubscribe. · MIoT MQTT-SN Unsubscribe Reuse (L12–28)

Two acknowledged cycles reuse IDs 1 and 2. One second without sensor PUBLISH can result from local suppression even if the second upstream request is omitted. Count two upstream unsubscribe exchanges and confirm the second follows resubscription.

**mqtt-112** · [MqttSnWill.test](protocol/mqttsn/MqttSnWill.test) · weak

Live Will updates should replace the previous topic and payload. · MIoT MQTT-SN Will (L13–31)

The observer subscribed only to w2 must receive B once after the update exchange. An additional stale Will on w is invisible and publishing B immediately could pass. Monitor both topics across the supervision deadline and require one post-expiry updated Will only.

**mqtt-113** · [MqttSnWillClean.test](protocol/mqttsn/MqttSnWillClean.test) · weak

Clean reconnect should discard the old Will. · MIoT MQTT-SN Will Clean (L13–38)

After ordinary disconnect and clean reconnect the observer must be silent for three seconds. A refused reconnect or inactive observer could also produce silence. Require accepted CONNACK codes, verify observer subscription with a control and confirm supervision expires.

**mqtt-116** · [MqttSnWillDelete.test](protocol/mqttsn/MqttSnWillDelete.test) · weak

An empty Will topic should delete the existing Will on reconnect. · MIoT MQTT-SN Will Delete (L13–38)

The script requires CONNACK after the empty topic and no observer delivery for three seconds. A refusal with no active second session can pass because the code is unchecked. Require successful admission and positive observer readiness before testing expiry without a Will.

**mqtt-117** · [MqttSnWillPersistent.test](protocol/mqttsn/MqttSnWillPersistent.test) · weak

Persistent reconnect should retain the earlier Will until later expiry. · MIoT MQTT-SN Will Persistent (L13–40)

One byte A during the full three seconds can come from an erroneous publication at ordinary disconnect followed by loss of the stored Will. Forbid early publication across disconnect and reconnect, then require A once after the second supervision deadline.

**mqtt-118** · [MqttSnWillReplace.test](protocol/mqttsn/MqttSnWillReplace.test) · weak

Replacement should suppress the previous Will. · MIoT MQTT-SN Will Replace (L13–40)

The new negotiation supplies B and the observer counts one matching B. An additional A is outside the payload filter and passes. Require exactly one total observer delivery and compare its bytes and timing with the replacement.

**mqtt-119** · [MqttSnWillRetry.test](protocol/mqttsn/MqttSnWillRetry.test) · weak

Retrying each Will setup prompt should end in acceptance. · MIoT MQTT-SN Will Retry (L12–27)

Two topic prompts and two message prompts are required. The final CONNACK expectation checks type only, so refusal followed by DISCONNECT can pass. Require code zero and exercise an admitted operation after the second prompt sequence.

**mqtt-120** · [MqttSnWireFormat.test](protocol/mqttsn/MqttSnWireFormat.test) · weak

Only the truncated CONNECT should be rejected and the following datagram should decode. · MIoT MQTT-SN Wire Format (L57–78)

The validation signal depends on totals of one rejection and all remaining inputs valid. Accepting the truncated packet while rejecting a valid one gives the same totals. The catch also spans the debug re-encode comparison. Assign expected outcomes by datagram index, catch only the malformed decode and verify the final PINGRESP separately.

**dtls-364** · [DtlsTicketSelection_1.test](unit/DtlsTicketSelection_1.test) · weak

Fallback from incompatible tickets preserves the requested share retry. · MIoT DTLS ticket selection

Only the successful ticket path checks retry. Wrong hash, wrong identity and missing tickets check certificate selection alone. Require retry on every fallback using the empty share offer.

**dtls-365** · [TlsHandshakeParameters_1.test](unit/TlsHandshakeParameters_1.test) · weak

Negotiation honors offered parameters and preference order. · RFC 8446 §4.2.8, §4.2.11

Each selection preference list contains one item. Parsing longer lists separately cannot detect a selector that reverses priority among compatible offers. Offer two compatible choices and reverse their preference order while keeping the peer offer fixed.

## File inventory

The example column highlights one claim. The counts cover all claims in the [register](quality/claims.csv), including the supported and regression claims in files with open questions.

| Directory | Files | Supported | Regression | Mixed | Weak | Unresolved |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| [`examples/ble`](#examplesble) | 1 | 0 | 1 | 0 | 0 | 0 |
| [`examples/dtls`](#examplesdtls) | 1 | 0 | 0 | 0 | 1 | 0 |
| [`examples/lorawan`](#exampleslorawan) | 1 | 0 | 1 | 0 | 0 | 0 |
| [`showcases/applications`](#showcasesapplications) | 1 | 0 | 1 | 0 | 0 | 0 |
| [`showcases/applications/baggage`](#showcasesapplicationsbaggage) | 1 | 0 | 1 | 0 | 0 | 0 |
| [`showcases/applications/blackout`](#showcasesapplicationsblackout) | 1 | 0 | 1 | 0 | 0 | 0 |
| [`showcases/applications/cadence`](#showcasesapplicationscadence) | 1 | 0 | 1 | 0 | 0 | 0 |
| [`showcases/applications/conveyor`](#showcasesapplicationsconveyor) | 1 | 0 | 1 | 0 | 0 | 0 |
| [`showcases/applications/drone`](#showcasesapplicationsdrone) | 1 | 0 | 0 | 0 | 1 | 0 |
| [`showcases/applications/espresso`](#showcasesapplicationsespresso) | 1 | 0 | 1 | 0 | 0 | 0 |
| [`showcases/applications/fire`](#showcasesapplicationsfire) | 1 | 0 | 0 | 0 | 1 | 0 |
| [`showcases/applications/firmware`](#showcasesapplicationsfirmware) | 1 | 0 | 0 | 0 | 1 | 0 |
| [`showcases/applications/greenhouse`](#showcasesapplicationsgreenhouse) | 1 | 0 | 0 | 0 | 1 | 0 |
| [`showcases/applications/parking`](#showcasesapplicationsparking) | 1 | 0 | 1 | 0 | 0 | 0 |
| [`showcases/applications/port`](#showcasesapplicationsport) | 1 | 0 | 0 | 0 | 1 | 0 |
| [`showcases/applications/river`](#showcasesapplicationsriver) | 1 | 0 | 1 | 0 | 0 | 0 |
| [`showcases/applications/stadium`](#showcasesapplicationsstadium) | 1 | 0 | 1 | 0 | 0 | 0 |
| [`showcases/lorawan`](#showcaseslorawan) | 1 | 0 | 1 | 0 | 0 | 0 |
| [`tests`](#tests) | 4 | 0 | 4 | 0 | 0 | 0 |
| [`tests/module`](#testsmodule) | 131 | 22 | 99 | 6 | 4 | 0 |
| [`tests/networks/mqttsn`](#testsnetworksmqttsn) | 1 | 0 | 1 | 0 | 0 | 0 |
| [`tests/protocol/6lowpan`](#testsprotocol6lowpan) | 33 | 14 | 18 | 1 | 0 | 0 |
| [`tests/protocol/coap`](#testsprotocolcoap) | 31 | 16 | 12 | 3 | 0 | 0 |
| [`tests/protocol/coapdtls`](#testsprotocolcoapdtls) | 10 | 2 | 5 | 3 | 0 | 0 |
| [`tests/protocol/dtls`](#testsprotocoldtls) | 369 | 104 | 235 | 30 | 0 | 0 |
| [`tests/protocol/ieee802154`](#testsprotocolieee802154) | 44 | 20 | 23 | 1 | 0 | 0 |
| [`tests/protocol/ieee802154/fixtures`](#testsprotocolieee802154fixtures) | 1 | 0 | 1 | 0 | 0 | 0 |
| [`tests/protocol/mqtt`](#testsprotocolmqtt) | 29 | 15 | 13 | 1 | 0 | 0 |
| [`tests/protocol/mqttsn`](#testsprotocolmqttsn) | 84 | 17 | 25 | 22 | 20 | 0 |
| [`tests/runner`](#testsrunner) | 3 | 0 | 3 | 0 | 0 | 0 |
| [`tests/serializer`](#testsserializer) | 2 | 0 | 2 | 0 | 0 | 0 |
| [`tests/serializer/lib/fillers`](#testsserializerlibfillers) | 2 | 0 | 2 | 0 | 0 | 0 |
| [`tests/unit`](#testsunit) | 55 | 25 | 25 | 3 | 2 | 0 |
| [`tests/validation/ieee802154`](#testsvalidationieee802154) | 3 | 2 | 1 | 0 | 0 | 0 |

### `examples/ble`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [check.py](../examples/ble/check.py) | gpt-6.2-sol | Regression | 0 | 8 | 0 | Run 0 reproduces the three LE 1M transmissions and scanner reports with the selected scan and malformed packet controls. |

### `examples/dtls`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [verify.py](../examples/dtls/verify.py) | Baseline | Weak | 0 | 1 | 1 | Both endpoints independently report resumption or path validation. |

### `examples/lorawan`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [verify.py](../examples/lorawan/verify.py) | gpt-6.2-sol | Regression | 0 | 15 | 0 | In the delay sweep both gateways report one uplink and the sink gets one reading. The 955 and 1955 ms limits admit a reply at equality and move or lose it one tick later. |

### `showcases/applications`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [run.py](../showcases/applications/run.py) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Each application comparison yields two finite, ordered timelines and check mode reproduces the saved gallery. |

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
| [scenario.py](../showcases/applications/drone/scenario.py) | gpt-6.2-sol | Weak | 0 | 0 | 1 | The connectionless run accounts for 20 distinct samples within modeled contacts, four per sensor, while discovery records fewer. |

### `showcases/applications/espresso`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [scenario.py](../showcases/applications/espresso/scenario.py) | gpt-6.2-sol | Regression | 0 | 1 | 0 | At both scale rates the cup records a stop command at the first displayed reading of at least 36 g. The recorded closure time and final mass reflect a 120 ms delay. |

### `showcases/applications/fire`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [scenario.py](../showcases/applications/fire/scenario.py) | Baseline | Weak | 0 | 0 | 1 | Staggered deliveries account for all twelve sensors. |

### `showcases/applications/firmware`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [scenario.py](../showcases/applications/firmware/scenario.py) | Baseline | Weak | 0 | 1 | 1 | The delivered firmware is the complete image in the configured block order. |

### `showcases/applications/greenhouse`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [scenario.py](../showcases/applications/greenhouse/scenario.py) | Baseline | Weak | 0 | 0 | 1 | Observe delivers the hot readings that polling misses. |

### `showcases/applications/parking`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [scenario.py](../showcases/applications/parking/scenario.py) | Baseline | Regression | 0 | 1 | 0 | The first displayed free space is occupied at three periodic checks and at no event-driven check. |

### `showcases/applications/port`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [scenario.py](../showcases/applications/port/scenario.py) | Baseline | Weak | 0 | 0 | 1 | The persistent session recovers a spike missed during disconnection. |

### `showcases/applications/river`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [scenario.py](../showcases/applications/river/scenario.py) | Baseline | Regression | 0 | 1 | 0 | Adaptive sampling yields more reports and a longer positive warning lead. |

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
| [check-examples.py](check-examples.py) | Baseline | Regression | 0 | 2 | 0 | The selected example runs produce the expected application and link counts in the chosen build. |
| [check-protocols.py](check-protocols.py) | gpt-6.2-sol | Regression | 0 | 5 | 0 | The storing and non-storing chains complete four root requests with different relay target totals. |
| [run-test](run-test) | gpt-6.2-sol | Regression | 0 | 4 | 0 | Each fixture is generated and run in a separate temporary directory. |

### `tests/module`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [CoapExtendedToken.test](module/CoapExtendedToken.test) | gpt-6.1-terra | Regression | 0 | 1 | 0 | Extended CoAP token prefixes and token bytes survive parsing and re-encoding at nine selected lengths. |
| [Dtls12CidProtection_1.test](module/Dtls12CidProtection_1.test) | Baseline | Regression | 0 | 1 | 0 | Legacy CID protection preserves tagged data and enforces the inner limit. |
| [Dtls12RecordProtection_1.test](module/Dtls12RecordProtection_1.test) | Baseline | Regression | 0 | 1 | 0 | Legacy protection preserves the explicit nonce and region tag. |
| [DtlsConnectionIds_1.test](module/DtlsConnectionIds_1.test) | Baseline | Regression | 0 | 1 | 0 | Allocation refuses a forced collision and exhaustion. |
| [DtlsEngineLifecycle_1.test](module/DtlsEngineLifecycle_1.test) | Baseline | Regression | 0 | 1 | 0 | Stop and crash cancel queued engine work and reject callback reconnects. |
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
| [DtlsProcessingQueue_1.test](module/DtlsProcessingQueue_1.test) | Baseline | Regression | 0 | 1 | 0 | Queue capacity, continuation priority and cancellation interact correctly. |
| [DtlsRecordBytes.test](module/DtlsRecordBytes.test) | Baseline | Regression | 0 | 1 | 0 | Three opt-in byte representations recover empty and nonempty datagrams. |
| [DtlsRecoveryLifecycle_1.test](module/DtlsRecoveryLifecycle_1.test) | Baseline | Regression | 0 | 1 | 0 | Lifecycle teardown releases scheduled recovery state. |
| [DtlsRekeyConfigHigh_1.test](module/DtlsRekeyConfigHigh_1.test) | Baseline | Regression | 0 | 1 | 0 | The engine refuses a rekey threshold of 8388609. |
| [DtlsRekeyConfigLow_1.test](module/DtlsRekeyConfigLow_1.test) | Baseline | Regression | 0 | 1 | 0 | The engine refuses a rekey threshold of zero. |
| [DtlsRekeyConfigMin_1.test](module/DtlsRekeyConfigMin_1.test) | Baseline | Regression | 0 | 1 | 0 | The minimum threshold of one permits startup. |
| [DtlsRestartLifecycle_1.test](module/DtlsRestartLifecycle_1.test) | Baseline | Weak | 0 | 0 | 1 | Restart after stop and crash preserves graceful close timing. |
| [DtlsSenderState_1.test](module/DtlsSenderState_1.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | At the seeded sender limits, the tested allocation and epoch-advance calls refuse to wrap. |
| [DtlsSessionLifecycle_1.test](module/DtlsSessionLifecycle_1.test) | Baseline | Weak | 0 | 0 | 1 | Client lifecycle clears previously acquired tickets. |
| [DtlsVersionConfigDuplicate_1.test](module/DtlsVersionConfigDuplicate_1.test) | Baseline | Regression | 0 | 1 | 0 | Version configuration rejects duplicate 1.3 entries. |
| [DtlsVersionConfigEmpty_1.test](module/DtlsVersionConfigEmpty_1.test) | Baseline | Regression | 0 | 1 | 0 | Version configuration rejects an empty string. |
| [DtlsVersionConfigUnknown_1.test](module/DtlsVersionConfigUnknown_1.test) | Baseline | Regression | 0 | 1 | 0 | Version configuration rejects version 1.0. |
| [Ieee802154AccessWindowContract_1.test](module/Ieee802154AccessWindowContract_1.test) | Baseline | Regression | 0 | 1 | 0 | Unslotted access refuses a CAP window and the native MAC honors a valid scripted start time. |
| [Ieee802154Composition_1.test](module/Ieee802154Composition_1.test) | Baseline | Regression | 0 | 1 | 0 | Interface creation publishes configured identities and explicitly refuses unsupported DATA. |
| [Ieee802154Discovery_1.test](module/Ieee802154Discovery_1.test) | Baseline | Regression | 0 | 1 | 0 | Discovery distinguishes automatic and explicit beacon responses from cancellation or reset. |
| [Ieee802154EnergyObservation_1.test](module/Ieee802154EnergyObservation_1.test) | Baseline | Regression | 0 | 1 | 0 | Energy measurement distinguishes constant background from a partial pulse without packet reception. |
| [Ieee802154EnhancedAckHeaderConfig_1.test](module/Ieee802154EnhancedAckHeaderConfig_1.test) | gpt-6.1-terra | Regression | 0 | 1 | 0 | Exercise two invalid local ACK header configurations, a forbidden ID 35 and a two-byte vendor identifier. |
| [Ieee802154EnhancedAckNestedConfig_1.test](module/Ieee802154EnhancedAckNestedConfig_1.test) | Baseline | Regression | 0 | 1 | 0 | The truncated vendor identifier in a nested element is rejected. |
| [Ieee802154EnhancedAckOversize_1.test](module/Ieee802154EnhancedAckOversize_1.test) | Baseline | Regression | 0 | 1 | 0 | The oversized configured ACK payload is refused. |
| [Ieee802154EnhancedAckPayloadConfig_1.test](module/Ieee802154EnhancedAckPayloadConfig_1.test) | Baseline | Regression | 0 | 1 | 0 | The configured group 0 payload element is rejected. |
| [Ieee802154ExternalPhy_1.test](module/Ieee802154ExternalPhy_1.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | For five PSDU lengths, the simulated 250 kb/s O-QPSK transmission matches the expected PPDU bytes and duration. |
| [Ieee802154GtsAdapter_1.test](module/Ieee802154GtsAdapter_1.test) | Baseline | Regression | 0 | 1 | 0 | The gate adapter passes slot selection and enhanced options and retains returned ACK content. |
| [Ieee802154GtsServiceContract_1.test](module/Ieee802154GtsServiceContract_1.test) | Baseline | Regression | 0 | 1 | 0 | The native role refuses a slot request while a stand-in preserves the original copied values. |
| [Ieee802154LegacyUwb_1.test](module/Ieee802154LegacyUwb_1.test) | Baseline | Regression | 0 | 1 | 0 | The selected legacy configuration reproduces the known missing parameter failure. |
| [Ieee802154MacServiceContract_1.test](module/Ieee802154MacServiceContract_1.test) | Baseline | Regression | 0 | 1 | 0 | The fixture’s paired service roles settle reset and orphan requests exactly once. |
| [Ieee802154Measurements_1.test](module/Ieee802154Measurements_1.test) | Baseline | Regression | 0 | 1 | 0 | The configured signal levels yield the expected energy, carrier assessment and quality samples. |
| [Ieee802154NativeGate_1.test](module/Ieee802154NativeGate_1.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In each of the four native-gate runs, one acknowledged Data transfer delivers the requested four octets and both configured extended addresses at the receiving MAC service. |
| [Ieee802154NativeInterface_1.test](module/Ieee802154NativeInterface_1.test) | Baseline | Regression | 0 | 1 | 0 | The adapter separates accepted and busy requests while preserving handles and selected protocol tags. |
| [Ieee802154PassiveScan_1.test](module/Ieee802154PassiveScan_1.test) | Baseline | Regression | 0 | 1 | 0 | Scanning reports the selected descriptors or energy vector and restores the configured channel. |
| [Ieee802154PhyServiceContract_1.test](module/Ieee802154PhyServiceContract_1.test) | Baseline | Regression | 0 | 1 | 0 | The scripted PHY roles enforce unique completions, timing order and request exhaustion. |
| [Ieee802154PhyServices_1.test](module/Ieee802154PhyServices_1.test) | Baseline | Regression | 0 | 1 | 0 | The radio accepts pre-start cancellation, refuses in-flight cancellation and distinguishes interrupted measurements. |
| [Ieee802154ReceiveMetadata.test](module/Ieee802154ReceiveMetadata.test) | Baseline | Regression | 0 | 1 | 0 | Untagged unicast and broadcast inputs yield two decapsulated IPv6 packets with local interface metadata. |
| [Ieee802154SlottedAccess_1.test](module/Ieee802154SlottedAccess_1.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the zero-initial-backoff case with two idle CCAs, the slotted provider proposes a transmit start on a backoff boundary. |
| [Ieee802154SlottedBoundaries_1.test](module/Ieee802154SlottedBoundaries_1.test) | Baseline | Regression | 0 | 1 | 0 | An impossible exchange fails before a draw and deferred assessment preserves contention state. |
| [Ieee802154SlottedDeferral_1.test](module/Ieee802154SlottedDeferral_1.test) | gpt-6.2-sol | Supported | 2 | 0 | 0 | In the two battery-life extension disabled cases, the next access window resumes an unfinished backoff without a new draw or makes a fresh draw when the exchange does not fit after backoff. |
| [Ieee802154Start_1.test](module/Ieee802154Start_1.test) | Baseline | Regression | 0 | 1 | 0 | Starting and resetting the coordinator separates retained MAC policy from PHY configuration. |
| [Ieee802154SuperframeController_1.test](module/Ieee802154SuperframeController_1.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Two PHY receptions map to single-use local clock anchors. |
| [Ieee802154UnslottedAccess_1.test](module/Ieee802154UnslottedAccess_1.test) | Baseline | Regression | 0 | 1 | 0 | Busy assessments increment the backoff count through the configured limit while stale callbacks have no effect. |
| [LowpanBoundaryExternalBuffer.test](module/LowpanBoundaryExternalBuffer.test) | Baseline | Regression | 0 | 1 | 0 | The compatibility boundary refuses an external queue buffer. |
| [LowpanBoundaryWrongDomain.test](module/LowpanBoundaryWrongDomain.test) | Baseline | Regression | 0 | 1 | 0 | The compatibility boundary rejects another domain’s interface. |
| [LowpanCompatibilityBoundary.test](module/LowpanCompatibilityBoundary.test) | Baseline | Regression | 0 | 1 | 0 | A compatibility queue accepts or refuses two maximum payloads according to capacity. |
| [LowpanCompressionBudget.test](module/LowpanCompressionBudget.test) | Baseline | Regression | 0 | 1 | 0 | First-fragment dispatch adapts to three link budgets. |
| [LowpanDeadlinePropagation.test](module/LowpanDeadlinePropagation.test) | Baseline | Regression | 0 | 1 | 0 | Propagation consumes part of the compatibility delivery deadline. |
| [LowpanDomainAliasCollision.test](module/LowpanDomainAliasCollision.test) | Baseline | Regression | 0 | 1 | 0 | A compatibility alias collision blocks domain setup. |
| [LowpanDomainMovingRadio.test](module/LowpanDomainMovingRadio.test) | Baseline | Regression | 0 | 1 | 0 | Display-driven position changes invalidate the compatibility deadline model. |
| [LowpanDomainPlainMac.test](module/LowpanDomainPlainMac.test) | Baseline | Regression | 0 | 1 | 0 | A noncompatibility MAC cannot join the alias domain. |
| [LowpanDomainRadioDelay.test](module/LowpanDomainRadioDelay.test) | Baseline | Regression | 0 | 1 | 0 | Compatibility radio input cannot add channel delay. |
| [LowpanDomainSharedMedium.test](module/LowpanDomainSharedMedium.test) | Baseline | Regression | 0 | 1 | 0 | Compatibility domains require separate media. |
| [LowpanDomainUnlistedRadio.test](module/LowpanDomainUnlistedRadio.test) | Baseline | Regression | 0 | 1 | 0 | A compatibility medium cannot include an unlisted radio. |
| [LowpanDynamicBindings.test](module/LowpanDynamicBindings.test) | Baseline | Regression | 0 | 1 | 0 | Learned bindings honor ownership and expire independently of fixed entries. |
| [LowpanForwardedPtb.test](module/LowpanForwardedPtb.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | On the configured two-PAN IPv6 route, the source receives an ICMPv6 Packet Too Big with MTU 1280 when the router is given a 1281-byte datagram to forward. |
| [LowpanFragmentQueueRefusal.test](module/LowpanFragmentQueueRefusal.test) | Baseline | Regression | 0 | 1 | 0 | Partial queue admission leaves no complete echo. |
| [LowpanFragmented1280.test](module/LowpanFragmented1280.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The uncompressed IPv6 echo exchange carries 1280-octet datagrams over IEEE 802.15.4 link fragments. |
| [LowpanFragmentedLifecycle.test](module/LowpanFragmentedLifecycle.test) | Baseline | Regression | 0 | 1 | 0 | Crash recovery preserves a guard against immediate tag reuse. |
| [LowpanIphc1280.test](module/LowpanIphc1280.test) | gpt-6.2-sol | Supported | 2 | 0 | 0 | In the configured echo exchange, each radio transmits a first fragment whose IPHC header carries Hop Limit 30 inline. |
| [LowpanIphcReceiveMatrix.test](module/LowpanIphcReceiveMatrix.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The 1,280 literal IPHC inputs deliver the expected IPv6 bytes on the tested native MAC receive path. |
| [LowpanLinkDomain.test](module/LowpanLinkDomain.test) | Baseline | Regression | 0 | 1 | 0 | Shared aliases preserve interface-specific routing. |
| [LowpanLowerLifetime.test](module/LowpanLowerLifetime.test) | Baseline | Regression | 0 | 1 | 0 | Expiring before access suppresses the compatibility frame. |
| [LowpanMalformedReceive.test](module/LowpanMalformedReceive.test) | Baseline | Regression | 0 | 1 | 0 | The receiver rejects invalid inputs and recovers for a valid packet. |
| [LowpanMixedNeighbourDiscovery.test](module/LowpanMixedNeighbourDiscovery.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The observed Ethernet duplicate address detection solicitations use the unspecified source, the probed link-local target and its solicited-node multicast destination. |
| [LowpanNative1280.test](module/LowpanNative1280.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | A native two-node echo at the 1280-octet IPv6 link MTU delivers the configured echo data in both the default-Hop-Limit and inline-Hop-Limit runs. |
| [LowpanNativeAckPropagation.test](module/LowpanNativeAckPropagation.test) | Baseline | Regression | 0 | 1 | 0 | Native configuration rejects excessive propagation for immediate ACKs. |
| [LowpanNativeBoundaryWrongDomain.test](module/LowpanNativeBoundaryWrongDomain.test) | Baseline | Regression | 0 | 1 | 0 | Native boundary membership is enforced at startup. |
| [LowpanNativeCcaPulse.test](module/LowpanNativeCcaPulse.test) | Baseline | Regression | 0 | 1 | 0 | A busy pulse during clear-channel assessment blocks transmission. |
| [LowpanNativeDeadlineBoundary.test](module/LowpanNativeDeadlineBoundary.test) | Baseline | Regression | 0 | 1 | 0 | One tick changes the maximum broadcast frame’s deadline outcome. |
| [LowpanNativeDomainDuplicateAddress.test](module/LowpanNativeDomainDuplicateAddress.test) | Baseline | Regression | 0 | 1 | 0 | Reusing a native identity blocks startup. |
| [LowpanNativeDomainMovingRadio.test](module/LowpanNativeDomainMovingRadio.test) | Baseline | Regression | 0 | 1 | 0 | The native domain excludes display-driven movement. |
| [LowpanNativeDomainRadioDelay.test](module/LowpanNativeDomainRadioDelay.test) | Baseline | Regression | 0 | 1 | 0 | The native profile disallows delayed radio input. |
| [LowpanNativeDomainSharedMedium.test](module/LowpanNativeDomainSharedMedium.test) | Baseline | Regression | 0 | 1 | 0 | The native medium cannot be shared across domains. |
| [LowpanNativeDomainUnlistedRadio.test](module/LowpanNativeDomainUnlistedRadio.test) | Baseline | Regression | 0 | 1 | 0 | All radios on the native medium must be listed. |
| [LowpanNativeEnvelope.test](module/LowpanNativeEnvelope.test) | Baseline | Regression | 0 | 1 | 0 | Native frames are revalidated before transmission. |
| [LowpanNativeForwardedPtb.test](module/LowpanNativeForwardedPtb.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | For the tested 1281-octet IPv6 packet, the router returns an ICMPv6 Packet Too Big on the sender’s 6LoWPAN interface with the outgoing IEEE 802.15.4 IPv6 MTU of 1280 octets. |
| [LowpanNativeIpv6Fragment.test](module/LowpanNativeIpv6Fragment.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the directly connected two-host echo case, a 1281-byte IPv6 packet crosses the 1280-byte MTU link using IPv6 source fragmentation and 6LoWPAN link fragmentation. |
| [LowpanNativeLifecycle.test](module/LowpanNativeLifecycle.test) | Baseline | Regression | 0 | 1 | 0 | A native crash leaves the previous tag guarded. |
| [LowpanNativeLifetime.test](module/LowpanNativeLifetime.test) | Baseline | Regression | 0 | 1 | 0 | Native queue expiry prevents sending. |
| [LowpanNativeReceive.test](module/LowpanNativeReceive.test) | gpt-6.1-terra | Mixed | 1 | 1 | 0 | The native receiver discards an otherwise valid DATA frame with a damaged FCS and filters a mismatched destination PAN or extended destination address. |
| [LowpanNativeRetry.test](module/LowpanNativeRetry.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | On a direct ACK-requested DATA transfer a wrong-DSN ACK leaves the attempt unsuccessful. The retry retains the DSN and a matching ACK completes it. |
| [LowpanNativeRetryEnvelope.test](module/LowpanNativeRetryEnvelope.test) | Baseline | Regression | 0 | 1 | 0 | A changed retained envelope blocks retransmission after ACK loss. |
| [LowpanNativeRetryExhaustion.test](module/LowpanNativeRetryExhaustion.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | With three retries allowed, substituting a wrong-DSN ACK on every direct ACK-requested attempt yields four sends with one DSN and retry exhaustion. |
| [LowpanNativeRouteOver.test](module/LowpanNativeRouteOver.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The router decrements IPv6 Hop Limit from 32 to 31 for both tested UDP payload sizes across the two configured PANs. |
| [LowpanNativeTransmissionCompletion.test](module/LowpanNativeTransmissionCompletion.test) | Baseline | Regression | 0 | 1 | 0 | Native completion callbacks preserve original packet identity, lifetime and outcome. |
| [LowpanNativeTurnaroundLifecycle.test](module/LowpanNativeTurnaroundLifecycle.test) | Baseline | Regression | 0 | 1 | 0 | Stop or crash during turnaround suppresses the interrupted tag. |
| [LowpanNativeTwoFlows.test](module/LowpanNativeTwoFlows.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The forwarding hop decrements the IPv6 Hop Limit once for each of the two UDP flows. |
| [LowpanNativeUdp.test](module/LowpanNativeUdp.test) | gpt-6.2-sol | Supported | 2 | 0 | 0 | For ff02::1 every observed native DATA transmission uses PAN 0x1234 and short broadcast 0xffff. Unicast uses the configured extended peer. |
| [LowpanNativeUncompressedExchange.test](module/LowpanNativeUncompressedExchange.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The native IPv6 echo with compression disabled uses the uncompressed IPv6 dispatch for the 16-byte run and fragmentation dispatch prefixes for the 200-byte run. |
| [LowpanOpaquePayload.test](module/LowpanOpaquePayload.test) | Baseline | Regression | 0 | 1 | 0 | Opaque compatibility payloads preserve bytes and local protocol metadata. |
| [LowpanOwnedBindings.test](module/LowpanOwnedBindings.test) | Baseline | Regression | 0 | 1 | 0 | Binding replacement transfers removal rights without changing static state. |
| [LowpanPayloadProtocolMismatch.test](module/LowpanPayloadProtocolMismatch.test) | Baseline | Regression | 0 | 1 | 0 | The configured payload protocol excludes a mismatched transmit request. |
| [LowpanPayloadUnknownProtocol.test](module/LowpanPayloadUnknownProtocol.test) | Baseline | Regression | 0 | 1 | 0 | Unknown payload protocols block setup. |
| [LowpanPeerReceive.test](module/LowpanPeerReceive.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | Reassembly separates two interleaved IPv6 datagrams of equal size and addresses by their distinct tags when subsequent fragments arrive before the first fragment. |
| [LowpanQueuedEnvelope.test](module/LowpanQueuedEnvelope.test) | Baseline | Regression | 0 | 1 | 0 | Compatibility queue entries are revalidated before access. |
| [LowpanQueuedRouteOver.test](module/LowpanQueuedRouteOver.test) | Baseline | Regression | 0 | 1 | 0 | Queued post-routing preserves enough state for two-hop delivery. |
| [LowpanReassemblyExpiry.test](module/LowpanReassemblyExpiry.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | For one incomplete datagram, the receiver signals reassembly expiry one configured timeout after the first arrival, a subsequent-format fragment, despite a duplicate arrival. |
| [LowpanRetryEnvelope.test](module/LowpanRetryEnvelope.test) | Baseline | Regression | 0 | 1 | 0 | A changed destination invalidates a retained retry without blocking later traffic. |
| [LowpanRetryLifetime.test](module/LowpanRetryLifetime.test) | Baseline | Regression | 0 | 1 | 0 | A missed retry deadline allows the following frame through. |
| [LowpanRouteOver.test](module/LowpanRouteOver.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the two-PAN static route, the router forwards both the 1280-byte UDP case and the 1281-byte source-fragmented UDP case with Hop Limit decremented by one. |
| [LowpanUdpNhc.test](module/LowpanUdpNhc.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | On the compatibility path the UDP NHC prefix encodes ports 0xf0b0 to 0xf0bf in mode 3 with checksum elision clear. |
| [LowpanUncompressedExchange.test](module/LowpanUncompressedExchange.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the configured two-node ICMPv6 exchange, the uncompressed dispatch is observed for the small echo and fragmentation dispatch prefixes for the large echo. |
| [LowpanUncompressedLifecycle.test](module/LowpanUncompressedLifecycle.test) | Baseline | Regression | 0 | 1 | 0 | Uncompressed echo recovers after orderly shutdown and crash. |
| [LowpanUncompressedUdp.test](module/LowpanUncompressedUdp.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | With compression disabled, the modeled dispatch identifies uncompressed IPv6 in the unicast and multicast cases. |
| [mqtt5_framing.test](module/mqtt5_framing.test) | gpt-6.1-terra | Regression | 0 | 3 | 0 | A CONNECT followed by a QoS 1 publication is extracted at every two-part split of a fixed stream. |
| [mqtt_framing.test](module/mqtt_framing.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | For the six tested PUBLISH Remaining Length boundaries, encoding uses the specified length digits. |
| [mqtt_lifecycle.test](module/mqtt_lifecycle.test) | Baseline | Weak | 0 | 0 | 1 | Application cycling should cancel pending timers and dispose of objects. |
| [mqtt_parameters.test](module/mqtt_parameters.test) | Baseline | Regression | 0 | 1 | 0 | Invalid MQTT settings fail local initialization. |
| [mqtt_serializer.test](module/mqtt_serializer.test) | gpt-6.1-terra | Regression | 0 | 1 | 0 | Sixteen MQTT packet cases pass the isolated serializer harness. |
| [mqtt_sessions.test](module/mqtt_sessions.test) | Baseline | Regression | 0 | 1 | 0 | Identifier wrap and repeated PUBREC preserve retry state. |
| [mqttsn_gateway_capacity.test](module/mqttsn_gateway_capacity.test) | Baseline | Regression | 0 | 1 | 0 | The gateway reports topic exhaustion without changing an independent mapping. |
| [mqttsn_gateway_lifecycle.test](module/mqttsn_gateway_lifecycle.test) | Baseline | Regression | 0 | 1 | 0 | Gateway lifecycle suppresses down-state sends and restores selected data flows. |
| [mqttsn_lifecycle.test](module/mqttsn_lifecycle.test) | Baseline | Regression | 0 | 1 | 0 | Client lifecycle limits sends and delivered values. |
| [mqttsn_restoration_capacity.test](module/mqttsn_restoration_capacity.test) | Baseline | Regression | 0 | 1 | 0 | Identifier pressure delays session restoration and pending publication. |
| [mqttsn_serializer.test](module/mqttsn_serializer.test) | Baseline | Regression | 0 | 1 | 0 | MQTT-SN vectors and payload boundaries survive serialization. |
| [mqttsn_stop_ack.test](module/mqttsn_stop_ack.test) | Baseline | Regression | 0 | 1 | 0 | Acknowledged shutdown suppresses repeated DISCONNECT and permits reconnect. |
| [mqttsn_stop_retry.test](module/mqttsn_stop_retry.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | For the configured unicast shutdown with no DISCONNECT acknowledgement, the scripted gateway observes the initial DISCONNECT and two retransmissions. |
| [mqttsn_stop_timeout.test](module/mqttsn_stop_timeout.test) | Baseline | Regression | 0 | 1 | 0 | A short shutdown timeout suppresses further DISCONNECT attempts. |
| [mqttsn_topic_capacity.test](module/mqttsn_topic_capacity.test) | gpt-6.2-sol | Weak | 0 | 0 | 1 | Topic and message identifier exhaustion is local to the session. |

### `tests/networks/mqttsn`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [MqttSnScriptedPeer.cc](networks/mqttsn/MqttSnScriptedPeer.cc) | Baseline | Regression | 0 | 1 | 0 | UDP scripts gate completion on ordered, deadline-bound exchanges. |

### `tests/protocol/6lowpan`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [LowpanAuthorityValidity.test](protocol/6lowpan/LowpanAuthorityValidity.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | At femtosecond resolution, the routed authority accepts the 65535-minute registration of a free address, rejects requests carrying a conflicting EUI-64 including zero-lifetime removal, and permits reuse after matching-EUI-64 removal. |
| [LowpanBorderRouterRegistration.test](protocol/6lowpan/LowpanBorderRouterRegistration.test) | Baseline | Regression | 0 | 1 | 0 | Native registration and routed requests share border-router ownership. |
| [LowpanContextAdvertisements.test](protocol/6lowpan/LowpanContextAdvertisements.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The tested relay advertises contexts to a downstream host. In the 200-minute context and 10,000-second prefix case, the observed relay lifetimes are bounded by those inputs. The host expiry case checks continued decompression when compression expires. |
| [LowpanDiscoveryCompression.test](protocol/6lowpan/LowpanDiscoveryCompression.test) | Baseline | Regression | 0 | 1 | 0 | Asymmetric compression context knowledge permits discovery. |
| [LowpanExtendedHostLifecycle.test](protocol/6lowpan/LowpanExtendedHostLifecycle.test) | Baseline | Regression | 0 | 1 | 0 | Host identity history persists through retirement while stale responses cannot revive invalid service. |
| [LowpanExtendedHostRegistration.test](protocol/6lowpan/LowpanExtendedHostRegistration.test) | Baseline | Regression | 0 | 1 | 0 | Automatic registration follows the tested transaction sequence and recovery paths. |
| [LowpanExtendedRegistration.test](protocol/6lowpan/LowpanExtendedRegistration.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The updated router returns the registered IPv6 address in the Target Address of the solicited NA and includes an EARO with the T flag set and the tested transaction ID. |
| [LowpanExtendedRegistrationRaces.test](protocol/6lowpan/LowpanExtendedRegistrationRaces.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | After a routed Moved EDAC for TID 240, the old registration is absent at the sampled checks despite a delayed Success for the same TID with a changed lifetime. In the case with a pending TID 241, its subsequent Success establishes reachability. |
| [LowpanExtensionNhc.test](protocol/6lowpan/LowpanExtensionNhc.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The literal EID 7, NH 0 encoding expands to nested IPv6. The two tested Routing headers that exceed first-fragment capacity use an inline IPv6 Next Header. |
| [LowpanFragmentForwarding.test](protocol/6lowpan/LowpanFragmentForwarding.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the tested two-PAN UDP route, the router starts forwarding before the source submits its last fragment. With a registered accepting policy hook, the router completes reassembly before or at the first outbound fragment submission. |
| [LowpanFragmentForwardingLifecycle.test](protocol/6lowpan/LowpanFragmentForwardingLifecycle.test) | Baseline | Regression | 0 | 1 | 0 | Restart prevents old forwarding state from completing a second datagram. |
| [LowpanFragmentForwardingMtu.test](protocol/6lowpan/LowpanFragmentForwardingMtu.test) | Baseline | Regression | 0 | 1 | 0 | Forwarding MTU uses original length and reacts to a changed path. |
| [LowpanHostRegistration.test](protocol/6lowpan/LowpanHostRegistration.test) | Baseline | Regression | 0 | 1 | 0 | Host registration failure bounds retries and suppresses data. |
| [LowpanHostRetryTiming.test](protocol/6lowpan/LowpanHostRetryTiming.test) | Baseline | Regression | 0 | 1 | 0 | Advertised intervals govern host retries and final response acceptance. |
| [LowpanMeshForwarding.test](protocol/6lowpan/LowpanMeshForwarding.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the tested A–B–C mesh, B preserves the originator and final addresses and decrements Hops Left on relayed unicast and broadcast frames. The unicast run configured with one hop requires a hop-exhaustion drop and no relay transmission. |
| [LowpanMultihopRegistration.test](protocol/6lowpan/LowpanMultihopRegistration.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the exercised multihop registration, the 6LR waits for a DAC before acknowledging a new registration, retries a DAR when no DAC returns, and removes the usable neighbor binding and its owned route after a zero-lifetime registration or expiry. |
| [LowpanNativeFragmentBoundaries.test](protocol/6lowpan/LowpanNativeFragmentBoundaries.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In four native link profiles sweeping IPv6 sizes 40 through 1280, emitted fragments encode uncompressed datagram size and eight-octet offsets from the original IPv6 start. The tested multicast frames carry the configured PAN and short broadcast destination 0xffff. |
| [LowpanNativeIdentityIsolation.test](protocol/6lowpan/LowpanNativeIdentityIsolation.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the tested native MAC injections, interleaved fragments with equal size and tag yield the expected datagrams when the source address differs or when the destination address changes from extended unicast to short broadcast. |
| [LowpanNativeReassembly.test](protocol/6lowpan/LowpanNativeReassembly.test) | Baseline | Regression | 0 | 1 | 0 | Native reassembly handles conflicting inputs and fixed deadlines. |
| [LowpanNativeReceiveRestart.test](protocol/6lowpan/LowpanNativeReceiveRestart.test) | Baseline | Regression | 0 | 1 | 0 | Old partial datagrams and expiry timers do not survive restart. |
| [LowpanNativeTagGuards.test](protocol/6lowpan/LowpanNativeTagGuards.test) | Baseline | Regression | 0 | 1 | 0 | Sender tag guards survive restart and reopen exactly on time. |
| [LowpanNdWireValidation.test](protocol/6lowpan/LowpanNdWireValidation.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The receiver discards the 31-octet Code 0 DAR, the one-octet DAC input and the Neighbor Solicitation containing a zero-length option. |
| [LowpanNeighborRegistration.test](protocol/6lowpan/LowpanNeighborRegistration.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the one-slot native router fixture, the tested ownership conflicts and full-table request return statuses 1 and 2, respectively, to the EUI-64-derived IPv6 link-local and native destinations. A zero-lifetime request for the registered address receives a success reply and removes its binding. The other one-minute binding stops resolving at expiry. |
| [LowpanPacedFragmentation.test](protocol/6lowpan/LowpanPacedFragmentation.test) | Baseline | Regression | 0 | 1 | 0 | Source pacing gates continuation and bounds recovery. |
| [LowpanPagingDispatch.test](protocol/6lowpan/LowpanPagingDispatch.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The tested Page 1 LOWPAN_IPHC vectors deliver the expected IPv6 bytes. For the tested unknown ESC extension type, a mesh relay forwards the extension bytes and the final recipient drops the packet. |
| [LowpanPinnedSourceValidity.test](protocol/6lowpan/LowpanPinnedSourceValidity.test) | Baseline | Regression | 0 | 1 | 0 | Pinned IPv6 and native addressing cannot bypass registration. |
| [LowpanRegistrarValidity.test](protocol/6lowpan/LowpanRegistrarValidity.test) | Baseline | Regression | 0 | 1 | 0 | Local target validity and maximum lifetime constrain registrar replies. |
| [LowpanRegistrationAuthority.test](protocol/6lowpan/LowpanRegistrationAuthority.test) | Baseline | Regression | 0 | 1 | 0 | Routed ownership state produces bounded replies including an exact-expiry probe. |
| [LowpanRouterDiscovery.test](protocol/6lowpan/LowpanRouterDiscovery.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | For the exercised native Router Solicitations, the router unicasts Router Advertisements to the solicitor with a native destination matching the address in the solicitation’s source link-layer address option, includes its own source link-layer address option, and clears the on-link bit in all three Prefix Information Options. |
| [LowpanSelectiveRecovery.test](protocol/6lowpan/LowpanSelectiveRecovery.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In three eight-link runs without injected loss, the source receives an RFRAG-ACK with the matching tag and the requested fragment bit set for each X-marked source fragment. |
| [LowpanSelectiveRecoveryLifecycle.test](protocol/6lowpan/LowpanSelectiveRecoveryLifecycle.test) | Baseline | Regression | 0 | 1 | 0 | Source or relay restart interrupts recovery while retaining bounded history. |
| [LowpanSelectiveRecoveryNoUdp.test](protocol/6lowpan/LowpanSelectiveRecoveryNoUdp.test) | Baseline | Regression | 0 | 1 | 0 | Raw IPv6 recovery separates loss, invalid transit and tag reuse. |
| [LowpanStatefulContexts.test](protocol/6lowpan/LowpanStatefulContexts.test) | Baseline | Regression | 0 | 1 | 0 | Context snapshots survive expiry but replacement invalidates pending reception. |

### `tests/protocol/coap`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [CoapBlock1ElectiveOptions.test](protocol/coap/CoapBlock1ElectiveOptions.test) | gpt-6.2-sol | Supported | 2 | 0 | 0 | In the tested two-block PUT, a Size1 estimate of 60 bytes on block zero does not prevent the server from accepting the final Block1 request and storing the actual 42-byte body. |
| [CoapChecks.h](protocol/coap/CoapChecks.h) | Baseline | Regression | 0 | 1 | 0 | The scripted peer can encode option extensions independently and reject malformed wire envelopes. |
| [CoapLifecycle.test](protocol/coap/CoapLifecycle.test) | gpt-6.2-sol | Regression | 0 | 2 | 0 | Stopping records four aborts after four submissions, rejects a GET and an Observe subscription while down, and permits a fresh GET after restart. |
| [CoapStatistics.test](protocol/coap/CoapStatistics.test) | Baseline | Regression | 0 | 1 | 0 | Multiblock transfers, cache hits, retries and stop produce balanced logical request statistics. |
| [CoapTestPeer.cc](protocol/coap/CoapTestPeer.cc) | Baseline | Regression | 0 | 1 | 0 | The peer records received application bytes separately from outbound send signals. |
| [CoapTestPeer.h](protocol/coap/CoapTestPeer.h) | Baseline | Regression | 0 | 1 | 0 | Fixtures can compare source, port, time and raw body or schedule malformed traffic. |
| [Lwm2mPeers.test](protocol/coap/Lwm2mPeers.test) | gpt-6.2-sol | Regression | 0 | 2 | 0 | A scripted device registers and receives two reverse Reads over UDP. |
| [Rfc6690ResourceDiscovery.test](protocol/coap/Rfc6690ResourceDiscovery.test) | Baseline | Regression | 0 | 1 | 0 | The discovery listing and selected resource filters return the expected links and errors. |
| [Rfc7252ConfirmableRetry.test](protocol/coap/Rfc7252ConfirmableRetry.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | For the tested IPv4 confirmable requests, the client retains the Message ID on retries and doubles the retransmission interval under sustained loss. |
| [Rfc7252CongestionAdmission.test](protocol/coap/Rfc7252CongestionAdmission.test) | gpt-6.2-sol | Regression | 0 | 2 | 0 | One blocked peer allows another to complete and an empty ACK releases a pending request. |
| [Rfc7252DuplicateSuppression.test](protocol/coap/Rfc7252DuplicateSuppression.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the scripted Confirmable GET and POST duplicate exchanges, consecutive acknowledgements carry identical CoAP bytes and the duplicate does not add a resource effect. |
| [Rfc7252MalformedDatagrams.test](protocol/coap/Rfc7252MalformedDatagrams.test) | gpt-6.2-sol | Supported | 2 | 0 | 0 | The peer receives no datagram in the 100 ms window after sending the version-2 CON. The first datagram received at the peer within 200 ms after each of five selected malformed version-1 CONs has RST type, code 0.00 and the request Message ID. The first datagram received at the peer within 200 ms after the CON GET with unrecognized critical option 99 is a 4.02 ACK with the same Message ID and token. |
| [Rfc7252MessageEncoding.test](protocol/coap/Rfc7252MessageEncoding.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | The synthetic POST uses the extended CoAP option delta and length encodings and a payload marker. The empty NON POST preserves URI component boundaries and omits the marker. |
| [Rfc7252NonConfirmable.test](protocol/coap/Rfc7252NonConfirmable.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The server suppresses the sampled same-endpoint NON GET duplicate. A later GET reusing the Message ID with a different token is handled in this configuration. |
| [Rfc7252OptionsAndConditions.test](protocol/coap/Rfc7252OptionsAndConditions.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The exercised client URI preserves an encoded slash inside a single Uri-Path option. Failed PUT preconditions return 4.12 in the exercised cases. Unknown critical option 101 produces 4.02 on the Confirmable request and a matching Reset on the Confirmable response. |
| [Rfc7252ResetAndEmpty.test](protocol/coap/Rfc7252ResetAndEmpty.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The server answers the scripted Empty CON ping with RST type, code 0.00, a zero-length token and the same Message ID. |
| [Rfc7252ResourceMethods.test](protocol/coap/Rfc7252ResourceMethods.test) | Baseline | Regression | 0 | 1 | 0 | The selected reads and mutations produce expected response metadata and content. |
| [Rfc7252ResponseMatching.test](protocol/coap/Rfc7252ResponseMatching.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | Of the three scripted NON responses from hostB, the client records only the response with the request token and the destination UDP port as its source port. |
| [Rfc7252SeparateResponse.test](protocol/coap/Rfc7252SeparateResponse.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the deferred IPv4 CON exchange, the first received ACK echoes the request Message ID with code 0.00 and a zero-length token, followed by 3.8 s without a client send signal. |
| [Rfc7641ObserveCancellation.test](protocol/coap/Rfc7641ObserveCancellation.test) | gpt-6.2-sol | Supported | 3 | 0 | 0 | The explicit deregistration example receives 2.05 without Observe and leaves the server observer list empty. The reset example also leaves the list empty. Deletion and an incompatible format change yield 4.04 and 4.06 without Observe, respectively. |
| [Rfc7641ObserveFreshness.test](protocol/coap/Rfc7641ObserveFreshness.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In all three configured runs, the server receives a refresh GET with the registration token and identical non-ETag options. The next client send after the initial response falls in the configured post-expiry window. |
| [Rfc7641ObserveNotifications.test](protocol/coap/Rfc7641ObserveNotifications.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The observed confirmable notification retry preserves the dropped notification’s message ID, token, body and ETag while advancing the Observe value in this non-wrapping example. |
| [Rfc7641ObserveRegistration.test](protocol/coap/Rfc7641ObserveRegistration.test) | Baseline | Regression | 0 | 1 | 0 | Consumers share a server relation and fresh values are available synchronously. |
| [Rfc7641ObserveReordering.test](protocol/coap/Rfc7641ObserveReordering.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The client acknowledges the six confirmable notifications carrying the observation token and delivers only the scripted sequence that is fresh under the Observe ordering rule. |
| [Rfc7959Block1Upload.test](protocol/coap/Rfc7959Block1Upload.test) | gpt-6.2-sol | Mixed | 2 | 1 | 0 | In the 160-byte firmware PUT case, the first observed reply is a provisional Block1 response, a GET started after that reply reads the old firmware, and a GET started after both requests complete reads the full update. |
| [Rfc7959Block2Download.test](protocol/coap/Rfc7959Block2Download.test) | gpt-6.2-sol | Supported | 2 | 0 | 0 | In the configured 64-byte Block2 GET for /large, three matched 2.05 Content responses carry 64, 64 and 32 bytes, with M set on the first two and clear on the last. The client exposes one completed 160-byte body at the checkpoint. |
| [Rfc7959BlockErrorsAndGc.test](protocol/coap/Rfc7959BlockErrorsAndGc.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | For the configured 128-byte limit, two sequential Block1 PUTs without request Size1 exercise the permitted 4.13 rejection of an oversized transfer and the recommended response Size1 giving the maximum acceptable size. |
| [Rfc7959BlockNegotiation.test](protocol/coap/Rfc7959BlockNegotiation.test) | Baseline | Regression | 0 | 1 | 0 | Changing from 64 to 32 bytes preserves offsets on both PUT and GET. |
| [Rfc7959ObserveBlock2.test](protocol/coap/Rfc7959ObserveBlock2.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the configured 64-byte Block2 observation, the client delivers the initial patterned 150-byte representation and omits the Observe option on its two Block2 continuation requests. |
| [Rfc7959ObserveVersionChange.test](protocol/coap/Rfc7959ObserveVersionChange.test) | Baseline | Regression | 0 | 1 | 0 | New versions replace delayed or inconsistent partial representations. |
| [Rfc9175RequestTag.test](protocol/coap/Rfc9175RequestTag.test) | gpt-6.2-sol | Supported | 2 | 0 | 0 | For two interleaved tagged Block1 PUTs to the same resource from one endpoint, the server stores both bodies separately and omits Request-Tag from the checked responses. |

### `tests/protocol/coapdtls`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [CoapDtlsLifecycle.test](protocol/coapdtls/CoapDtlsLifecycle.test) | gpt-6.2-sol | Regression | 0 | 3 | 0 | Stopping during delayed setup and stopping after Observe registration produce different client callbacks and outbound signals. |
| [CoapDtlsStatistics.test](protocol/coapdtls/CoapDtlsStatistics.test) | Baseline | Regression | 0 | 1 | 0 | The protected cache hit avoids transport traffic and termination balances the application counters. |
| [CoapDtlsTestPeer.cc](protocol/coapdtls/CoapDtlsTestPeer.cc) | Baseline | Regression | 0 | 1 | 0 | The peer separates delivered application bytes by association and records establishment, closure and errors. |
| [CoapDtlsTestPeer.h](protocol/coapdtls/CoapDtlsTestPeer.h) | Baseline | Regression | 0 | 1 | 0 | The peer exposes established-session data and callback histories to the fixtures. |
| [Rfc7252DtlsHandshakeAndExchange.test](protocol/coapdtls/Rfc7252DtlsHandshakeAndExchange.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The initial ClientHello omits the cookie extension and the second ClientHello echoes the nonempty server cookie with the legacy cookie field empty. The first CoAP GET follows the delayed handshake. |
| [Rfc7252DtlsIpv6Certificate.test](protocol/coapdtls/Rfc7252DtlsIpv6Certificate.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The configured IPv6 peers complete the selected GET and PUT. |
| [Rfc7252DtlsReliabilityAndRekey.test](protocol/coapdtls/Rfc7252DtlsReliabilityAndRekey.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The same confirmable PUT is retried at twice the preceding interval after the two scripted losses. |
| [Rfc7252DtlsSessionIsolation.test](protocol/coapdtls/Rfc7252DtlsSessionIsolation.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In this two-session exchange, no delayed response to the first GET is delivered to the peer before it reuses Message ID 42 on the second session, which returns content with the second request token. |
| [Rfc7641DtlsObserve.test](protocol/coapdtls/Rfc7641DtlsObserve.test) | gpt-6.2-sol | Regression | 0 | 2 | 0 | Closing an association removes the client and server observation state. |
| [Rfc7959DtlsBlockwise.test](protocol/coapdtls/Rfc7959DtlsBlockwise.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | Two overlapping Block1 PUTs to the same resource on one DTLS association use stable, distinct Request-Tags and produce separate, unmixed bodies. |

### `tests/protocol/dtls`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [Dtls12Delivery.h](protocol/dtls/Dtls12Delivery.h) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The shared DTLS 1.2 probe checks handshake counts, typed record headers and the full application packets at each driver. |
| [Dtls12Resumption.h](protocol/dtls/Dtls12Resumption.h) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The legacy observer checks counts of selected PSK handshake messages and saves the message sequence, record number and bytes of server tickets. |
| [DtlsArrivalDeadline.h](protocol/dtls/DtlsArrivalDeadline.h) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The first server response to a competing ClientHello occurs at the later of the original one-second deadline and the competing arrival. |
| [DtlsAuthResponse.h](protocol/dtls/DtlsAuthResponse.h) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A fresh helper compares the request context and complete typed certificate list, including an expected empty list. |
| [DtlsCertificateProfile.h](protocol/dtls/DtlsCertificateProfile.h) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The helper keeps separate expectations and observations for each of three server DTLS modules. |
| [DtlsCidRequest.h](protocol/dtls/DtlsCidRequest.h) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The shared request scenario observes the request ACK, a timeout on the saved handle and subsequent delivery on the initial server handle. |
| [DtlsFragmentTestUtils.h](protocol/dtls/DtlsFragmentTestUtils.h) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The fragment helpers require successful record and transport edits and compare record, UDP and IPv4 lengths with the rebuilt chunks. |
| [DtlsFragmentedOffer.h](protocol/dtls/DtlsFragmentedOffer.h) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The helper counts contiguous hello bytes at client output and server input and checks both directions of application delivery after legacy selection. |
| [DtlsHeartbeatTestUtils.h](protocol/dtls/DtlsHeartbeatTestUtils.h) | Baseline | Regression | 0 | 1 | 0 | Probe tests record admission on the first available association. |
| [DtlsHelloChecks.h](protocol/dtls/DtlsHelloChecks.h) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The test helper distinguishes an absent extension from an empty one and extracts the first PSK identity or an eight-byte receive CID. |
| [DtlsPathMtuChecks.h](protocol/dtls/DtlsPathMtuChecks.h) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The path MTU helpers compare DTLS send sizes with unfragmented IPv4 UDP sizes and check both endpoints’ budget histories across migration. |
| [DtlsProbeQuote.h](protocol/dtls/DtlsProbeQuote.h) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The quote observer relates ICMP feedback to oversized client attempts by IPv4 identification and, for the longer quotes, DTLS record number. |
| [DtlsRetryChecks.h](protocol/dtls/DtlsRetryChecks.h) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The retry helper identifies a type-2 HelloRetryRequest by the full random, selected version and a nonempty framed cookie. |
| [DtlsTestApp.h](protocol/dtls/DtlsTestApp.h) | Baseline | Regression | 0 | 1 | 0 | The driver records delivery order and handle identity for normal packets. |
| [DtlsTestUtils.h](protocol/dtls/DtlsTestUtils.h) | Baseline | Regression | 0 | 1 | 0 | The protocol helpers distinguish setup milestones and inspect nested records. |
| [DtlsTicketChecks.h](protocol/dtls/DtlsTicketChecks.h) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The ticket helper compares a 16-byte identity and checks the requested hello extension shapes in the four resumption fixtures. |
| [DtlsUpdateFragment.h](protocol/dtls/DtlsUpdateFragment.h) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The tap substitutes the first two KeyUpdate fragments and leaves the next retry intact. The guard checks server ACKs before and after the valid arrival. |
| [Rfc6347ApiBounds.test](protocol/dtls/Rfc6347ApiBounds.test) | Baseline | Regression | 0 | 1 | 0 | Legacy API refuses modern operations and stops at the record limit. |
| [Rfc6347AssociationLimit.test](protocol/dtls/Rfc6347AssociationLimit.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The DTLS 1.2 server with a one-association limit keeps the first connection usable after the second client reports an error. |
| [Rfc6347CallbackClose.test](protocol/dtls/Rfc6347CallbackClose.test) | Baseline | Regression | 0 | 1 | 0 | Closing from the first receive callback blocks queued delivery. |
| [Rfc6347Close.test](protocol/dtls/Rfc6347Close.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the DTLS 1.2 PSK case, the server reports closure after the client's close_notify and reports a send error when asked to send on that association. |
| [Rfc6347Coalesced.test](protocol/dtls/Rfc6347Coalesced.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the configured DTLS 1.2 PSK handshake, the client establishes when ServerHello and ServerHelloDone from the same server flight are carried in one record. |
| [Rfc6347Datagrams.test](protocol/dtls/Rfc6347Datagrams.test) | Baseline | Regression | 0 | 1 | 0 | Loss and size boundaries preserve datagram delivery semantics. |
| [Rfc6347DeadlineBeforeHandoff.test](protocol/dtls/Rfc6347DeadlineBeforeHandoff.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The DTLS 1.2 client times out before its delayed first send. No client lower send or handshake retry signal appears in the monitored interval. |
| [Rfc6347FinalRetention.test](protocol/dtls/Rfc6347FinalRetention.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The seeded DTLS 1.2 exchange recovers from prolonged suppression of server Finished packets. |
| [Rfc6347FirstArrivalDeadline.test](protocol/dtls/Rfc6347FirstArrivalDeadline.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A ClientHello arriving one nanosecond before the first peer deadline waits until the deadline for the server response. A ClientHello arriving one nanosecond after gets an immediate response. |
| [Rfc6347Handshake.test](protocol/dtls/Rfc6347Handshake.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | After both endpoints report establishment in the configured DTLS 1.2 PSK run, the server application receives one packet of 1100 copies of byte 101, then the client application receives one packet of 700 copies of byte 102, as counted at their respective checkpoints. |
| [Rfc6347HandshakeCertificate.test](protocol/dtls/Rfc6347HandshakeCertificate.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The DTLS 1.2 server certificate profile delivers the complete forward and reverse application packets after establishment. |
| [Rfc6347HandshakeMutual.test](protocol/dtls/Rfc6347HandshakeMutual.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The DTLS 1.2 mutual certificate profile delivers the complete forward and reverse application packets after establishment. |
| [Rfc6347Heartbeat.test](protocol/dtls/Rfc6347Heartbeat.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the established DTLS 1.2 association, the client rejects an immediate second probe while the first is outstanding, and the server response copies the first request payload byte for byte. |
| [Rfc6347HeartbeatCid.test](protocol/dtls/Rfc6347HeartbeatCid.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | For the tested DTLS 1.2 association, a second immediate probe is refused while the first is pending, and the peer copies the first request payload byte for byte into its HeartbeatResponse. |
| [Rfc6347HeartbeatMalformedLength.test](protocol/dtls/Rfc6347HeartbeatMalformedLength.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The server emits no response or alert for a HeartbeatRequest that declares a 65535-byte payload in a 27-byte body. It echoes the valid retry payload. |
| [Rfc6347HeartbeatPermissions.test](protocol/dtls/Rfc6347HeartbeatPermissions.test) | Baseline | Regression | 0 | 1 | 0 | Directional permissions gate probe admission. |
| [Rfc6347HeartbeatTimeout.test](protocol/dtls/Rfc6347HeartbeatTimeout.test) | Baseline | Regression | 0 | 1 | 0 | Lost replies cause bounded retries without closing data service. |
| [Rfc6347HeartbeatWrongResponse.test](protocol/dtls/Rfc6347HeartbeatWrongResponse.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | One admitted DTLS 1.2 heartbeat probe sends a second request by the time it succeeds in the first-response payload-mutation scenario. |
| [Rfc6347Lifecycle.test](protocol/dtls/Rfc6347Lifecycle.test) | Baseline | Regression | 0 | 1 | 0 | Stop and crash allow later service across retention expiry. |
| [Rfc6347MalformedCcs.test](protocol/dtls/Rfc6347MalformedCcs.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The configured DTLS 1.2 PSK server emits decode_error and reports an error without establishment during the check after the tap changes the first client ChangeCipherSpec value to zero. |
| [Rfc6347MalformedCertificate.test](protocol/dtls/Rfc6347MalformedCertificate.test) | Baseline | Regression | 0 | 1 | 0 | A changed certificate byte aborts the client handshake. |
| [Rfc6347MalformedFinished.test](protocol/dtls/Rfc6347MalformedFinished.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The server rejects the tested DTLS 1.2 PSK Finished whose handshake header declares a total length of 11 bytes. |
| [Rfc6347PathMtu.test](protocol/dtls/Rfc6347PathMtu.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | In DTLS 1.2 with CID, the client sends the seven IPv4 discovery probes with DF set and without endpoint fragmentation. |
| [Rfc6347PathMtuBlackhole.test](protocol/dtls/Rfc6347PathMtuBlackhole.test) | Baseline | Regression | 0 | 1 | 0 | A silent MTU reduction suspends forward traffic until recovery. |
| [Rfc6347PathMtuIpv4Hint.test](protocol/dtls/Rfc6347PathMtuIpv4Hint.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | After an IPv4 Packet Too Big message, DTLS 1.2 probes the suggested size and waits for the matching response before raising the application budget. |
| [Rfc6347PathMtuIpv6.test](protocol/dtls/Rfc6347PathMtuIpv6.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the configured routed IPv6 case, the forward application datagram limit remains unchanged at the reported Packet Too Big result and later rises to a size consistent with the forward MTU and protocol overhead. The reverse endpoint reports a higher limit. |
| [Rfc6347PathMtuIsolation.test](protocol/dtls/Rfc6347PathMtuIsolation.test) | Baseline | Regression | 0 | 1 | 0 | Probe loss affects only the targeted association. |
| [Rfc6347PathMtuLifecycle.test](protocol/dtls/Rfc6347PathMtuLifecycle.test) | Baseline | Regression | 0 | 1 | 0 | Lifecycle changes cancel pending discovery. |
| [Rfc6347PathMtuMigration.test](protocol/dtls/Rfc6347PathMtuMigration.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Both DTLS 1.2 endpoints restart their application budgets at base after the IPv4 move and confirm a lower maximum on the original handles. |
| [Rfc6347PathMtuMigrationIpv6.test](protocol/dtls/Rfc6347PathMtuMigrationIpv6.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Both DTLS 1.2 endpoints restart their application budgets at base after the IPv6 move and confirm a lower maximum on the original handles. |
| [Rfc6347PathMtuMinimumBase.test](protocol/dtls/Rfc6347PathMtuMinimumBase.test) | Baseline | Regression | 0 | 1 | 0 | Six minimum probe configurations leave 27 application bytes. |
| [Rfc6347PathMtuNoCid.test](protocol/dtls/Rfc6347PathMtuNoCid.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | In DTLS 1.2 without CID, the client sends the seven IPv4 discovery probes with DF set and without endpoint fragmentation. |
| [Rfc6347PathMtuShortQuote.test](protocol/dtls/Rfc6347PathMtuShortQuote.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | At the post-timeout check the DTLS 1.2 client has received short feedback and retains its earlier budget. |
| [Rfc6347PathMtuStaleQuote.test](protocol/dtls/Rfc6347PathMtuStaleQuote.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | At the post-timeout check the DTLS 1.2 client has received delayed feedback and retains its earlier budget. |
| [Rfc6347ReassemblyLimit.test](protocol/dtls/Rfc6347ReassemblyLimit.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A 4006-byte DTLS 1.2 Certificate fails with reassembly budgets of 1000 and 4005 bytes. Both peers establish at 4006 bytes. |
| [Rfc6347Recovery.test](protocol/dtls/Rfc6347Recovery.test) | Baseline | Regression | 0 | 1 | 0 | Handshake recovery after lost cookie challenge preserves processing counts. |
| [Rfc6347RecoveryCcsReorder.test](protocol/dtls/Rfc6347RecoveryCcsReorder.test) | Baseline | Regression | 0 | 1 | 0 | Handshake recovery after 150 ms CCS delay preserves processing counts. |
| [Rfc6347RecoveryCertificate.test](protocol/dtls/Rfc6347RecoveryCertificate.test) | Baseline | Regression | 0 | 1 | 0 | Handshake recovery after third certificate fragment loss preserves processing counts. |
| [Rfc6347RecoveryCertificateNoCookie.test](protocol/dtls/Rfc6347RecoveryCertificateNoCookie.test) | Baseline | Regression | 0 | 1 | 0 | Handshake recovery after third certificate fragment loss without cookies preserves processing counts. |
| [Rfc6347RecoveryServerFlight.test](protocol/dtls/Rfc6347RecoveryServerFlight.test) | Baseline | Regression | 0 | 1 | 0 | Handshake recovery after lost ServerHello and Done preserves processing counts. |
| [Rfc6347Renegotiation.test](protocol/dtls/Rfc6347Renegotiation.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the tested DTLS 1.2 PSK association, the server declines a modeled post-handshake ClientHello by sending a warning-level no_renegotiation alert. |
| [Rfc6347Replay.test](protocol/dtls/Rfc6347Replay.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The receiver delivers marker 1 once by the checkpoint in a DTLS 1.2 run configured with a prompt copy and a delayed copy of its application record. |
| [Rfc6347Resumption.test](protocol/dtls/Rfc6347Resumption.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the DTLS 1.2 PSK case configured for session tickets, both peers report the reopened association as resumed. The aggregate record counts match the sampled message types in one full and one abbreviated exchange with ticket renewal. |
| [Rfc6347ResumptionCacheAfterFinished.test](protocol/dtls/Rfc6347ResumptionCacheAfterFinished.test) | Baseline | Regression | 0 | 1 | 0 | An incomplete first handshake cannot seed client resumption. |
| [Rfc6347ResumptionCertificate.test](protocol/dtls/Rfc6347ResumptionCertificate.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the ticket-enabled DTLS 1.2 certificate scenario, the peers report a resumed second association, and the observed packets containing NewSessionTicket have an epoch-zero legacy record header. |
| [Rfc6347ResumptionCertificateSessionId.test](protocol/dtls/Rfc6347ResumptionCertificateSessionId.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the configured DTLS 1.2 mutual-certificate reconnect with tickets disabled, both peers report resumption and the two exchanges have the sampled message counts expected for an abbreviated second handshake. |
| [Rfc6347ResumptionClientCrash.test](protocol/dtls/Rfc6347ResumptionClientCrash.test) | Baseline | Regression | 0 | 1 | 0 | Client crash clears resumption after a lost final flight. |
| [Rfc6347ResumptionClientStop.test](protocol/dtls/Rfc6347ResumptionClientStop.test) | Baseline | Regression | 0 | 1 | 0 | Client stop clears resumption after a lost final flight. |
| [Rfc6347ResumptionCrossVersionLegacyTicket.test](protocol/dtls/Rfc6347ResumptionCrossVersionLegacyTicket.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The dual-version server receives the DTLS 1.2 ticket in the 1.3 retry’s first PSK identity. The retry client sees a Certificate and both peers report full setup. |
| [Rfc6347ResumptionCrossVersionModernTicket.test](protocol/dtls/Rfc6347ResumptionCrossVersionModernTicket.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The dual-version server receives the DTLS 1.3 ticket in the 1.2 retry’s session ticket extension. The retry client sees a Certificate and both peers report full setup. |
| [Rfc6347ResumptionEarlyRefused.test](protocol/dtls/Rfc6347ResumptionEarlyRefused.test) | Baseline | Regression | 0 | 1 | 0 | Early data is refused while legacy resumption succeeds. |
| [Rfc6347ResumptionEviction.test](protocol/dtls/Rfc6347ResumptionEviction.test) | Baseline | Regression | 0 | 1 | 0 | Reusing the first ticket after renewal requires full setup. |
| [Rfc6347ResumptionExpiry.test](protocol/dtls/Rfc6347ResumptionExpiry.test) | Baseline | Regression | 0 | 1 | 0 | A ticket retry after 1.1 s uses a full handshake. |
| [Rfc6347ResumptionFinalRetention.test](protocol/dtls/Rfc6347ResumptionFinalRetention.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The tested DTLS 1.2 PSK resumption recovers from prolonged loss of the client Finished. |
| [Rfc6347ResumptionIncompatibleOffer.test](protocol/dtls/Rfc6347ResumptionIncompatibleOffer.test) | Baseline | Regression | 0 | 1 | 0 | Changing the resumed offer to suite 0x00a8 prevents establishment. |
| [Rfc6347ResumptionInvalidTicketWithSessionId.test](protocol/dtls/Rfc6347ResumptionInvalidTicketWithSessionId.test) | Baseline | Regression | 0 | 1 | 0 | A one-byte invalid ticket alongside a session ID forces full setup. |
| [Rfc6347ResumptionLoss.test](protocol/dtls/Rfc6347ResumptionLoss.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The repeated DTLS 1.2 renewal keeps the handshake message sequence and ticket bytes but changes the epoch-zero record number. |
| [Rfc6347ResumptionMalformedTicket.test](protocol/dtls/Rfc6347ResumptionMalformedTicket.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A client error follows receipt of a ticket with an extra array byte. Injecting those same 17 bytes into the retry leads to a full handshake. |
| [Rfc6347ResumptionServerLifecycle.test](protocol/dtls/Rfc6347ResumptionServerLifecycle.test) | Baseline | Regression | 0 | 1 | 0 | Server lifecycle changes prevent reuse of earlier sessions. |
| [Rfc6347ResumptionSessionId.test](protocol/dtls/Rfc6347ResumptionSessionId.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The server echoes the original session ID offered on reconnect. After the resumed ServerHello, server then client each send ChangeCipherSpec followed by Finished. |
| [Rfc6347ResumptionSessionIdExpiry.test](protocol/dtls/Rfc6347ResumptionSessionIdExpiry.test) | Baseline | Regression | 0 | 1 | 0 | A 1.1 s session-ID retry performs a full exchange. |
| [Rfc6347ResumptionSharedVersions.test](protocol/dtls/Rfc6347ResumptionSharedVersions.test) | Baseline | Regression | 0 | 1 | 0 | Resuming the legacy peer preserves a second association. |
| [Rfc6347ResumptionUnknownTicket.test](protocol/dtls/Rfc6347ResumptionUnknownTicket.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The original ticket resumes the DTLS 1.2 session. Changing the first byte’s high bit leads to a full handshake instead. |
| [Rfc6347ResumptionUnsupportedExtension.test](protocol/dtls/Rfc6347ResumptionUnsupportedExtension.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The DTLS 1.2 PSK client reports alert description 110 and an error without establishing after extension 0x1234 is appended to the first ServerHello. |
| [Rfc6347SharedVersions.test](protocol/dtls/Rfc6347SharedVersions.test) | Baseline | Regression | 0 | 1 | 0 | Closing the legacy client leaves its neighbor usable. |
| [Rfc9146ConnectionId.test](protocol/dtls/Rfc9146ConnectionId.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | In the PSK with connection IDs profile, observed epoch-one application sends carry outer type 25, an eight-byte CID and inner type 23. |
| [Rfc9146ConnectionIdApiBounds.test](protocol/dtls/Rfc9146ConnectionIdApiBounds.test) | Baseline | Regression | 0 | 1 | 0 | Legacy API refuses modern operations and stops at the record limit. |
| [Rfc9146ConnectionIdCertificate.test](protocol/dtls/Rfc9146ConnectionIdCertificate.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | In the server certificate with connection IDs profile, observed epoch-one application sends carry outer type 25, an eight-byte CID and inner type 23. |
| [Rfc9146ConnectionIdClose.test](protocol/dtls/Rfc9146ConnectionIdClose.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the configured CID-enabled DTLS 1.2 association, client-initiated closure sends close_notify in a packet with a CID header and the server reports closure. |
| [Rfc9146ConnectionIdEmptyClient.test](protocol/dtls/Rfc9146ConnectionIdEmptyClient.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the tested DTLS 1.2 PSK exchange with the client configured to decline an inbound CID, the required client-to-server application record uses a CID header and the required server-to-client application record uses the legacy nonzero-epoch header. |
| [Rfc9146ConnectionIdEmptyServer.test](protocol/dtls/Rfc9146ConnectionIdEmptyServer.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the tested DTLS 1.2 exchange with inbound CID disabled at the server, the observed client application send uses a legacy record header and the observed server application send uses a CID record header. |
| [Rfc9146ConnectionIdExhaustion.test](protocol/dtls/Rfc9146ConnectionIdExhaustion.test) | Baseline | Regression | 0 | 1 | 0 | CID exhaustion leaves admission state reusable. |
| [Rfc9146ConnectionIdFatal.test](protocol/dtls/Rfc9146ConnectionIdFatal.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the established CID-enabled DTLS 1.2 case exercised, the server's outbound packet containing the modeled fatal alert also contains an epoch-one CID record header. |
| [Rfc9146ConnectionIdInnerLimit.test](protocol/dtls/Rfc9146ConnectionIdInnerLimit.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the configured DTLS 1.2 CID case, the 16384-byte inner plaintext limit leaves 16383 application bytes when the inner content type is the only overhead inside that plaintext. |
| [Rfc9146ConnectionIdInnerType.test](protocol/dtls/Rfc9146ConnectionIdInnerType.test) | Baseline | Regression | 0 | 1 | 0 | Unsupported inner type 26 is dropped. |
| [Rfc9146ConnectionIdLifecycle.test](protocol/dtls/Rfc9146ConnectionIdLifecycle.test) | Baseline | Regression | 0 | 1 | 0 | New server openings after stop and crash use distinct identifiers. |
| [Rfc9146ConnectionIdMissing.test](protocol/dtls/Rfc9146ConnectionIdMissing.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the tested DTLS 1.2 PSK association, the server discards a legacy application record received when it expects a nonzero CID. |
| [Rfc9146ConnectionIdPeerLength.test](protocol/dtls/Rfc9146ConnectionIdPeerLength.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | Client Finished uses the peer-selected three-byte ID. |
| [Rfc9146ConnectionIdRenegotiation.test](protocol/dtls/Rfc9146ConnectionIdRenegotiation.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The DTLS 1.2 server sends warning no_renegotiation when it receives the post-handshake ClientHello in this CID scenario. |
| [Rfc9146ConnectionIdResumption.test](protocol/dtls/Rfc9146ConnectionIdResumption.test) | Baseline | Regression | 0 | 1 | 0 | Resumption replaces identifiers in both directions. |
| [Rfc9146ConnectionIdTags.test](protocol/dtls/Rfc9146ConnectionIdTags.test) | Baseline | Regression | 0 | 1 | 0 | Creation-time metadata moves with the protected payload. |
| [Rfc9146ConnectionIdUnknown.test](protocol/dtls/Rfc9146ConnectionIdUnknown.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In this established DTLS 1.2 exchange, the receiver discards the application record with the altered CID and delivers the following valid record. |
| [Rfc9146ConnectionIdWrongVersion.test](protocol/dtls/Rfc9146ConnectionIdWrongVersion.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | In the mixed-version PSK run, replacing the CID in the first DTLS 1.2 application record with the captured DTLS 1.3 CID results in a server drop signal and no delivery of that marker. Later markers from both clients are delivered on distinct handles. |
| [Rfc9146Migration.test](protocol/dtls/Rfc9146Migration.test) | Baseline | Regression | 0 | 1 | 0 | Port translation changes the return destination only after validation. |
| [Rfc9146MigrationCompeting.test](protocol/dtls/Rfc9146MigrationCompeting.test) | Baseline | Regression | 0 | 1 | 0 | The first candidate retains priority over a competing source. |
| [Rfc9146MigrationFreshResponse.test](protocol/dtls/Rfc9146MigrationFreshResponse.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the tested DTLS 1.2 CID port migration, the server does not report a peer update during the observation window for the delayed first heartbeat reply. |
| [Rfc9146MigrationIpv6.test](protocol/dtls/Rfc9146MigrationIpv6.test) | Baseline | Regression | 0 | 1 | 0 | The existing handle migrates to 2001:db8:2::1 after rejecting an invalid address. |
| [Rfc9146MigrationNoPermission.test](protocol/dtls/Rfc9146MigrationNoPermission.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the tested DTLS 1.2 exchange, the server must pass the valid CID application record from the changed UDP source port to its application even when the record does not trigger a peer address update. |
| [Rfc9146MigrationOldRecord.test](protocol/dtls/Rfc9146MigrationOldRecord.test) | Baseline | Regression | 0 | 1 | 0 | Late data cannot move traffic back to the old path. |
| [Rfc9146MigrationRebind.test](protocol/dtls/Rfc9146MigrationRebind.test) | Baseline | Regression | 0 | 1 | 0 | Rebinding preserves pending sends and ignores stale socket closure. |
| [Rfc9146MigrationRebindTimeout.test](protocol/dtls/Rfc9146MigrationRebindTimeout.test) | Baseline | Regression | 0 | 1 | 0 | A rebind with all replies dropped leaves a failed handle. |
| [Rfc9146MigrationRouted.test](protocol/dtls/Rfc9146MigrationRouted.test) | Baseline | Regression | 0 | 1 | 0 | The existing handle migrates to 10.0.2.1 after rejecting an invalid address. |
| [Rfc9147AckQueuedReceive.test](protocol/dtls/Rfc9147AckQueuedReceive.test) | Baseline | Regression | 0 | 1 | 0 | Queued ACK output permits recovery during certificate retransmission. |
| [Rfc9147AggregateReassembly.test](protocol/dtls/Rfc9147AggregateReassembly.test) | Baseline | Regression | 0 | 1 | 0 | Two incomplete hellos reserve independent reassembly space. |
| [Rfc9147AlertDisposition.test](protocol/dtls/Rfc9147AlertDisposition.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The receiving DTLS 1.3 client treats handshake_failure as fatal despite the legacy warning level and rejects the next local application send on that association. |
| [Rfc9147AlgorithmFragmentation.test](protocol/dtls/Rfc9147AlgorithmFragmentation.test) | gpt-6.2-sol | Mixed | 2 | 1 | 0 | Each server Finished carries verify_data of the length selected by the observed suite hash. |
| [Rfc9147AlgorithmProfileCosts.test](protocol/dtls/Rfc9147AlgorithmProfileCosts.test) | Baseline | Regression | 0 | 1 | 0 | AES-256 profile costs serialize each direction independently. |
| [Rfc9147AlgorithmProfiles.test](protocol/dtls/Rfc9147AlgorithmProfiles.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | Each server Finished carries verify_data of the length selected by the observed suite hash. |
| [Rfc9147AlgorithmRetrySelection.test](protocol/dtls/Rfc9147AlgorithmRetrySelection.test) | Baseline | Regression | 0 | 1 | 0 | Changing a retry offer from selected 0x1301 to 0x1303 prevents opening. |
| [Rfc9147AlgorithmUpdateCosts.test](protocol/dtls/Rfc9147AlgorithmUpdateCosts.test) | Baseline | Regression | 0 | 1 | 0 | Renumbered profile key update copies receive acknowledgements without repeated service. |
| [Rfc9147AmplificationIsolation.test](protocol/dtls/Rfc9147AmplificationIsolation.test) | Baseline | Regression | 0 | 1 | 0 | A starved peer does not block the padded offer. |
| [Rfc9147AmplificationLimit.test](protocol/dtls/Rfc9147AmplificationLimit.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the cookie-disabled certificate case, cumulative observed server DTLS output stays at or below three times the initial ClientHello packet length over the two-second observation window. |
| [Rfc9147ApplicationDatagrams.test](protocol/dtls/Rfc9147ApplicationDatagrams.test) | Baseline | Regression | 0 | 1 | 0 | Application loss and invalid sends preserve subsequent delivery. |
| [Rfc9147ApplicationReordering.test](protocol/dtls/Rfc9147ApplicationReordering.test) | Baseline | Regression | 0 | 1 | 0 | Application delivery follows arrival order. |
| [Rfc9147AssociationIsolation.test](protocol/dtls/Rfc9147AssociationIsolation.test) | Baseline | Regression | 0 | 1 | 0 | Concurrent clients receive distinct associations. |
| [Rfc9147AssociationLimit.test](protocol/dtls/Rfc9147AssociationLimit.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The DTLS 1.3 server with a one-association limit keeps the first connection usable after the second client reports an error. |
| [Rfc9147ClientAuthentication.test](protocol/dtls/Rfc9147ClientAuthentication.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In this initial certificate-profile handshake, the client transmits Certificate and then CertificateVerify after the server transmits CertificateRequest. |
| [Rfc9147ClientHello.test](protocol/dtls/Rfc9147ClientHello.test) | Baseline | Regression | 0 | 1 | 0 | The first offer carries the configured framing and timing. |
| [Rfc9147ClientHelloCompression.test](protocol/dtls/Rfc9147ClientHelloCompression.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The server emits illegal_parameter for a DTLS 1.3 ClientHello whose legacy compression vector contains only method 1. |
| [Rfc9147Close.test](protocol/dtls/Rfc9147Close.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | An established client emits close_notify and reports local closure when the link tap is configured to drop its first alert. |
| [Rfc9147CloseBoundary.test](protocol/dtls/Rfc9147CloseBoundary.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Neither delayed copy adds an application delivery after the receiver reports closure in this run. |
| [Rfc9147CloseDeadline.test](protocol/dtls/Rfc9147CloseDeadline.test) | Baseline | Regression | 0 | 1 | 0 | Delayed close service expires once. |
| [Rfc9147CloseDelivered.test](protocol/dtls/Rfc9147CloseDelivered.test) | Baseline | Regression | 0 | 1 | 0 | Close notification ends remote sends. |
| [Rfc9147CoalescedAmplification.test](protocol/dtls/Rfc9147CoalescedAmplification.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | With cookies disabled, cumulative server DTLS output stays at or below three times the bytes of the single datagram carrying two identical ClientHello records in this certificate-handshake case. |
| [Rfc9147ConnectionId.test](protocol/dtls/Rfc9147ConnectionId.test) | Baseline | Regression | 0 | 1 | 0 | Five CID configurations enforce directional capacity. |
| [Rfc9147ConnectionIdEarlyBudget.test](protocol/dtls/Rfc9147ConnectionIdEarlyBudget.test) | Baseline | Regression | 0 | 1 | 0 | Changing early header capacity cancels queued output. |
| [Rfc9147ConnectionIdEarlyData.test](protocol/dtls/Rfc9147ConnectionIdEarlyData.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | After resumption each of two ordinary application records carries the receive CID advertised by its destination. |
| [Rfc9147ConnectionIdInvalid.test](protocol/dtls/Rfc9147ConnectionIdInvalid.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | For four modeled CID faults, the server drops the altered application records and subsequently delivers application records with their original CIDs carrying the same sequence-number fields across the two client associations. |
| [Rfc9147ConnectionIdLifecycle.test](protocol/dtls/Rfc9147ConnectionIdLifecycle.test) | Baseline | Regression | 0 | 1 | 0 | Server restart replaces both tickets and identifiers. |
| [Rfc9147ConnectionIdMalformedOffer.test](protocol/dtls/Rfc9147ConnectionIdMalformedOffer.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The server emits decode_error (50) for the tested ClientHello with a truncated connection_id vector. |
| [Rfc9147ConnectionIdReuse.test](protocol/dtls/Rfc9147ConnectionIdReuse.test) | Baseline | Regression | 0 | 1 | 0 | An old Finished copy is dropped after tuple reuse. |
| [Rfc9147ConnectionIdUnsolicited.test](protocol/dtls/Rfc9147ConnectionIdUnsolicited.test) | Baseline | Regression | 0 | 1 | 0 | An unsolicited CID selection prevents setup. |
| [Rfc9147ConnectionIdUpdate.test](protocol/dtls/Rfc9147ConnectionIdUpdate.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the scripted CID exchange, the client uses the advertised immediate CID on its next application record. |
| [Rfc9147ConnectionIdUpdateConflict.test](protocol/dtls/Rfc9147ConnectionIdUpdateConflict.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The application record following a one-ID cid_immediate update carries the supplied ID. |
| [Rfc9147ConnectionIdUpdateExcessive.test](protocol/dtls/Rfc9147ConnectionIdUpdateExcessive.test) | Baseline | Regression | 0 | 1 | 0 | Repeated distinct requests exhaust the CID request allowance. |
| [Rfc9147ConnectionIdUpdateFragments.test](protocol/dtls/Rfc9147ConnectionIdUpdateFragments.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | At a configured 48-byte UDP payload limit, a fragmented NewConnectionId update can complete when the tap drops the second matching sender packet. |
| [Rfc9147ConnectionIdUpdateInputCost.test](protocol/dtls/Rfc9147ConnectionIdUpdateInputCost.test) | Baseline | Regression | 0 | 1 | 0 | Renumbered CID update copies receive acknowledgements without repeated service. |
| [Rfc9147ConnectionIdUpdateInvalidUsage.test](protocol/dtls/Rfc9147ConnectionIdUpdateInvalidUsage.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | After receiving a NewConnectionId with usage 2 with an eight-byte CID, the client emits a fatal illegal_parameter alert. |
| [Rfc9147ConnectionIdUpdateLateFulfillment.test](protocol/dtls/Rfc9147ConnectionIdUpdateLateFulfillment.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | An ACK for the first RequestConnectionId does not permit a second request while fulfillment is outstanding. |
| [Rfc9147ConnectionIdUpdateMalformedVector.test](protocol/dtls/Rfc9147ConnectionIdUpdateMalformedVector.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | After receiving a NewConnectionId with a length of 200 for a CID with only eight bytes available, the client emits a fatal decode_error alert. |
| [Rfc9147ConnectionIdUpdateOverlap.test](protocol/dtls/Rfc9147ConnectionIdUpdateOverlap.test) | Baseline | Regression | 0 | 1 | 0 | Overlapping updates survive ticket delay and ACK loss. |
| [Rfc9147ConnectionIdUpdateRequestTimeout.test](protocol/dtls/Rfc9147ConnectionIdUpdateRequestTimeout.test) | Baseline | Regression | 0 | 1 | 0 | Losing CID requests causes a nonfatal timeout. |
| [Rfc9147ConnectionIdUpdateTimeout.test](protocol/dtls/Rfc9147ConnectionIdUpdateTimeout.test) | Baseline | Regression | 0 | 1 | 0 | Missing replacement ACKs terminate further CID operations. |
| [Rfc9147ConnectionIdUpdateUnfulfilled.test](protocol/dtls/Rfc9147ConnectionIdUpdateUnfulfilled.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | An ACK for the first RequestConnectionId does not permit a second request while fulfillment is outstanding. |
| [Rfc9147ConnectionIdUpdateUnnegotiated.test](protocol/dtls/Rfc9147ConnectionIdUpdateUnnegotiated.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The client emits unexpected_message for the modeled RequestConnectionId received with CIDs disabled. |
| [Rfc9147ConnectionIdUpdateZeroResponse.test](protocol/dtls/Rfc9147ConnectionIdUpdateZeroResponse.test) | Baseline | Regression | 0 | 1 | 0 | Empty replacement vectors cannot activate a spare. |
| [Rfc9147CookieExpired.test](protocol/dtls/Rfc9147CookieExpired.test) | gpt-6.2-sol | Mixed | 2 | 1 | 0 | The client returns the complete cookie from HelloRetryRequest in its next ClientHello. |
| [Rfc9147CookieKeyShareRetry.test](protocol/dtls/Rfc9147CookieKeyShareRetry.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the configured empty-initial-share exchange, after the server sends a hello carrying cookie and key_share, the next client hello carries both extensions and has an empty legacy_cookie. |
| [Rfc9147CookieMissing.test](protocol/dtls/Rfc9147CookieMissing.test) | Baseline | Regression | 0 | 1 | 0 | Removing the retry cookie prevents opening. |
| [Rfc9147CookieRetry.test](protocol/dtls/Rfc9147CookieRetry.test) | Baseline | Regression | 0 | 1 | 0 | A cookie exchange defers acceptance. |
| [Rfc9147CookieWrongRandom.test](protocol/dtls/Rfc9147CookieWrongRandom.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the configured exchange, the server rejects the second ClientHello after one bit of its random field is flipped. |
| [Rfc9147CookieWrongSource.test](protocol/dtls/Rfc9147CookieWrongSource.test) | Baseline | Regression | 0 | 1 | 0 | Retry with source port 4499 fails. |
| [Rfc9147DeadlineBeforeHandoff.test](protocol/dtls/Rfc9147DeadlineBeforeHandoff.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The DTLS 1.3 client times out before its delayed first send. No client lower send or handshake retry signal appears in the monitored interval. |
| [Rfc9147DuplicatePlaintextCost.test](protocol/dtls/Rfc9147DuplicatePlaintextCost.test) | Baseline | Regression | 0 | 1 | 0 | Plaintext duplicates avoid repeated processing. |
| [Rfc9147EarlyData.test](protocol/dtls/Rfc9147EarlyData.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the tested resumption, the first client application record has epoch bits 1 and the server delivers the early marker once with duplication configured. |
| [Rfc9147EarlyDataBeforeHello.test](protocol/dtls/Rfc9147EarlyDataBeforeHello.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The client reports early admission but the server shows no early marker for the record before the next ClientHello at server input. |
| [Rfc9147EarlyDataChangedSuite.test](protocol/dtls/Rfc9147EarlyDataChangedSuite.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | For the issued 0x1301 ticket, selecting 0x1303 on resumption excludes early_data from EncryptedExtensions. No early marker reaches the server driver by the delivery checkpoint. |
| [Rfc9147EarlyDataExpired.test](protocol/dtls/Rfc9147EarlyDataExpired.test) | Baseline | Regression | 0 | 1 | 0 | Expiry prevents resumption and early delivery. |
| [Rfc9147EarlyDataFailedAttempt.test](protocol/dtls/Rfc9147EarlyDataFailedAttempt.test) | Baseline | Regression | 0 | 1 | 0 | Reusing the first ticket after an aborted attempt prevents repeated early delivery. |
| [Rfc9147EarlyDataHrr.test](protocol/dtls/Rfc9147EarlyDataHrr.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | After a HelloRetryRequest the second ClientHello echoes the cookie and omits the original early_data indication. |
| [Rfc9147EarlyDataLate.test](protocol/dtls/Rfc9147EarlyDataLate.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The client reports early admission but the server shows no early marker for the record after Finished and ordinary delivery. |
| [Rfc9147EarlyDataLoss.test](protocol/dtls/Rfc9147EarlyDataLoss.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The client reports early admission but the server shows no early marker for the record with a drop at the tap. |
| [Rfc9147EarlyDataNoAllowance.test](protocol/dtls/Rfc9147EarlyDataNoAllowance.test) | Baseline | Regression | 0 | 1 | 0 | Zero allowance suppresses early output delivery. |
| [Rfc9147EarlyDataPeerLimit.test](protocol/dtls/Rfc9147EarlyDataPeerLimit.test) | Baseline | Regression | 0 | 1 | 0 | An oversized early record affects only its connection. |
| [Rfc9147EarlyDataQueuedBoundary.test](protocol/dtls/Rfc9147EarlyDataQueuedBoundary.test) | Baseline | Regression | 0 | 1 | 0 | Early sending ends before queued output handoff. |
| [Rfc9147EarlyDataReplay.test](protocol/dtls/Rfc9147EarlyDataReplay.test) | Baseline | Regression | 0 | 1 | 0 | Reusing the first ticket after an successful attempt prevents repeated early delivery. |
| [Rfc9147EarlyPeerFinished.test](protocol/dtls/Rfc9147EarlyPeerFinished.test) | Baseline | Regression | 0 | 1 | 0 | An injected peer Finished cannot establish before local handoff. |
| [Rfc9147EmptyCookieExtension.test](protocol/dtls/Rfc9147EmptyCookieExtension.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | A present Cookie vector of length zero is malformed and the tested server rejects that retry before reporting acceptance or establishment. |
| [Rfc9147EpochAliasFinalAck.test](protocol/dtls/Rfc9147EpochAliasFinalAck.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In this exchange, no further client Finished is sent during the five seconds after receipt of a protected ACK naming an epoch-2 record. |
| [Rfc9147EstablishmentReassemblyRelease.test](protocol/dtls/Rfc9147EstablishmentReassemblyRelease.test) | Baseline | Regression | 0 | 1 | 0 | Establishment releases incomplete future messages. |
| [Rfc9147FatalDuringClose.test](protocol/dtls/Rfc9147FatalDuringClose.test) | Baseline | Regression | 0 | 1 | 0 | An incoming failure cancels a queued close. |
| [Rfc9147FinalAckLoss.test](protocol/dtls/Rfc9147FinalAckLoss.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the configured final-ACK loss run, the client sends another Finished with a different record sequence number, followed by a server ACK. |
| [Rfc9147FinalAckRetention.test](protocol/dtls/Rfc9147FinalAckRetention.test) | Baseline | Regression | 0 | 1 | 0 | Late Finished copies straddle response retention. |
| [Rfc9147FinishedLength.test](protocol/dtls/Rfc9147FinishedLength.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In this simulated handshake, the server sends decode_error after receiving the client Finished replaced with a 31-byte body. |
| [Rfc9147FinishedUpdateOverlap.test](protocol/dtls/Rfc9147FinishedUpdateOverlap.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | When the first client Finished is lost, the next client Finished uses the original epoch bits and the server emits no ACK for the observed early KeyUpdate number before establishing. |
| [Rfc9147FirstArrivalDeadline.test](protocol/dtls/Rfc9147FirstArrivalDeadline.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A ClientHello arriving one nanosecond before the first peer deadline waits until the deadline for the server response. A ClientHello arriving one nanosecond after gets an immediate response. |
| [Rfc9147ForbiddenRetryPsk.test](protocol/dtls/Rfc9147ForbiddenRetryPsk.test) | gpt-6.2-sol | Supported | 2 | 0 | 0 | The client sends fatal illegal_parameter (47) for an offered pre_shared_key misplaced in HelloRetryRequest. |
| [Rfc9147FragmentConflict.test](protocol/dtls/Rfc9147FragmentConflict.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In this simulated Certificate-fragment case, the client responds to a conflicting overlap with illegal_parameter and reports a handshake error, matching the receiver recommendation. |
| [Rfc9147FragmentInconsistentLength.test](protocol/dtls/Rfc9147FragmentInconsistentLength.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the tested certificate handshake, the client reports an error without establishing when a noninitial Certificate fragment advertises a total one byte larger than the first observed Certificate header. |
| [Rfc9147FragmentOutOfRange.test](protocol/dtls/Rfc9147FragmentOutOfRange.test) | Baseline | Regression | 0 | 1 | 0 | An offset at the message end permits later recovery. |
| [Rfc9147FragmentReassembly.test](protocol/dtls/Rfc9147FragmentReassembly.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The certificate-profile handshake establishes at both endpoints when the first server Certificate header reports a partial fragment. |
| [Rfc9147FullDuplexCosts.test](protocol/dtls/Rfc9147FullDuplexCosts.test) | Baseline | Regression | 0 | 1 | 0 | Configured protection costs serialize each direction independently. |
| [Rfc9147HalfOpenFragmentConflict.test](protocol/dtls/Rfc9147HalfOpenFragmentConflict.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In this cookie-disabled same-quartet restart with conflicting ClientHello copies, the server’s original handle still delivers application data after an illegal_parameter alert. |
| [Rfc9147HalfOpenFragmentNumbers.test](protocol/dtls/Rfc9147HalfOpenFragmentNumbers.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | Server plaintext records inspected during the duplicate ClientHello fragment scenario use distinct sequence numbers. |
| [Rfc9147HalfOpenLimit.test](protocol/dtls/Rfc9147HalfOpenLimit.test) | Baseline | Regression | 0 | 1 | 0 | The half-open limit permits later reuse. |
| [Rfc9147Handshake.test](protocol/dtls/Rfc9147Handshake.test) | Baseline | Regression | 0 | 1 | 0 | PSK and certificate handshakes coexist. |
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
| [Rfc9147HeartbeatPermissions.test](protocol/dtls/Rfc9147HeartbeatPermissions.test) | Baseline | Regression | 0 | 1 | 0 | Directional permissions gate probe admission. |
| [Rfc9147HeartbeatQueuedExpiry.test](protocol/dtls/Rfc9147HeartbeatQueuedExpiry.test) | Baseline | Regression | 0 | 1 | 0 | A queued expired probe cannot send a stale retry. |
| [Rfc9147HeartbeatResumption.test](protocol/dtls/Rfc9147HeartbeatResumption.test) | Baseline | Regression | 0 | 1 | 0 | Probing remains usable after early-data resumption. |
| [Rfc9147HeartbeatTimeout.test](protocol/dtls/Rfc9147HeartbeatTimeout.test) | Baseline | Regression | 0 | 1 | 0 | Lost replies cause bounded retries without closing data service. |
| [Rfc9147HeartbeatUnsolicited.test](protocol/dtls/Rfc9147HeartbeatUnsolicited.test) | Baseline | Regression | 0 | 1 | 0 | An extra heartbeat reply has no second result. |
| [Rfc9147HeartbeatWrongResponse.test](protocol/dtls/Rfc9147HeartbeatWrongResponse.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | With the first heartbeat response payload changed in transit, the established client reports no probe result for 500 ms and succeeds after a second request and response. |
| [Rfc9147HeldFinished.test](protocol/dtls/Rfc9147HeldFinished.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the delayed client Finished case, the server does not deliver the early application marker through establishment and delivers it when a later copy arrives. |
| [Rfc9147IdenticalOverlap.test](protocol/dtls/Rfc9147IdenticalOverlap.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The certificate handshake completes with an identical copy of the first matching server Certificate fragment sent under a different record sequence number, and the client acknowledges the copy in this run. |
| [Rfc9147ImplicitLength.test](protocol/dtls/Rfc9147ImplicitLength.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The server accepts the omitted length form of the unified header for one application record and delivers all 32 bytes. |
| [Rfc9147InflatedClientHello.test](protocol/dtls/Rfc9147InflatedClientHello.test) | Baseline | Regression | 0 | 1 | 0 | An inflated hello body fails before admission. |
| [Rfc9147InnerPadding.test](protocol/dtls/Rfc9147InnerPadding.test) | Baseline | Regression | 0 | 1 | 0 | Inner padding limits preserve later record reuse. |
| [Rfc9147InputQueueLimit.test](protocol/dtls/Rfc9147InputQueueLimit.test) | Baseline | Regression | 0 | 1 | 0 | Input admission counts both active and excess bytes. |
| [Rfc9147InvalidRecord.test](protocol/dtls/Rfc9147InvalidRecord.test) | Baseline | Regression | 0 | 1 | 0 | An invalid epoch avoids input service. |
| [Rfc9147InvalidRecordTimer.test](protocol/dtls/Rfc9147InvalidRecordTimer.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | With the ClientHello traffic dropped, injecting the tested truncated epoch-0 record does not postpone the client retransmission beyond its expected window. |
| [Rfc9147Ipv6.test](protocol/dtls/Rfc9147Ipv6.test) | Baseline | Regression | 0 | 1 | 0 | IPv6 endpoints can exchange application data. |
| [Rfc9147KeyUpdate.test](protocol/dtls/Rfc9147KeyUpdate.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | Under the configured ACK-drop rule, the client repeats KeyUpdate with unchanged epoch bits before an observed server ACK and an application record with the next epoch's bit pattern. |
| [Rfc9147KeyUpdateAutomatic.test](protocol/dtls/Rfc9147KeyUpdateAutomatic.test) | Baseline | Regression | 0 | 1 | 0 | Automatic updates occur after setup. |
| [Rfc9147KeyUpdateBusy.test](protocol/dtls/Rfc9147KeyUpdateBusy.test) | Baseline | Regression | 0 | 1 | 0 | Busy update rejection preserves backoff. |
| [Rfc9147KeyUpdateEmptyFragment.test](protocol/dtls/Rfc9147KeyUpdateEmptyFragment.test) | Baseline | Regression | 0 | 1 | 0 | An empty update fragment waits for retransmission. |
| [Rfc9147KeyUpdateImpossibleLength.test](protocol/dtls/Rfc9147KeyUpdateImpossibleLength.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The server acknowledges the complete KeyUpdate retry with the matching epoch and record number. |
| [Rfc9147KeyUpdateImpossibleOffset.test](protocol/dtls/Rfc9147KeyUpdateImpossibleOffset.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The server acknowledges the complete KeyUpdate retry with the matching epoch and record number. |
| [Rfc9147KeyUpdateInputCost.test](protocol/dtls/Rfc9147KeyUpdateInputCost.test) | Baseline | Regression | 0 | 1 | 0 | Renumbered key update copies receive acknowledgements without repeated service. |
| [Rfc9147KeyUpdateInvalidFlag.test](protocol/dtls/Rfc9147KeyUpdateInvalidFlag.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The DTLS server sends an illegal_parameter alert after receiving a post-handshake KeyUpdate with request_update set to 2. |
| [Rfc9147KeyUpdateOldEpoch.test](protocol/dtls/Rfc9147KeyUpdateOldEpoch.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the tested single-update exchange, the server delivers one delayed pre-update application marker after emitting an ACK with an epoch-3 entry and before the client sends its first post-update marker. |
| [Rfc9147LargeFlight.test](protocol/dtls/Rfc9147LargeFlight.test) | Baseline | Regression | 0 | 1 | 0 | Large flights pause for a timed ACK. |
| [Rfc9147LargeRecordHandshake.test](protocol/dtls/Rfc9147LargeRecordHandshake.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | With a configured 20,000-byte server certificate and UDP payload limit, the first observed offset-zero server Certificate fragment reports 16,372 body bytes and a larger total message length. |
| [Rfc9147LaterResponseImplicitAck.test](protocol/dtls/Rfc9147LaterResponseImplicitAck.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The server ACKs the record carrying an out-of-order Finished fragment during the certificate client-authentication handshake. |
| [Rfc9147LegacyCookie.test](protocol/dtls/Rfc9147LegacyCookie.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The modeled DTLS 1.3 server emits illegal_parameter for the tested initial ClientHello with a one-byte legacy_cookie. |
| [Rfc9147MalformedCurrentHandshakeQueued.test](protocol/dtls/Rfc9147MalformedCurrentHandshakeQueued.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The server rejects a repeated application record number after delivering the first valid use once. |
| [Rfc9147MalformedCurrentHandshakeSync.test](protocol/dtls/Rfc9147MalformedCurrentHandshakeSync.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The server rejects a repeated application record number after delivering the first valid use once. |
| [Rfc9147MalformedInner.test](protocol/dtls/Rfc9147MalformedInner.test) | Baseline | Regression | 0 | 1 | 0 | Invalid inner type cannot consume a future number. |
| [Rfc9147MalformedRetainedHandshakeQueued.test](protocol/dtls/Rfc9147MalformedRetainedHandshakeQueued.test) | Baseline | Regression | 0 | 1 | 0 | Malformed retained handshake bytes permit recovery with queued service. |
| [Rfc9147MalformedRetainedHandshakeSync.test](protocol/dtls/Rfc9147MalformedRetainedHandshakeSync.test) | Baseline | Regression | 0 | 1 | 0 | Malformed retained handshake bytes permit recovery with zero-delay service. |
| [Rfc9147MalformedRetryShare.test](protocol/dtls/Rfc9147MalformedRetryShare.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The client emits decode_error for the tested HelloRetryRequest with a key_share length of one byte. |
| [Rfc9147Migration.test](protocol/dtls/Rfc9147Migration.test) | Baseline | Regression | 0 | 1 | 0 | Port translation changes the return destination only after validation. |
| [Rfc9147MigrationCompeting.test](protocol/dtls/Rfc9147MigrationCompeting.test) | Baseline | Regression | 0 | 1 | 0 | The first candidate retains priority over a competing source. |
| [Rfc9147MigrationFreshResponse.test](protocol/dtls/Rfc9147MigrationFreshResponse.test) | Baseline | Regression | 0 | 1 | 0 | An overtaken heartbeat response cannot immediately confirm migration. |
| [Rfc9147MigrationIpv6.test](protocol/dtls/Rfc9147MigrationIpv6.test) | Baseline | Regression | 0 | 1 | 0 | The existing handle migrates to 2001:db8:2::1 after rejecting an invalid address. |
| [Rfc9147MigrationKeyUpdate.test](protocol/dtls/Rfc9147MigrationKeyUpdate.test) | Baseline | Regression | 0 | 1 | 0 | An update and port move coexist under ACK loss. |
| [Rfc9147MigrationMalformedRecord.test](protocol/dtls/Rfc9147MigrationMalformedRecord.test) | Baseline | Regression | 0 | 1 | 0 | Malformed translated input cannot establish a path. |
| [Rfc9147MigrationMultihomed.test](protocol/dtls/Rfc9147MigrationMultihomed.test) | Baseline | Regression | 0 | 1 | 0 | Migration moves traffic to the second local interface. |
| [Rfc9147MigrationNoPermission.test](protocol/dtls/Rfc9147MigrationNoPermission.test) | Baseline | Regression | 0 | 1 | 0 | A denied path cannot consume a record number. |
| [Rfc9147MigrationOccupiedPort.test](protocol/dtls/Rfc9147MigrationOccupiedPort.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Rebinding the established client to its driver port 14434 ends the run with a UDP bind conflict on host1. |
| [Rfc9147MigrationOldRecord.test](protocol/dtls/Rfc9147MigrationOldRecord.test) | Baseline | Regression | 0 | 1 | 0 | Late data cannot move traffic back to the old path. |
| [Rfc9147MigrationRebind.test](protocol/dtls/Rfc9147MigrationRebind.test) | Baseline | Regression | 0 | 1 | 0 | Rebinding preserves pending sends and ignores stale socket closure. |
| [Rfc9147MigrationRebindMultiple.test](protocol/dtls/Rfc9147MigrationRebindMultiple.test) | Baseline | Regression | 0 | 1 | 0 | A shared client socket rejects rebinding. |
| [Rfc9147MigrationRebindProbe.test](protocol/dtls/Rfc9147MigrationRebindProbe.test) | Baseline | Regression | 0 | 1 | 0 | Rebinding replaces a pending probe. |
| [Rfc9147MigrationRebindTimeout.test](protocol/dtls/Rfc9147MigrationRebindTimeout.test) | Baseline | Regression | 0 | 1 | 0 | A rebind with all replies dropped leaves a failed handle. |
| [Rfc9147MigrationRouted.test](protocol/dtls/Rfc9147MigrationRouted.test) | Baseline | Regression | 0 | 1 | 0 | The existing handle migrates to 10.0.2.1 after rejecting an invalid address. |
| [Rfc9147MigrationTimeout.test](protocol/dtls/Rfc9147MigrationTimeout.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The drivers can exchange application data in both directions after a port-change probe times out, with no server path-change callback in the run. |
| [Rfc9147MigrationUnidirectional.test](protocol/dtls/Rfc9147MigrationUnidirectional.test) | Baseline | Regression | 0 | 1 | 0 | Port translation changes the return destination only after validation. |
| [Rfc9147MinimumBudgetHandshake.test](protocol/dtls/Rfc9147MinimumBudgetHandshake.test) | Baseline | Regression | 0 | 1 | 0 | A 40-byte UDP budget supports a fragmented handshake. |
| [Rfc9147MissingCertificateExtensions.test](protocol/dtls/Rfc9147MissingCertificateExtensions.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the certificate-profile case, the server sends missing_extension (109) after receiving the first ClientHello with signature_algorithms removed. At the final check the server driver has observed neither acceptance nor establishment. |
| [Rfc9147MissingKeyShareExtension.test](protocol/dtls/Rfc9147MissingKeyShareExtension.test) | Baseline | Regression | 0 | 1 | 0 | Removing extension 51 prevents acceptance. |
| [Rfc9147ModeledCorruption.test](protocol/dtls/Rfc9147ModeledCorruption.test) | Baseline | Regression | 0 | 1 | 0 | Marked bit error prevents delivery. |
| [Rfc9147Multihomed.test](protocol/dtls/Rfc9147Multihomed.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | One DTLS server reports distinct association handles for two opens from the same client address and port to different server addresses on port 4433. |
| [Rfc9147NegotiationFailure.test](protocol/dtls/Rfc9147NegotiationFailure.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The PSK-only server rejects wrong-peer with fatal handshake_failure (40). The matching inet identity allows both peers to establish. |
| [Rfc9147ObsoletePlainAlert.test](protocol/dtls/Rfc9147ObsoletePlainAlert.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The established DTLS server remains able to deliver application data after one epoch-zero plaintext fatal alert on the same UDP tuple, consistent with the earlier-epoch discard recommendation. |
| [Rfc9147PackedClientHello.test](protocol/dtls/Rfc9147PackedClientHello.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The server accepts the tested initial ClientHello with two contiguous fragments in one plaintext record and the handshake reaches establishment. |
| [Rfc9147PackedClientHelloConflict.test](protocol/dtls/Rfc9147PackedClientHelloConflict.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The server emits illegal_parameter for a ClientHello whose two fragments conflict at offset zero within the same plaintext record. |
| [Rfc9147PackedClientHelloMalformed.test](protocol/dtls/Rfc9147PackedClientHelloMalformed.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The server does not explicitly acknowledge the epoch-0 record containing a ClientHello fragment with a missing body during the three-second guard. |
| [Rfc9147PackedProtectedHandshake.test](protocol/dtls/Rfc9147PackedProtectedHandshake.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The modeled DTLS handshake establishes at both endpoints when the peer Finished envelope shares the protected EncryptedExtensions record and matching standalone Finished packets are dropped. |
| [Rfc9147PackedProtectedMalformed.test](protocol/dtls/Rfc9147PackedProtectedMalformed.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The client omits the tested protected record with a truncated trailing Finished from its ACKs during the 3 s observation window. |
| [Rfc9147PartialRetryImplicitAck.test](protocol/dtls/Rfc9147PartialRetryImplicitAck.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The server emits no handshake-retransmission signal during the 1.05 s after receiving the initial fragment of the retry ClientHello in this loss scenario. |
| [Rfc9147PathMtu.test](protocol/dtls/Rfc9147PathMtu.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | In DTLS 1.3 with CID, the client sends the seven IPv4 discovery probes with DF set and without endpoint fragmentation. |
| [Rfc9147PathMtuAuthPause.test](protocol/dtls/Rfc9147PathMtuAuthPause.test) | Baseline | Regression | 0 | 1 | 0 | Discovery pauses while client authentication completes. |
| [Rfc9147PathMtuBlackhole.test](protocol/dtls/Rfc9147PathMtuBlackhole.test) | Baseline | Regression | 0 | 1 | 0 | A silent MTU reduction suspends forward traffic until recovery. |
| [Rfc9147PathMtuIpv4Hint.test](protocol/dtls/Rfc9147PathMtuIpv4Hint.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | After an IPv4 Packet Too Big message, DTLS 1.3 probes the suggested size and waits for the matching response before raising the application budget. |
| [Rfc9147PathMtuIpv4HintOptions.test](protocol/dtls/Rfc9147PathMtuIpv4HintOptions.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The option-bearing IPv4 probe case leaves the forward application budget at 738 bytes at the Packet Too Big check and subsequently reaches 766 bytes. |
| [Rfc9147PathMtuIpv6.test](protocol/dtls/Rfc9147PathMtuIpv6.test) | Baseline | Regression | 0 | 1 | 0 | IPv6 discovery distinguishes the two path directions. |
| [Rfc9147PathMtuIsolation.test](protocol/dtls/Rfc9147PathMtuIsolation.test) | Baseline | Regression | 0 | 1 | 0 | Probe loss affects only the targeted association. |
| [Rfc9147PathMtuLateAck.test](protocol/dtls/Rfc9147PathMtuLateAck.test) | Baseline | Regression | 0 | 1 | 0 | A late ACK during resized response processing preserves authentication. |
| [Rfc9147PathMtuLifecycle.test](protocol/dtls/Rfc9147PathMtuLifecycle.test) | Baseline | Regression | 0 | 1 | 0 | Lifecycle changes cancel pending discovery. |
| [Rfc9147PathMtuMigration.test](protocol/dtls/Rfc9147PathMtuMigration.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Both DTLS 1.3 endpoints restart their application budgets at base after the IPv4 move and confirm a lower maximum on the original handles. |
| [Rfc9147PathMtuOrdinaryQuote.test](protocol/dtls/Rfc9147PathMtuOrdinaryQuote.test) | Baseline | Regression | 0 | 1 | 0 | An ordinary data quote leaves discovery unchanged. |
| [Rfc9147PathMtuRaise.test](protocol/dtls/Rfc9147PathMtuRaise.test) | Baseline | Regression | 0 | 1 | 0 | Raising the routed limit permits later growth. |
| [Rfc9147PathMtuRouted.test](protocol/dtls/Rfc9147PathMtuRouted.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The routed fixture with ICMP fragmentation-needed filtering reports a forward probe timeout and usable asymmetric DTLS datagram budgets. |
| [Rfc9147PathMtuSearchLoss.test](protocol/dtls/Rfc9147PathMtuSearchLoss.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the configured search, losing the larger probes exhausts the default three-attempt budget and leaves the previous datagram budget in effect at the timeout result. |
| [Rfc9147PathMtuShortQuote.test](protocol/dtls/Rfc9147PathMtuShortQuote.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | At the post-timeout check the DTLS 1.3 client has received short feedback and retains its earlier budget. |
| [Rfc9147PathMtuStaleQuote.test](protocol/dtls/Rfc9147PathMtuStaleQuote.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | At the post-timeout check the DTLS 1.3 client has received delayed feedback and retains its earlier budget. |
| [Rfc9147PathMtuUnsupported.test](protocol/dtls/Rfc9147PathMtuUnsupported.test) | Baseline | Regression | 0 | 1 | 0 | Unsupported discovery leaves only base capacity. |
| [Rfc9147PeerRequestActiveProtection.test](protocol/dtls/Rfc9147PeerRequestActiveProtection.test) | Baseline | Regression | 0 | 1 | 0 | A peer update interrupts pending output without repeated service. |
| [Rfc9147PeerRequestedUpdate.test](protocol/dtls/Rfc9147PeerRequestedUpdate.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In this overlap scenario, the observed client KeyUpdate response has a different handshake sequence and uses update_not_requested before the observed application-data send and marker delivery. |
| [Rfc9147PendingQueueLimit.test](protocol/dtls/Rfc9147PendingQueueLimit.test) | Baseline | Regression | 0 | 1 | 0 | Pending capacity rejects later sends even when empty. |
| [Rfc9147PlainAlertLocalIdentity.test](protocol/dtls/Rfc9147PlainAlertLocalIdentity.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the tested pre-ServerHello case, the client completes the handshake after receiving an epoch-zero fatal alert without a CID addressed to a different local IP with the same peer and UDP ports. |
| [Rfc9147PostHandshakeAuth.test](protocol/dtls/Rfc9147PostHandshakeAuth.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | Successive post-handshake requests use distinct contexts. |
| [Rfc9147PostHandshakeAuthAbsentCapability.test](protocol/dtls/Rfc9147PostHandshakeAuthAbsentCapability.test) | Baseline | Regression | 0 | 1 | 0 | Authentication is unavailable with missing peer capability. |
| [Rfc9147PostHandshakeAuthAckLoss.test](protocol/dtls/Rfc9147PostHandshakeAuthAckLoss.test) | Baseline | Regression | 0 | 1 | 0 | Acknowledgement loss does not multiply logical authentication work. |
| [Rfc9147PostHandshakeAuthClose.test](protocol/dtls/Rfc9147PostHandshakeAuthClose.test) | Baseline | Regression | 0 | 1 | 0 | Closing during a lost response ends the pending request. |
| [Rfc9147PostHandshakeAuthDeadline.test](protocol/dtls/Rfc9147PostHandshakeAuthDeadline.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | With client Certificate responses dropped, both the negative authentication result and the server error occur exactly two seconds after the request action. |
| [Rfc9147PostHandshakeAuthDisabledServer.test](protocol/dtls/Rfc9147PostHandshakeAuthDisabledServer.test) | Baseline | Regression | 0 | 1 | 0 | Authentication is unavailable with disabled server authentication. |
| [Rfc9147PostHandshakeAuthDuplicateContext.test](protocol/dtls/Rfc9147PostHandshakeAuthDuplicateContext.test) | Baseline | Regression | 0 | 1 | 0 | Reusing the first request context fails the second exchange. |
| [Rfc9147PostHandshakeAuthEmptyCertificate.test](protocol/dtls/Rfc9147PostHandshakeAuthEmptyCertificate.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | A client without a post-handshake certificate returns an empty certificate list and echoes the request context. |
| [Rfc9147PostHandshakeAuthEpochSix.test](protocol/dtls/Rfc9147PostHandshakeAuthEpochSix.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | In each direction the three KeyUpdate records receive matching ACKs in epochs 3, 4 and 5 before observed protected sends use the next epoch bits. The authentication exchange uses the bits for epoch 6. |
| [Rfc9147PostHandshakeAuthExternalPsk.test](protocol/dtls/Rfc9147PostHandshakeAuthExternalPsk.test) | Baseline | Regression | 0 | 1 | 0 | Authentication is unavailable with an external PSK. |
| [Rfc9147PostHandshakeAuthIsolation.test](protocol/dtls/Rfc9147PostHandshakeAuthIsolation.test) | Baseline | Regression | 0 | 1 | 0 | Authentication does not stall the second handle. |
| [Rfc9147PostHandshakeAuthMigration.test](protocol/dtls/Rfc9147PostHandshakeAuthMigration.test) | Baseline | Regression | 0 | 1 | 0 | Path validation waits for authentication. |
| [Rfc9147PostHandshakeAuthMutualSnapshot.test](protocol/dtls/Rfc9147PostHandshakeAuthMutualSnapshot.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | Before requesting fresh authentication on a new resumed handle, the server sees the original authenticated identity sensor-42 and no post-handshake result. |
| [Rfc9147PostHandshakeAuthOrdering.test](protocol/dtls/Rfc9147PostHandshakeAuthOrdering.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the configured fragmented post-handshake authentication exchange, the first handshake header exposed at each client DTLS handoff from the first observed Certificate through the first Finished belongs to the authentication response types. The recorded Certificate, CertificateVerify and Finished message sequences are consecutive. |
| [Rfc9147PostHandshakeAuthOverlap.test](protocol/dtls/Rfc9147PostHandshakeAuthOverlap.test) | Baseline | Regression | 0 | 1 | 0 | Authentication survives overlapping lost exchanges. |
| [Rfc9147PostHandshakeAuthProbePause.test](protocol/dtls/Rfc9147PostHandshakeAuthProbePause.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | In the configured lost-response run, the server reports successful authentication with no observed HeartbeatRequest or driver error in the checked interval, then reports probe success. |
| [Rfc9147PostHandshakeAuthPskTicket.test](protocol/dtls/Rfc9147PostHandshakeAuthPskTicket.test) | Baseline | Regression | 0 | 1 | 0 | A PSK ticket permits later authentication. |
| [Rfc9147PostHandshakeAuthRequestBudget.test](protocol/dtls/Rfc9147PostHandshakeAuthRequestBudget.test) | Baseline | Regression | 0 | 1 | 0 | Tight retention capacity refuses new control exchanges. |
| [Rfc9147PostHandshakeAuthResponseBudget.test](protocol/dtls/Rfc9147PostHandshakeAuthResponseBudget.test) | Baseline | Regression | 0 | 1 | 0 | Insufficient response capacity fails mandatory authentication. |
| [Rfc9147PostHandshakeAuthTicketSnapshot.test](protocol/dtls/Rfc9147PostHandshakeAuthTicketSnapshot.test) | Baseline | Regression | 0 | 1 | 0 | Later authentication cannot rewrite an earlier ticket snapshot. |
| [Rfc9147PostHandshakeAuthWrongContext.test](protocol/dtls/Rfc9147PostHandshakeAuthWrongContext.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The client echoes the nonempty post-handshake CertificateRequest context in its Certificate before the tap edits the response. |
| [Rfc9147PostHandshakeAuthWrongIdentity.test](protocol/dtls/Rfc9147PostHandshakeAuthWrongIdentity.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The client echoes the nonempty post-handshake CertificateRequest context in its Certificate before the tap edits the response. |
| [Rfc9147PrevalidationProcessingExpiry.test](protocol/dtls/Rfc9147PrevalidationProcessingExpiry.test) | Baseline | Regression | 0 | 1 | 0 | An expired partial offer frees input service. |
| [Rfc9147ProcessingQueueLimit.test](protocol/dtls/Rfc9147ProcessingQueueLimit.test) | Baseline | Regression | 0 | 1 | 0 | Output refusal preserves record numbering. |
| [Rfc9147ProtectedAlertBeforeHello.test](protocol/dtls/Rfc9147ProtectedAlertBeforeHello.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The opening client discards the represented epoch-2 fatal alert received before ServerHello and subsequently establishes the association. |
| [Rfc9147ProtectedBeforeHello.test](protocol/dtls/Rfc9147ProtectedBeforeHello.test) | Baseline | Regression | 0 | 1 | 0 | Protected extensions arriving before ServerHello delay feedback. |
| [Rfc9147ProtectionBeforeRetry.test](protocol/dtls/Rfc9147ProtectionBeforeRetry.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the delayed-output case, the client emits a Finished retry one sampled timeout after the observed Finished handoff. |
| [Rfc9147PskHandshake.test](protocol/dtls/Rfc9147PskHandshake.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The PSK scenario sends ServerHello in epoch zero and both Finished messages with epoch bits 2. The server receives the client Finished before delivering the application packet submitted during setup. |
| [Rfc9147PskResumption.test](protocol/dtls/Rfc9147PskResumption.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the configured PSK scenario, both peers report resumption after two NewSessionTicket sends with different header sequence values, and the server receives the application marker. |
| [Rfc9147QueuedApplication.test](protocol/dtls/Rfc9147QueuedApplication.test) | Baseline | Regression | 0 | 1 | 0 | An early ordinary send waits for establishment. |
| [Rfc9147QueuedEpochTransition.test](protocol/dtls/Rfc9147QueuedEpochTransition.test) | Baseline | Regression | 0 | 1 | 0 | Queued input follows the pending epoch transition. |
| [Rfc9147QueuedFlightBudget.test](protocol/dtls/Rfc9147QueuedFlightBudget.test) | Baseline | Regression | 0 | 1 | 0 | ACK arrival replenishes the queued flight budget. |
| [Rfc9147QueuedRetryDeadline.test](protocol/dtls/Rfc9147QueuedRetryDeadline.test) | Baseline | Regression | 0 | 1 | 0 | Queued retry service cannot extend the initial deadline. |
| [Rfc9147ReassemblyLimit.test](protocol/dtls/Rfc9147ReassemblyLimit.test) | Baseline | Regression | 0 | 1 | 0 | A 4000-byte certificate exceeds the 1000-byte limit. |
| [Rfc9147RecordOverhead.test](protocol/dtls/Rfc9147RecordOverhead.test) | Baseline | Regression | 0 | 1 | 0 | Output cost spaces successive 32-byte payloads. |
| [Rfc9147RecordParsing.test](protocol/dtls/Rfc9147RecordParsing.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The server accepts the two complete plaintext ACK records before the invalid trailing byte in the tested datagram and accepts a plaintext ACK in the next datagram. |
| [Rfc9147RecordSizeLimits.test](protocol/dtls/Rfc9147RecordSizeLimits.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The tested DTLS endpoint discards a received record with a ciphertext length of 16641 bytes and still delivers the next valid record with the same sequence field. |
| [Rfc9147ReplayWindow.test](protocol/dtls/Rfc9147ReplayWindow.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the configured single-association replay case, the server application receives the first marker once through the final delivery check. |
| [Rfc9147ReplayWindow8.test](protocol/dtls/Rfc9147ReplayWindow8.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the configured eight-record replay scenario, the receiver delivers marker 1 once through the final observation. |
| [Rfc9147ReservedAck.test](protocol/dtls/Rfc9147ReservedAck.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A premature ACK naming epoch two, record zero is followed by the first EncryptedExtensions send with epoch bits 2 and sequence zero. |
| [Rfc9147Resumption.test](protocol/dtls/Rfc9147Resumption.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | In the resumed 0x1301 example the client offers only psk_dhe_ke and both peers supply a X25519 key share. The server selects the single offered identity. |
| [Rfc9147ResumptionExpired.test](protocol/dtls/Rfc9147ResumptionExpired.test) | Baseline | Regression | 0 | 1 | 0 | Expired sessions reopen fully. |
| [Rfc9147ResumptionIssuerIsolation.test](protocol/dtls/Rfc9147ResumptionIssuerIsolation.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The server receives the other server’s distinct 16-byte ticket on reconnection. A Certificate reaches the client and both peers report a second, non-resumed setup. |
| [Rfc9147ResumptionReceiveDeadline.test](protocol/dtls/Rfc9147ResumptionReceiveDeadline.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | A 100 ms ticket processing sample accompanies a matching offer and resumption. With 1 s processing the retry has no detected PSK extension and both peers report full setup. |
| [Rfc9147ResumptionServerLifecycle.test](protocol/dtls/Rfc9147ResumptionServerLifecycle.test) | Baseline | Regression | 0 | 1 | 0 | Server lifecycle changes prevent reuse of earlier sessions. |
| [Rfc9147ResumptionTimeout.test](protocol/dtls/Rfc9147ResumptionTimeout.test) | Baseline | Regression | 0 | 1 | 0 | Lost ticket output fails only the targeted peer. |
| [Rfc9147ResumptionUnknown.test](protocol/dtls/Rfc9147ResumptionUnknown.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The server receives the issued ticket with the high bit of its first byte flipped on reconnection. A Certificate reaches the client and both peers report a second, non-resumed setup. |
| [Rfc9147RttTimeout.test](protocol/dtls/Rfc9147RttTimeout.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the tested certificate handshake, the server's retransmission signal follows the last observed first handoff of an epoch-2 fragment range by 1.5 times the measured EncryptedExtensions RTT, within 1 ms. |
| [Rfc9147SameTupleReplacement.test](protocol/dtls/Rfc9147SameTupleReplacement.test) | Baseline | Regression | 0 | 1 | 0 | A failed same-tuple replacement preserves the previous association. |
| [Rfc9147SecondRetrySequence.test](protocol/dtls/Rfc9147SecondRetrySequence.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The client aborts with unexpected_message when the first retry body is delivered again as the next logical handshake message. |
| [Rfc9147SelectiveAck.test](protocol/dtls/Rfc9147SelectiveAck.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | A partial ACK reaches the server for at least one surviving Certificate fragment. The server repeats the missing first range with its original message sequence and a new record number, avoiding acknowledged ranges. |
| [Rfc9147Sha384EarlyData.test](protocol/dtls/Rfc9147Sha384EarlyData.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The first early application record has epoch bits 1, and its marker is delivered once despite tap duplication in the resumed exchange. |
| [Rfc9147Sha384Resumption.test](protocol/dtls/Rfc9147Sha384Resumption.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | In the resumed 0x1302 example the client offers only psk_dhe_ke and both peers supply a secp256r1 key share. The server selects the single offered identity. |
| [Rfc9147SharedPortClose.test](protocol/dtls/Rfc9147SharedPortClose.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | An established DTLS association with one UDP peer remains usable in both directions after the server closes the association with another peer on the same local port. |
| [Rfc9147ShortSequence.test](protocol/dtls/Rfc9147ShortSequence.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The server accepts the short sequence number form of the unified header for one application record and delivers all 32 bytes. |
| [Rfc9147ShortSequenceWrap.test](protocol/dtls/Rfc9147ShortSequenceWrap.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The server receives 260 application records with one-byte sequence fields across the 255 to 0 wrap and delivers the ordered one-byte markers. |
| [Rfc9147SimultaneousUpdates.test](protocol/dtls/Rfc9147SimultaneousUpdates.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | With both peers requesting KeyUpdate in the same simulated instant, each sends an update_not_requested response before the fixture sends its next application marker. |
| [Rfc9147SmallDatagramLimit.test](protocol/dtls/Rfc9147SmallDatagramLimit.test) | Baseline | Regression | 0 | 1 | 0 | A 256-byte cap allows 234 application bytes. |
| [Rfc9147TrailingClientHello.test](protocol/dtls/Rfc9147TrailingClientHello.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | A DTLS 1.3 ClientHello with a single trailing byte inside the declared body violates the ClientHello syntax. If an alert is sent for this parse error, decode_error is the specified description. |
| [Rfc9147UnexpectedHandshakeType.test](protocol/dtls/Rfc9147UnexpectedHandshakeType.test) | Baseline | Regression | 0 | 1 | 0 | A certificate in place of extensions fails. |
| [Rfc9147UnofferedSelection.test](protocol/dtls/Rfc9147UnofferedSelection.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | With the first tapped ServerHello suite replaced by 0xffff, the client emits an illegal_parameter description and reports one error and zero establishments at the delayed check. |
| [Rfc9147UnsentAck.test](protocol/dtls/Rfc9147UnsentAck.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | After an ACK naming only sequence 65535 reaches the server, the server retries its offset-zero Certificate fragment with a different record sequence and eventually establishes. |
| [Rfc9147UnsupportedSuite.test](protocol/dtls/Rfc9147UnsupportedSuite.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The configured server rejects the ClientHello offering only the unsupported suite 0xffff, using handshake_failure in this scenario. |
| [Rfc9147UnsupportedVersion.test](protocol/dtls/Rfc9147UnsupportedVersion.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The configured server does not establish a DTLS 1.3 association from a ClientHello whose supported_versions extension offers only DTLS 1.2. |
| [Rfc9147UpdateDeadline.test](protocol/dtls/Rfc9147UpdateDeadline.test) | Baseline | Regression | 0 | 1 | 0 | A lost update ACK expires queued data. |
| [Rfc9147UpdatePeerIsolation.test](protocol/dtls/Rfc9147UpdatePeerIsolation.test) | Baseline | Regression | 0 | 1 | 0 | A stalled update permits progress on another handle. |
| [Rfc9147UpdateRequestGuard.test](protocol/dtls/Rfc9147UpdateRequestGuard.test) | Baseline | Regression | 0 | 1 | 0 | An older update copy cannot release a pending request. |
| [Rfc9147VersionNegotiation.test](protocol/dtls/Rfc9147VersionNegotiation.test) | Baseline | Regression | 0 | 1 | 0 | Reversed version preferences select modern framing. |
| [Rfc9147VersionNegotiationCertificateFallback.test](protocol/dtls/Rfc9147VersionNegotiationCertificateFallback.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | A certificate-profile client configured for DTLS 1.3 and 1.2 can establish with a DTLS 1.2-only server in the tested configuration. |
| [Rfc9147VersionNegotiationDowngrade.test](protocol/dtls/Rfc9147VersionNegotiationDowngrade.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | With both peers configured for DTLS 1.3 and 1.2, stripping supported_versions from the first ClientHello is followed by a server downgrade sentinel and client rejection. |
| [Rfc9147VersionNegotiationFallback.test](protocol/dtls/Rfc9147VersionNegotiationFallback.test) | Baseline | Regression | 0 | 1 | 0 | A dual-version offer permits legacy framing. |
| [Rfc9147VersionNegotiationFragmented.test](protocol/dtls/Rfc9147VersionNegotiationFragmented.test) | gpt-6.2-sol | Mixed | 2 | 1 | 0 | The 57-byte profile sends the initial ClientHello in contiguous, nonoverlapping fragments with a common message sequence and total length. |
| [Rfc9147VersionNegotiationLargeHello.test](protocol/dtls/Rfc9147VersionNegotiationLargeHello.test) | gpt-6.2-sol | Mixed | 2 | 1 | 0 | Run 1 at 82 bytes sends the initial ClientHello in contiguous, nonoverlapping fragments with a common message sequence and total length. |
| [Rfc9147VersionNegotiationLegacyClient.test](protocol/dtls/Rfc9147VersionNegotiationLegacyClient.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | A DTLS 1.3-capable server negotiating DTLS 1.2 with a DTLS 1.2-only client sends the DTLS 1.2 downgrade sentinel in ServerHello.random. |
| [Rfc9147VersionNegotiationNoCookie.test](protocol/dtls/Rfc9147VersionNegotiationNoCookie.test) | Baseline | Regression | 0 | 1 | 0 | Cookie-free negotiation permits legacy framing. |
| [Rfc9147VersionNegotiationOnly13.test](protocol/dtls/Rfc9147VersionNegotiationOnly13.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the DTLS 1.3-only client case, the initial ClientHello carries supported_versions and the observed handshake includes a unified record header and no plaintext ChangeCipherSpec. |
| [Rfc9147VersionNegotiationReject12.test](protocol/dtls/Rfc9147VersionNegotiationReject12.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | A DTLS 1.3-only server rejects the configured DTLS 1.2-only client with a protocol_version alert. |
| [Rfc9147VersionNegotiationReject13.test](protocol/dtls/Rfc9147VersionNegotiationReject13.test) | Baseline | Regression | 0 | 1 | 0 | A 1.3-only client cannot establish without version overlap. |
| [Rfc9147VersionNegotiationTimeout.test](protocol/dtls/Rfc9147VersionNegotiationTimeout.test) | Baseline | Regression | 0 | 1 | 0 | A silent server cannot trigger legacy fallback. |
| [Rfc9147VersionNegotiationUnoffered.test](protocol/dtls/Rfc9147VersionNegotiationUnoffered.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | A DTLS 1.3 client that offers only DTLS 1.3 must abort the handshake with illegal_parameter if ServerHello carries DTLS 1.2 in supported_versions. |
| [Rfc9147WrongSequenceImplicitAck.test](protocol/dtls/Rfc9147WrongSequenceImplicitAck.test) | Baseline | Regression | 0 | 1 | 0 | An unrelated response fragment cannot acknowledge the first hello. |

### `tests/protocol/ieee802154`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [Ieee802154Admission.test](protocol/ieee802154/Ieee802154Admission.test) | Baseline | Regression | 0 | 1 | 0 | Nine address layouts accept the maximum payload and reject one byte more without consuming a sequence number. |
| [Ieee802154Association.test](protocol/ieee802154/Ieee802154Association.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the selected successful joins, the device stores 0x0042 when allocated a short address or 0xFFFE when no short address is allocated, and the submitted DATA is delivered with the corresponding source address. In the selected device- and coordinator-initiated leaves, the device restores the five PAN-related PIB attributes to their defaults. |
| [Ieee802154BeaconClock.test](protocol/ieee802154/Ieee802154BeaconClock.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | For the tested on-demand 2.4 GHz O-QPSK beacons, a receiver reporting macSyncSymbolOffset = 10 timestamps its beacon notice in local-clock symbol periods at reception start. The sender reports the boundary ten symbols after transmission start as macBeaconTxTime for each tested request. |
| [Ieee802154BeaconReconfiguration.test](protocol/ieee802154/Ieee802154BeaconReconfiguration.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In scenario 49, the tracked child starts its periodic beacon at the scheduled target despite receiving a data frame requesting an ACK 292 µs before that target. |
| [Ieee802154BeaconSchedule.test](protocol/ieee802154/Ieee802154BeaconSchedule.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The first two periodic beacon starts are separated by 960 × 2^BO local-clock symbols in the tested uninterrupted schedules with BO 0, 3 and 14. The BO 3/SO 15 case reports no outgoing CAP transition between the two beacons. |
| [Ieee802154BeaconSynchronization.test](protocol/ieee802154/Ieee802154BeaconSynchronization.test) | Baseline | Regression | 0 | 1 | 0 | Tracking distinguishes acquisition, a missed beacon, persistent loss and cancellation. |
| [Ieee802154Broadcast.test](protocol/ieee802154/Ieee802154Broadcast.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | When an on-demand beacon releases queued broadcast data in this fixture, the coordinator advertises it with Frame Pending set and sends broadcast Data frames with the acknowledgment request bit clear. |
| [Ieee802154Contention.test](protocol/ieee802154/Ieee802154Contention.test) | Baseline | Regression | 0 | 1 | 0 | Each of two or five contenders gets one permitted terminal result within the observation window. |
| [Ieee802154DataAck.test](protocol/ieee802154/Ieee802154DataAck.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | For the direct acknowledged DATA request with macMaxFrameRetries set to two, the matched DATA retries retain DSN 7. The request succeeds with an unmodified matching ACK after the first or second attempt, and reports NO_ACK after retry exhaustion when every ACK is dropped or carries a wrong DSN. |
| [Ieee802154EnhancedAck.test](protocol/ieee802154/Ieee802154EnhancedAck.test) | Baseline | Regression | 0 | 1 | 0 | Version 2 ACK matching and interruption determine retry counts and returned content. |
| [Ieee802154EnhancedAckTiming.test](protocol/ieee802154/Ieee802154EnhancedAckTiming.test) | Baseline | Regression | 0 | 1 | 0 | The sender accepts the modeled ACK start boundaries and rejects arrivals a tick outside them. |
| [Ieee802154EnhancedBeacon.test](protocol/ieee802154/Ieee802154EnhancedBeacon.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The response observed in the tested enhanced active scan is a version-2 Beacon addressed to the extended-address requester, with Destination PAN ID 0x1234 and no Source PAN ID. The tested on-demand Enhanced Beacons set the IE Present flag and follow the requested sequence suppression setting. |
| [Ieee802154EnhancedData.test](protocol/ieee802154/Ieee802154EnhancedData.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the selected version-2 DATA exchanges, the receiver observes the requested sequence suppression and delivers the two requested 0x5A payload octets. The selected MLME payload IE decodes as one short and one long vendor-specific nested IE with their original content. |
| [Ieee802154EnhancedFrameGate.test](protocol/ieee802154/Ieee802154EnhancedFrameGate.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The receiver observes mutated version 2 frames without transmitting or delivering DATA during the monitored interval. |
| [Ieee802154EnhancedSuperframe.test](protocol/ieee802154/Ieee802154EnhancedSuperframe.test) | Baseline | Regression | 0 | 1 | 0 | Periodic operation supports a contention transfer and subsequent guaranteed transfers in both directions. |
| [Ieee802154GtsAllocation.test](protocol/ieee802154/Ieee802154GtsAllocation.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The device confirms NO_DATA at the four-beacon-interval deadline when its allocation descriptor is withheld after the request acknowledgment. |
| [Ieee802154GtsData.test](protocol/ieee802154/Ieee802154GtsData.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | For the tested device transmit GTS, the enhanced acknowledged exchange is sent in the current grant at the tested fit boundary and one simulation tick earlier, and is deferred one tick past the boundary. In the tested direct GTS exchanges with ACK reception suppressed, retries keep the original DATA sequence number. |
| [Ieee802154GtsDeallocation.test](protocol/ieee802154/Ieee802154GtsDeallocation.test) | Baseline | Regression | 0 | 1 | 0 | A reused short identity is initially refused and later allocatable, and relocated DATA keeps its sequence. |
| [Ieee802154GtsExpiry.test](protocol/ieee802154/Ieee802154GtsExpiry.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the idle device-transmit GTS cases at beacon orders 0, 8 and 9, the coordinator reports removal at the end of the final GTS opportunity in the respective 512-, 2- and 2-superframe inactivity intervals. |
| [Ieee802154Indirect.test](protocol/ieee802154/Ieee802154Indirect.test) | Baseline | Regression | 0 | 1 | 0 | Queue expiry, overflow, purge and lost ACKs produce different per-handle results. |
| [Ieee802154InterframeSpacing.test](protocol/ieee802154/Ieee802154InterframeSpacing.test) | Baseline | Regression | 0 | 1 | 0 | The 18-to-19-byte transition changes the required spacing between consecutive deliveries. |
| [Ieee802154Lifecycle.test](protocol/ieee802154/Ieee802154Lifecycle.test) | Baseline | Regression | 0 | 1 | 0 | Cancellation, reset, stop or crash retire the first request before a successful replacement. |
| [Ieee802154Orphan.test](protocol/ieee802154/Ieee802154Orphan.test) | Baseline | Regression | 0 | 1 | 0 | A recovered device adopts the replacement PAN and channel and exchanges DATA. |
| [Ieee802154PanConflict.test](protocol/ieee802154/Ieee802154PanConflict.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | After association, the foreign same-PAN coordinator beacon triggers one conflict command requesting acknowledgment and one conflict indication per role in the baseline. With matching ACK delivery suppressed, the device sends two retries with the original DSN and issues no conflict indication. |
| [Ieee802154PhyLifecycle.test](protocol/ieee802154/Ieee802154PhyLifecycle.test) | Baseline | Regression | 0 | 1 | 0 | Stopping the PHY interrupts active work while preserving ownership on refused calls and allowing a replacement. |
| [Ieee802154PhyPib.test](protocol/ieee802154/Ieee802154PhyPib.test) | Baseline | Regression | 0 | 1 | 0 | Configured CCA duration affects actual DATA start after a zero-slot draw. |
| [Ieee802154Reassociation.test](protocol/ieee802154/Ieee802154Reassociation.test) | Baseline | Regression | 0 | 1 | 0 | A second join retains its replacement address despite stale response input. |
| [Ieee802154ReceiveSecurity.test](protocol/ieee802154/Ieee802154ReceiveSecurity.test) | Baseline | Regression | 0 | 1 | 0 | Malformed, foreign, protected and promiscuous variants produce different ACK and upper-layer outcomes. |
| [Ieee802154ReceiverEnable.test](protocol/ieee802154/Ieee802154ReceiverEnable.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | For the selected non-superframe cases, a finite absolute RX enable permits probe delivery, a start just beyond half the timestamp counter period without deferral returns PAST_TIME, and requesting ranging from the non-ranging fixture returns RANGING_NOT_SUPPORTED. |
| [Ieee802154SequenceWrap.test](protocol/ieee802154/Ieee802154SequenceWrap.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | One sender uses a device-wide DSN that wraps across two alternating unicast destinations. In the first-ACK-loss case, the repeated MSDU indication retains DSN 255. |
| [Ieee802154SlottedAccess.test](protocol/ieee802154/Ieee802154SlottedAccess.test) | Baseline | Regression | 0 | 1 | 0 | Two or five synchronized children settle their requests and transmit on the configured grid. |
| [Ieee802154SlottedBusy.test](protocol/ieee802154/Ieee802154SlottedBusy.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the fixture’s first- and second-CCA busy scenarios, the reported backoff count advances from zero to one and the contention window is reported at two after the busy assessment. |
| [Ieee802154SlottedClock.test](protocol/ieee802154/Ieee802154SlottedClock.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the tested drifting-clock scenarios, each observed child DATA start falls on its beacon-reception-relative backoff grid, and its end leaves room for the fixture's interframe spacing before the projected CAP end. |
| [Ieee802154SlottedFit.test](protocol/ieee802154/Ieee802154SlottedFit.test) | Baseline | Regression | 0 | 1 | 0 | Completion plus long interframe spacing fits exactly at the boundary but fails one tick later. |
| [Ieee802154SlottedIfs.test](protocol/ieee802154/Ieee802154SlottedIfs.test) | Baseline | Regression | 0 | 1 | 0 | Receiving DATA and sending its ACK postpone the pending assessment without a new draw. |
| [Ieee802154SlottedLateAck.test](protocol/ieee802154/Ieee802154SlottedLateAck.test) | Baseline | Regression | 0 | 1 | 0 | The sender accepts a later grid-aligned ACK and one ending at the guarded deadline, but rejects a one-tick overrun. |
| [Ieee802154SlottedLifecycle.test](protocol/ieee802154/Ieee802154SlottedLifecycle.test) | Baseline | Regression | 0 | 1 | 0 | Reset or stop prevents the interrupted request from transmitting across later beacons. |
| [Ieee802154SlottedManagement.test](protocol/ieee802154/Ieee802154SlottedManagement.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The ordinary run reaches two device cycles and the reserved run checks DATA inside the advertised slots. |
| [Ieee802154SlottedManagementBoundary.test](protocol/ieee802154/Ieee802154SlottedManagementBoundary.test) | gpt-6.2-sol | Supported | 2 | 0 | 0 | For the configured PAN coordinator, a single timed receive request produces a receiver-off indication at the predicted end in the clocked cases. A request ending exactly at the beacon interval returns ON_TIME_TOO_LONG, and a late request with deferral disabled returns PAST_TIME. |
| [Ieee802154SlottedPriority.test](protocol/ieee802154/Ieee802154SlottedPriority.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The coordinator starts its next beacon on schedule in the tested late-DATA and missing-ACK cases. |
| [Ieee802154SlottedRetry.test](protocol/ieee802154/Ieee802154SlottedRetry.test) | gpt-6.2-sol | Supported | 2 | 0 | 0 | For the fixture’s direct acknowledgment-requested transfer with macMaxFrameRetries=2, dropping the first ACK causes one retry and SUCCESS, while dropping all ACKs causes two retries and NO_ACK. Each retry retains the initial DSN. |
| [Ieee802154SlottedSearch.test](protocol/ieee802154/Ieee802154SlottedSearch.test) | Baseline | Regression | 0 | 1 | 0 | Unsent work can fall back to unslotted access after loss while a transmitted attempt waits for cancellation or resumed beacons. |
| [Ieee802154SlottedTooLong.test](protocol/ieee802154/Ieee802154SlottedTooLong.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the final-slot-15 case, the late acknowledgment-requesting submission does not start transmission in the current CAP. |
| [Ieee802154UnslottedAccess.test](protocol/ieee802154/Ieee802154UnslottedAccess.test) | gpt-6.2-sol | Supported | 2 | 0 | 0 | For the direct request with macMinBe and macMaxCsmaBackoffs both zero, the idle setting yields a DATA send and SUCCESS, and the busy setting yields CHANNEL_ACCESS_FAILURE with no lower send in the monitored window. |

### `tests/protocol/ieee802154/fixtures`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [ReceiveCases.h](protocol/ieee802154/fixtures/ReceiveCases.h) | Baseline | Regression | 0 | 1 | 0 | The receive fixture supplies distinct expected ACK, delivery, monitor and security outcomes for 33 variants. |

### `tests/protocol/mqtt`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [Mqtt5Stream.test](protocol/mqtt/Mqtt5Stream.test) | gpt-6.2-sol | Regression | 0 | 2 | 0 | The broker returns mixed per-filter results in request order for three level 5 packets in one scripted send. |
| [MqttAuthentication.test](protocol/mqtt/MqttAuthentication.test) | Baseline | Regression | 0 | 1 | 0 | A present empty password admits alice while the wrong password is refused. |
| [MqttBoundaryCases.test](protocol/mqtt/MqttBoundaryCases.test) | Baseline | Regression | 0 | 1 | 0 | The broker distinguishes admission failures, wildcard matches and overlapping filters. |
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
| [MqttSession.test](protocol/mqtt/MqttSession.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | After a CleanSession=0 reconnect, the subscriber receives the two same-topic QoS 1 messages published during its disconnect in publisher order. |
| [MqttWill.test](protocol/mqtt/MqttWill.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The broker publishes the configured Will after the scripted publisher closes its TCP connection without DISCONNECT. |
| [MqttWireFormat.test](protocol/mqtt/MqttWireFormat.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | With assertions enabled, one literal TCP write is decoded as CONNECT with ClientId c followed by PINGREQ. |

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
| [MqttSnClientQosTwoDuplicate.test](protocol/mqttsn/MqttSnClientQosTwoDuplicate.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | For accepted QoS 2 input the sensor acknowledges both copies of A, answers both releases, and treats B under the completed identifier as new. Each payload reaches the upper interface once. |
| [MqttSnCongestion.test](protocol/mqttsn/MqttSnCongestion.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | After a congestion PUBACK the client stops publishing for at least the configured TWAIT in both QoS 1 runs. |
| [MqttSnConnect.test](protocol/mqttsn/MqttSnConnect.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The gateway directly accepts a no-Will CONNECT with a successful CONNACK in both production broker runs. |
| [MqttSnConnectRetry.test](protocol/mqttsn/MqttSnConnectRetry.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | A silent peer sees a bounded CONNECT burst. |
| [MqttSnDiscovery.test](protocol/mqttsn/MqttSnDiscovery.test) | gpt-6.2-sol | Mixed | 2 | 1 | 0 | The gateway broadcasts an ADVERTISE carrying its identifier and configured interval after receiving broker acceptance. |
| [MqttSnDiscoveryBackoff.test](protocol/mqttsn/MqttSnDiscoveryBackoff.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The client gives the network layer the radius carried in every one-hop SEARCHGW in the unanswered search sequences. |
| [MqttSnDiscoveryExpiry.test](protocol/mqttsn/MqttSnDiscoveryExpiry.test) | Baseline | Regression | 0 | 1 | 0 | Gateway information expires before the advertised candidate. |
| [MqttSnDuplicateConnect.test](protocol/mqttsn/MqttSnDuplicateConnect.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The gateway accepts a repeated no-Will CONNECT after acceptance without another per-sensor MQTT setup, including when a duplicate already arrived during setup. |
| [MqttSnGatewayFailover.test](protocol/mqttsn/MqttSnGatewayFailover.test) | gpt-6.2-sol | Mixed | 2 | 2 | 0 | After unanswered pings and two retries, the client tries the other gateway first, following the recommended recovery order. |
| [MqttSnGatewayPing.test](protocol/mqttsn/MqttSnGatewayPing.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | A client with autonomous keepalive disabled answers a gateway ping. |
| [MqttSnGatewayQosOne.test](protocol/mqttsn/MqttSnGatewayQosOne.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | For the short topic tt, the gateway sends a QoS 1 PUBLISH with DUP clear, then repeats the publication with DUP set while the sensor withholds PUBACK. |
| [MqttSnGatewayQosTwo.test](protocol/mqttsn/MqttSnGatewayQosTwo.test) | Baseline | Regression | 0 | 1 | 0 | Downlink QoS 2 retries the release phase after PUBREC. |
| [MqttSnGatewayQosTwoDuplicate.test](protocol/mqttsn/MqttSnGatewayQosTwoDuplicate.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | For the scripted MQTT-SN client-to-gateway exchange, the gateway responds to initial and repeated QoS 2 PUBLISH with PUBREC and to initial and repeated PUBREL with PUBCOMP for MsgId 7. After completion, reuse of MsgId 7 with a different payload yields a second observer delivery. |
| [MqttSnGatewayQosZeroCongestion.test](protocol/mqttsn/MqttSnGatewayQosZeroCongestion.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | The gateway uses message identifier zero for both QoS 0 publications to the subscribed client. |
| [MqttSnGatewayQosZeroNamespace.test](protocol/mqttsn/MqttSnGatewayQosZeroNamespace.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | After a QoS 0 invalid-topic PUBACK for predefined ID 1, the gateway forwards the next publication for registered normal ID 1 without a new REGISTER in this script. |
| [MqttSnGatewayQosZeroRepair.test](protocol/mqttsn/MqttSnGatewayQosZeroRepair.test) | Baseline | Regression | 0 | 1 | 0 | Gateway repair precedes later data for a rejected normal topic. |
| [MqttSnGatewayRediscovery.test](protocol/mqttsn/MqttSnGatewayRediscovery.test) | Baseline | Regression | 0 | 1 | 0 | A previously exhausted gateway can be selected again. |
| [MqttSnIpv6.test](protocol/mqttsn/MqttSnIpv6.test) | Baseline | Regression | 0 | 1 | 0 | The configured QoS 1 IPv6 sensor path carries both binary values. |
| [MqttSnIpv6Qos0.test](protocol/mqttsn/MqttSnIpv6Qos0.test) | Baseline | Regression | 0 | 1 | 0 | The configured QoS 0 IPv6 sensor path carries both binary values. |
| [MqttSnKeepAlive.test](protocol/mqttsn/MqttSnKeepAlive.test) | gpt-6.2-sol | Mixed | 2 | 1 | 0 | The client retries an unanswered PINGREQ after the configured 100 ms and stops those retries after receiving PINGRESP. |
| [MqttSnKeepAlive60.test](protocol/mqttsn/MqttSnKeepAlive60.test) | Baseline | Regression | 0 | 1 | 0 | A silent 60-second session expires near 90 seconds. |
| [MqttSnKeepAlive61.test](protocol/mqttsn/MqttSnKeepAlive61.test) | Baseline | Regression | 0 | 1 | 0 | A silent 61-second session expires near 67.1 seconds. |
| [MqttSnMalformedDatagrams.test](protocol/mqttsn/MqttSnMalformedDatagrams.test) | Baseline | Regression | 0 | 1 | 0 | Malformed UDP input leaves the first normal topic slot available. |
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
| [MqttSnQosZeroRepair.test](protocol/mqttsn/MqttSnQosZeroRepair.test) | Baseline | Regression | 0 | 1 | 0 | A normal-topic error triggers client registration repair. |
| [MqttSnQueuedWill.test](protocol/mqttsn/MqttSnQueuedWill.test) | gpt-6.2-sol | Mixed | 2 | 1 | 0 | For a clean CONNECT requesting a Will, the gateway prompts for topic and message in sequence before accepting the client. |
| [MqttSnRegistrationRefusal.test](protocol/mqttsn/MqttSnRegistrationRefusal.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | Rejecting the gateway REGISTER for data/one under data/+ still permits delivery of the subsequent data/two publication under that wildcard. |
| [MqttSnRegistrationRetry.test](protocol/mqttsn/MqttSnRegistrationRetry.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | For the first publication matching data/+, the peer observes PUBLISH with the registered topic ID only after sending the corresponding accepted REGACK. |
| [MqttSnRetainedReplay.test](protocol/mqttsn/MqttSnRetainedReplay.test) | Baseline | Regression | 0 | 1 | 0 | Duplicate and fresh subscriptions have different retained replay effects. |
| [MqttSnRouting.test](protocol/mqttsn/MqttSnRouting.test) | gpt-6.2-sol | Mixed | 2 | 1 | 0 | The sensor and gateway use message ID zero for QoS 0 PUBLISH in both directions. The MQTT hops carry initial QoS 0 publications without publication acknowledgments. |
| [MqttSnRoutingChecks.h](protocol/mqttsn/MqttSnRoutingChecks.h) | gpt-6.2-sol | Regression | 0 | 1 | 0 | The routing helper checks three successive PUBLISH receipts per direction, the configured exchange on each hop and one exact upper delivery per destination. |
| [MqttSnRoutingQos1.test](protocol/mqttsn/MqttSnRoutingQos1.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | Both MQTT-SN PUBACKs accept the corresponding QoS 1 publication with matching topic and message IDs. On each MQTT hop PUBACK echoes the positive PUBLISH identifier. |
| [MqttSnRoutingQos2.test](protocol/mqttsn/MqttSnRoutingQos2.test) | gpt-6.2-sol | Mixed | 1 | 1 | 0 | In both directions the QoS 2 acknowledgment sequence preserves the publication identifier on each MQTT-SN and MQTT hop. |
| [MqttSnSessionRecovery.test](protocol/mqttsn/MqttSnSessionRecovery.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The client sends a new CONNECT to the same gateway after an unsolicited gateway DISCONNECT during the scripted QoS 2 exchange. |
| [MqttSnSleep.test](protocol/mqttsn/MqttSnSleep.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the scripted sleep case, the client-ID poll delivers the matching QoS 2 publication and the gateway sends PINGRESP after the exchange completes. |
| [MqttSnSleepAckRetry.test](protocol/mqttsn/MqttSnSleepAckRetry.test) | Baseline | Weak | 0 | 0 | 1 | Repeated sleep requests should be idempotent. |
| [MqttSnSleepChangeDuration.test](protocol/mqttsn/MqttSnSleepChangeDuration.test) | Baseline | Weak | 0 | 0 | 1 | A replacement sleep duration should govern expiry and ordinary disconnect should end sleep. |
| [MqttSnSleepClientActive.test](protocol/mqttsn/MqttSnSleepClientActive.test) | Baseline | Weak | 0 | 0 | 1 | New work should cancel the old sleep relationship. |
| [MqttSnSleepDrainArrival.test](protocol/mqttsn/MqttSnSleepDrainArrival.test) | Baseline | Regression | 0 | 1 | 0 | The gateway drains data arriving both before and during a poll. |
| [MqttSnSleepLatePubrec.test](protocol/mqttsn/MqttSnSleepLatePubrec.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In this exchange, the peer observes PUBREL only after polling the sleeping session with its ClientId. |
| [MqttSnSleepPendingPubrel.test](protocol/mqttsn/MqttSnSleepPendingPubrel.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | For the tested QoS 2 exchange, the sleeping peer receives no PUBREL during the 400 ms after sleep acknowledgement and receives PUBREL with the original message ID after its poll, before PINGRESP. |
| [MqttSnSleepWill.test](protocol/mqttsn/MqttSnSleepWill.test) | Baseline | Regression | 0 | 1 | 0 | Sleep defers the Will beyond active supervision. |
| [MqttSnSleepZero.test](protocol/mqttsn/MqttSnSleepZero.test) | Baseline | Weak | 0 | 0 | 1 | Zero-duration sleep should expire without delay. |
| [MqttSnStaleAndWrongPeer.test](protocol/mqttsn/MqttSnStaleAndWrongPeer.test) | Baseline | Weak | 0 | 0 | 1 | A wrong peer and stale identifiers should not release outstanding data. |
| [MqttSnSubackHigherGrant.test](protocol/mqttsn/MqttSnSubackHigherGrant.test) | Baseline | Weak | 0 | 0 | 1 | An upstream grant above the requested QoS should cause disconnect without sensor acceptance. |
| [MqttSnSubackLowerGrant.test](protocol/mqttsn/MqttSnSubackLowerGrant.test) | Baseline | Weak | 0 | 0 | 1 | A lower broker grant should reduce the sensor subscription to QoS 1. |
| [MqttSnSubackRefusal.test](protocol/mqttsn/MqttSnSubackRefusal.test) | Baseline | Weak | 0 | 0 | 1 | Upstream refusal should map only to a refused sensor SUBACK. |
| [MqttSnSubackWrongCount.test](protocol/mqttsn/MqttSnSubackWrongCount.test) | Baseline | Weak | 0 | 0 | 1 | A missing upstream grant should force disconnect without acceptance. |
| [MqttSnSubackWrongId.test](protocol/mqttsn/MqttSnSubackWrongId.test) | Baseline | Weak | 0 | 0 | 1 | A mismatched upstream identifier should terminate the subscription attempt. |
| [MqttSnSubscriptionRetries.test](protocol/mqttsn/MqttSnSubscriptionRetries.test) | Baseline | Regression | 0 | 1 | 0 | Retry flags distinguish subscribe from unsubscribe. |
| [MqttSnTopicIsolation.test](protocol/mqttsn/MqttSnTopicIsolation.test) | Baseline | Weak | 0 | 0 | 1 | Two sensors should independently receive normal topic ID 1. |
| [MqttSnTopics.test](protocol/mqttsn/MqttSnTopics.test) | Baseline | Regression | 0 | 1 | 0 | Repeated REGISTER returns a stable mapping and invalid topic use receives an error. |
| [MqttSnUnavailableBroker.test](protocol/mqttsn/MqttSnUnavailableBroker.test) | Baseline | Weak | 0 | 0 | 1 | Unavailable broker setup should never admit the sensor. |
| [MqttSnUnsubscribeReuse.test](protocol/mqttsn/MqttSnUnsubscribeReuse.test) | Baseline | Weak | 0 | 0 | 1 | Reusing an unsubscribe ID should issue another upstream unsubscribe. |
| [MqttSnWill.test](protocol/mqttsn/MqttSnWill.test) | Baseline | Weak | 0 | 0 | 1 | Live Will updates should replace the previous topic and payload. |
| [MqttSnWillClean.test](protocol/mqttsn/MqttSnWillClean.test) | Baseline | Weak | 0 | 0 | 1 | Clean reconnect should discard the old Will. |
| [MqttSnWillClient.test](protocol/mqttsn/MqttSnWillClient.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | With a configured Will, the client requests Will prompting and answers both prompts. In the scripted connection it sends a Will topic update followed by a Will message update. |
| [MqttSnWillClientRetry.test](protocol/mqttsn/MqttSnWillClientRetry.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the scripted unicast exchange, the client sends a second WILLTOPICUPD and a second WILLMSGUPD when the scripted gateway withholds the corresponding response to the first update. |
| [MqttSnWillDelete.test](protocol/mqttsn/MqttSnWillDelete.test) | Baseline | Weak | 0 | 0 | 1 | An empty Will topic should delete the existing Will on reconnect. |
| [MqttSnWillPersistent.test](protocol/mqttsn/MqttSnWillPersistent.test) | Baseline | Weak | 0 | 0 | 1 | Persistent reconnect should retain the earlier Will until later expiry. |
| [MqttSnWillReplace.test](protocol/mqttsn/MqttSnWillReplace.test) | Baseline | Weak | 0 | 0 | 1 | Replacement should suppress the previous Will. |
| [MqttSnWillRetry.test](protocol/mqttsn/MqttSnWillRetry.test) | Baseline | Weak | 0 | 0 | 1 | Retrying each Will setup prompt should end in acceptance. |
| [MqttSnWireFormat.test](protocol/mqttsn/MqttSnWireFormat.test) | Baseline | Weak | 0 | 0 | 1 | Only the truncated CONNECT should be rejected and the following datagram should decode. |

### `tests/runner`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [check_runs.py](runner/check_runs.py) | gpt-6.2-sol | Regression | 0 | 2 | 0 | Explicit ranges and protocol verdicts require ordered, contiguous run starts and the expected completion count in each successful run. |
| [test_quality.py](runner/test_quality.py) | gpt-6.2-sol | Regression | 0 | 8 | 0 | Discovery includes tracked and untracked tests and C++ helpers. |
| [test_runs.py](runner/test_runs.py) | gpt-6.2-sol | Regression | 0 | 3 | 0 | Synthetic protocol transcripts distinguish missing, repeated, out-of-order and conflicting results from complete runs. |

### `tests/serializer`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [serializer_ieee802154.test](serializer/serializer_ieee802154.test) | Baseline | Regression | 0 | 1 | 0 | Four legacy records across FCS modes must reserialize unchanged. |
| [serializer_ieee802154_enhanced.test](serializer/serializer_ieee802154_enhanced.test) | Baseline | Regression | 0 | 1 | 0 | The enhanced and opaque-security corpus round-trips across both FCS modes. |

### `tests/serializer/lib/fillers`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [ChunkFillers_mqtt.cc](serializer/lib/fillers/ChunkFillers_mqtt.cc) | gpt-6.1-terra | Regression | 0 | 1 | 0 | MQTT fillers exercise type-specific content and a refusal. |
| [ChunkFillers_mqttsn.cc](serializer/lib/fillers/ChunkFillers_mqttsn.cc) | Baseline | Regression | 0 | 1 | 0 | MQTT-SN fillers derive packet input from literal vectors. |

### `tests/unit`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [BlePacket.test](unit/BlePacket.test) | gpt-6.1-terra | Regression | 0 | 3 | 0 | All 40 channel indices map to the expected integer MHz centers. |
| [Dtls12CidSerializer_1.test](unit/Dtls12CidSerializer_1.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | For the tested CID sizes, serialization places the 48-bit sequence number before the CID and the CID before the length; parsing recovers the sequence number, CID size and length. |
| [Dtls12HandshakeSerializer_1.test](unit/Dtls12HandshakeSerializer_1.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In PSK ClientKeyExchange, an empty identity vector is encoded as 00 00. The body 00 01 is truncated because its length declares one identity byte. |
| [Dtls12RecordSerializer_1.test](unit/Dtls12RecordSerializer_1.test) | Baseline | Regression | 0 | 1 | 0 | Legacy record and nonce encodings preserve wide fields. |
| [Dtls12SessionStore_1.test](unit/Dtls12SessionStore_1.test) | Baseline | Regression | 0 | 1 | 0 | Legacy session IDs and tickets remain scoped by version and role. |
| [DtlsConnectionIdUpdateSerializer_1.test](unit/DtlsConnectionIdUpdateSerializer_1.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | The tested NewConnectionId and RequestConnectionId bodies use the RFC 9147 Section 9 vector and field framing. |
| [DtlsHandshakeFlight_1.test](unit/DtlsHandshakeFlight_1.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the flight unit, an ACK can cover previously handed-off handshake bytes after the sender divides the range into smaller fragments. |
| [DtlsHandshakeReassembly_1.test](unit/DtlsHandshakeReassembly_1.test) | Baseline | Regression | 0 | 1 | 0 | Overlapping fragments reserve bounded space and reject conflicts atomically. |
| [DtlsHeartbeatSerializer_1.test](unit/DtlsHeartbeatSerializer_1.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | For the tested heartbeat vector, decoding uses the declared payload length to separate two payload bytes from 16 padding bytes. |
| [DtlsRecordSerializer_1.test](unit/DtlsRecordSerializer_1.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | Selected plaintext and unified header fields serialize in the RFC 9147 record formats. |
| [DtlsRecordState_1.test](unit/DtlsRecordState_1.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | Direct record-state checks observe the recommended nearest-next reconstruction in the tested 8-bit and 16-bit rollover cases. The sampled sliding-window checks admit an unseen in-window value and reject repeated or too-old values. |
| [DtlsSessionStore_1.test](unit/DtlsSessionStore_1.test) | Baseline | Regression | 0 | 1 | 0 | Ticket lookup and early admission remain bounded by identity, role and expiry. |
| [DtlsTicketSelection_1.test](unit/DtlsTicketSelection_1.test) | Baseline | Weak | 0 | 0 | 1 | Fallback from incompatible tickets preserves the requested share retry. |
| [Ieee802154Address_1.test](unit/Ieee802154Address_1.test) | Baseline | Regression | 0 | 1 | 0 | Parsing, comparison and hashing distinguish missing, short and full extended identities. |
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
| [Ieee802154GtsWire_1.test](unit/Ieee802154GtsWire_1.test) | Baseline | Regression | 0 | 1 | 0 | Request flags survive reserved-bit injection and descriptor overflow is atomic. |
| [Ieee802154InformationElements_1.test](unit/Ieee802154InformationElements_1.test) | gpt-6.2-sol | Regression | 0 | 1 | 0 | For the tested version 2 frames, the parser reports bounded regions and the codec preserves the secured frame bytes on re-encode. |
| [Ieee802154MacPib_1.test](unit/Ieee802154MacPib_1.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The MAC PIB rejects a minimum backoff exponent of 9 with the maximum set to 8 and preserves the 56 sampled values. Retaining reset preserves the sampled values, and default reset restores them to the values of a fresh PIB with matching identity, sequence input and CCA duration. |
| [Ieee802154NestedElements_1.test](unit/Ieee802154NestedElements_1.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | The selected short and long Nested IE encodings use the specified descriptor fields and lengths within an MLME IE. |
| [Ieee802154PendingTransactions_1.test](unit/Ieee802154PendingTransactions_1.test) | Baseline | Regression | 0 | 1 | 0 | Polling selects a stable FIFO entry per PAN and address and hides it exactly at expiry. |
| [Ieee802154SuperframeTiming_1.test](unit/Ieee802154SuperframeTiming_1.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | For the tested conventional orders, geometry returns the specified beacon, active and slot durations in symbols; BO 15 ignores SO and SO 15 has no active duration. A selected 24-bit timestamp conversion wraps at 2^24 16-microsecond periods. |
| [Ipv6NdRegistrationWire.test](unit/Ipv6NdRegistrationWire.test) | Baseline | Regression | 0 | 1 | 0 | DAR and DAC vectors retain ownership fields. Raw ND options survive rewriting. |
| [LoRaWan.test](unit/LoRaWan.test) | gpt-6.2-sol | Regression | 0 | 5 | 0 | Selected DR5 symbol steps and DR5/DR0 downlink durations match the explicit-header LoRa calculation. |
| [LowpanDatagramTags.test](unit/LowpanDatagramTags.test) | Baseline | Regression | 0 | 1 | 0 | The tag allocator blocks reuse until the guard expires even across wrap. |
| [LowpanExtensionNhcWire.test](unit/LowpanExtensionNhcWire.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | With assertions enabled, selected extension NHC encodings preserve their EID and body bytes, and the tested length boundary accepts 255 and rejects 256 body octets. |
| [LowpanFragmentation.test](unit/LowpanFragmentation.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | For the tested sizes and modeled budgets, fragment plans cover the original datagram contiguously, align nonfinal ends, and fit the calculated wire budget. |
| [LowpanIphc.test](unit/LowpanIphc.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | The selected stateless IPHC encodings recover traffic class, flow label and link-local addresses. |
| [LowpanIphcAcceptMatrix.test](unit/LowpanIphcAcceptMatrix.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | The decoder reconstructs the tested stateless link-local unicast pair across the four source and destination address modes, with or without a CID extension. |
| [LowpanLinkAddressMap.test](unit/LowpanLinkAddressMap.test) | Baseline | Regression | 0 | 1 | 0 | Alias lookup is reversible and next hops are interface specific. |
| [LowpanMeshWire.test](unit/LowpanMeshWire.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | For the six supplied Mesh headers, decoding and serializing fresh headers preserves the address-width choices, hop values and exact bytes. |
| [LowpanNativeAddress.test](unit/LowpanNativeAddress.test) | Baseline | Regression | 0 | 1 | 0 | Native address mode survives copying and serialization. |
| [LowpanNativeFrame.test](unit/LowpanNativeFrame.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | Native frame headers match the selected data and ACK vectors. |
| [LowpanNhcChains.test](unit/LowpanNhcChains.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | For the selected IPv6-in-IPv6 datagram, LOWPAN_NHC uses EID 7 with NH zero followed by LOWPAN_IPHC. For the selected extension chains, compressed headers are contiguous and UDP uses four-bit port suffixes with the checksum carried inline and the length omitted. Decode restores the trailing PadN in the selected Hop-by-Hop and Destination Options headers. For the selected Hop-by-Hop header whose next-header value is 51, the extension uses NH zero and carries 51 inline. |
| [LowpanPagingWire.test](unit/LowpanPagingWire.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | The paging dispatch encodes page numbers in one octet and ESC is followed by a one-octet extension type. |
| [LowpanReassembly.test](unit/LowpanReassembly.test) | Baseline | Regression | 0 | 1 | 0 | Reassembly separates conflicts from overlap and enforces expiry. |
| [LowpanRecoveryPartition.test](unit/LowpanRecoveryPartition.test) | Baseline | Regression | 0 | 1 | 0 | Recovery partitioning constrains accepted ranges and selected edge sizes. |
| [LowpanRecoveryTags.test](unit/LowpanRecoveryTags.test) | Baseline | Regression | 0 | 1 | 0 | The recovery tag pool exhausts and reopens at the guard boundary. |
| [LowpanRecoveryWire.test](unit/LowpanRecoveryWire.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | The literal RFRAG vector decodes the tag, flags, sequence, size, and offset shown by the RFC 8931 header layout. |
| [LowpanRegistrationInfo.test](unit/LowpanRegistrationInfo.test) | Baseline | Regression | 0 | 1 | 0 | Registration metadata distinguishes owner length and unknown transaction history. |
| [LowpanStatefulContexts.test](unit/LowpanStatefulContexts.test) | gpt-6.2-sol | Supported | 1 | 0 | 0 | For the supplied RFC 6282 stateful address vectors, a present CID extension carries the separate source and destination selectors and CID clear selects context zero. The decoder reconstructs both IPv6 addresses from the selected contexts and the applicable inline or link-layer bits. |
| [LowpanUdpNhc.test](unit/LowpanUdpNhc.test) | gpt-6.1-terra | Mixed | 1 | 1 | 0 | Each UDP NHC port mode carries the expected inline port bits and checksum octets while omitting the UDP length. |
| [LowpanUncompressedDispatch.test](unit/LowpanUncompressedDispatch.test) | gpt-6.1-terra | Supported | 1 | 0 | 0 | The uncompressed IPv6 dispatch is the single octet 0x41. |
| [MiotPcapReader.test](unit/MiotPcapReader.test) | gpt-6.1-terra | Regression | 0 | 3 | 0 | MIoT returns only captured bytes and marks truncated chunks incomplete. |
| [TlsHandshakeParameters_1.test](unit/TlsHandshakeParameters_1.test) | gpt-6.2-sol | Weak | 0 | 0 | 1 | Negotiation honors offered parameters and preference order. |
| [TlsHandshakeSerializer_1.test](unit/TlsHandshakeSerializer_1.test) | Baseline | Regression | 0 | 1 | 0 | TLS and DTLS bodies preserve different cookie framing and selected lengths. |
| [TlsNewSessionTicket_1.test](unit/TlsNewSessionTicket_1.test) | Baseline | Regression | 0 | 1 | 0 | Session ticket serialization preserves fields and rejects truncation. |

### `tests/validation/ieee802154`

| Test | Review | Classification | Supported | Regression | Open | Example claim |
| --- | --- | --- | ---: | ---: | ---: | --- |
| [check_captures.py](validation/ieee802154/check_captures.py) | gpt-6.1-terra | Supported | 1 | 0 | 0 | For a selected --ack-fcs capture, the helper checks for one complete record containing the immediate ACK and two-octet FCS of the IEEE example. |
| [check_managed_example.py](validation/ieee802154/check_managed_example.py) | Baseline | Regression | 0 | 1 | 0 | Exactly one typed and one serialized run report the selected managed exchange totals. |
| [check_slotted_capture.py](validation/ieee802154/check_slotted_capture.py) | gpt-6.2-sol | Supported | 1 | 0 | 0 | In the supplied capture, the expected number of DATA records and every ACK record carry the same data sequence number (DSN). |
