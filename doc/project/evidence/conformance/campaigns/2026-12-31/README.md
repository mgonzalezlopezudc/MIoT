# CoAP and MQTT assessment · 31 December 2026

The first pass reproduced the direct examples for **215 register entries**
in both builds. Three selected MQTT 3.1.1 behaviors have no trigger in this
profile. The largest open question is MQTT 5 flow control. A client that
always sends one publication at a time could pass the current stream test
even if it ignored the negotiated limit.

| Profile and target | Register entries | Selected | With examples | Distinct direct checks |
| --- | ---: | ---: | ---: | ---: |
| CoAP over UDP and DTLS · Edge | 46 | 46 | 46 | 31 |
| MQTT 3.1.1 over TCP · Core | 141 | 134 | 131 | 23 |
| MQTT 5.0 over TCP · Core | 38 | 38 | 38 | 5 |

The [entry list](links.csv) maps each requirement to reviewed claim IDs and
the [executed files](runs.csv). All 61 files passed in debug and release. A check here means one source file, which
can contain multiple configurations. Two additional checks probe the limits
of the direct evidence. They are the aiocoap replay and the MQTT 5 stream
exchange. Neither contributes to the last column.

## Decisions from the first pass

These assessments apply to the stated roles and inputs. **Verified** means
the recorded comparison distinguishes the decision described here.
**Partial** leaves a specific part of that decision open. The remaining
entries retain their existing register classifications. The
[shared summary](../../status.md) reports register classifications and
historical run links separately. It does not import these assessments.

### CoAP

| Requirement | Assessment | What the comparison establishes |
| --- | --- | --- |
| RFC6690-CORE-2 | Verified for the configured resource types | The unfiltered response contains both links. The prefix query returns only the temperature link and the exact query returns none. Ignoring both queries would fail. |
| RFC6690-CORE-3 | Verified for generation | The temperature link contains exactly one valueless `obs` attribute. Parser handling of a value or repetition remains open. |
| RFC7252-PIGGY-1 | Verified for the immediate GET | The ACK carries 2.05, the request Message ID and the original token. The server may instead use a separate response in other circumstances. |
| RFC7252-NON-1 | Recommendation followed | The second GET uses a different token and elicits a non-confirmable response. This checks the server's choice. It cannot establish client acceptance of a confirmable reply. |
| RFC7252-FMT-6 | Partial | No response reaches the peer in 100 ms after the version-2 input. Loss before the server would give the same result. Observe server ingress before attributing silence to rejection. |
| RFC9175-PROXY-TAG | Optional strategy verified for two clients | Both clients supply tag 01. The proxy preserves that tag and appends 01 or 02 consistently across three blocks per client. The forwarded bytes match the two distinct input bodies. |

The [discovery fixture](../../../../../../tests/protocol/coap/Rfc6690ObservableLinks.test#L53-L76)
compares both link orders and the filtered representations. Filtering
depends on support for the feature under [RFC 6690 §4.1](https://www.rfc-editor.org/rfc/rfc6690.html#section-4.1).
The optional attribute and its restrictions come from
[RFC 7641 §6](https://www.rfc-editor.org/rfc/rfc7641.html#section-6).
The [reply fixture](../../../../../../tests/protocol/coap/Rfc7252ReplyTypes.test#L15-L29)
compares two literal requests with the corresponding responses under
[RFC 7252 §§5.2–5.3](https://www.rfc-editor.org/rfc/rfc7252.html#section-5.2).
The separate [malformed datagram check](../../../../../../tests/protocol/coap/Rfc7252MalformedDatagrams.test#L56-L73)
observes silence only at the sender.

The [proxy capture](../../../../../../tests/check-profile-boundaries.py#L47-L87)
exercises one technique described in [RFC 9175 §3.5.3](https://www.rfc-editor.org/rfc/rfc9175.html#section-3.5.3).
In a second experiment, aiocoap 0.4.18 returned four 2.31 responses followed
by two 2.04 responses. It completed the 178-byte body before the 173-byte
body. MIoT decoded all six replies. The [datagram hashes](replay.csv) match
across builds and agree with [Review 60](../../../../../../tests/reports/black-box/60/coap.csv).
The next step is to pass those replies to a running client
and verify progress and completion for each upload, including a delayed
reply from the other exchange.

### MQTT 3.1.1

The [admission fixture](../../../../../../tests/protocol/mqtt/Mqtt311Admission.test#L166-L184)
varies only the Requested QoS byte in a one-filter SUBSCRIBE. A successful
CONNACK and PINGRESP establish a working connection before each input.

* **MQTT-3-8.3-4 is verified for this one-filter packet.** All 253 invalid
  values lead to peer closure. The three valid controls receive the matching
  grants and continue to answer PINGREQ. The broker's precise grants, lack
  of extra reply bytes and one-second deadline are local expectations.
  A malformed second filter following a valid first one remains a separate
  case.
* **MQTT-3.12.4-1 is verified for these active connections.** The
  [wire peer](../../../../../../tests/protocol/mqtt/Mqtt311Admission.test#L68-L96)
  compares the complete response to the PINGRESP bytes. The local 100 ms
  checkpoint supplies no general latency bound.
* **MQTT-2.3.1-3 and MQTT-4.6.0-1 are verified for the client retry
  sequence.** The [scripted broker](../../../../../../tests/protocol/mqtt/MqttIdentifierExhaustion.test#L51-L115)
  withholds acknowledgements for all 65,535 QoS 1 publications. After
  reconnecting with Clean Session clear, the client repeats each payload
  in order with its original identifier and DUP set. Checking the payload
  index exposes a swap even if the total and the set of identifiers match.
  The broker reports Session Present false. This distinction matters when
  moving to MQTT 5.0, whose §4.4 retry rule requires a present session.

The applicable rules are in [OASIS MQTT 3.1.1 §§2.3.1, 3.8.3, 3.12.4, 4.4 and 4.6](https://docs.oasis-open.org/mqtt/mqtt/v3.1.1/os/mqtt-v3.1.1-os.html).
Before pursuing Core, decide how to expose refusal without a matching return
code (MQTT-3.2.2-6), publication authorization (MQTT-3.3.5-2) and transient
processing failure (MQTT-4.8.0-2). The identifier exhaustion run exercises
outbound identifier reuse. It cannot substitute for an inbound resource
failure. Seven further entries remain outside the selected profile.

### MQTT 5.0

* **MQTT5-2.1.3-1 is verified at the codec boundary.** The
  [field checks](../../../../../../tests/unit/Mqtt5FieldBoundaries.test#L22-L38)
  accept one valid header per non-PUBLISH control type and reject all
  210 alternative low nibbles. These calls do not observe a connection.
* **MQTT5-DISCONNECT-FLAGS is verified for the established connections.**
  The [two receiving roles](../../../../../../tests/protocol/mqtt/Mqtt5DisconnectFlags.test#L30-L96)
  distinguish zero from all 15 invalid flag values. For each invalid form,
  both peers see a Malformed Packet response and TCP close. Checking the
  reserved bits is mandatory. The exact compact reply and TCP checkpoints
  constrain the MIoT profile further.
* **Send quota remains partial.** In the [stream exchange](../../../../../../tests/protocol/mqtt/Mqtt5Stream.test#L57-L72),
  Receive Maximum is one. The peer receives a QoS 2 PUBLISH, then PUBREL
  and finally the QoS 1 PUBLISH after PUBCOMP. A single limit cannot
  distinguish a quota from a serial scheduler. Repeat with limits one and
  two in each direction, observe sends before TCP delivery, withhold
  terminal acknowledgements and require control traffic to continue.
  Two simultaneous publications are a useful control for MIoT only if
  the sender has chosen a quota of two. A smaller positive initial quota
  is permitted.

See [OASIS MQTT 5.0 §§2.1.3, 3.14.1, 4.4, 4.9 and 4.13.1](https://docs.oasis-open.org/mqtt/mqtt/v5.0/os/mqtt-v5.0-os.html).
The [statement inventory](../../mqtt5.csv) distinguishes 251 rules across
252 identifiers. Of 208 identifiers classified as implemented, 177 lack
an assigned example. The 38 live register topics use a different counting
unit. The next pass should address both sending roles in §4.9 before
extending field coverage.

## Reproduction and limits

The simulation inputs and existing claims are from MIoT
`cd9a96d37a02cba9a2b458a9b102b040adde006f`. The
[register](../../../../../../tests/quality/requirements.csv) and
[claim descriptions](../../../../../../tests/quality/claims.csv) identify
the reviewed behaviors. The builds used OMNeT++ 6.5.0 and INET 4.8.0 at
`d32fbda99f64004f9797f40da6626b1b390cf033`. The debug and release MIoT, INET and
test support libraries matched the [Review 60 hashes](../../../../../../tests/reports/black-box/60/libraries.sha256)
before and after the runs. The commands below use the checkout containing this
report, both existing builds, TShark and aiocoap 0.4.18. They check each
file hash before running it. For later checkouts, restore the pinned inputs
in a separate worktree and use the same run table.

```bash
set -e
source setenv
runs=doc/project/evidence/conformance/campaigns/2026-12-31/runs.csv
export TMPDIR="$PWD/out"
for mode in debug release; do
    while IFS=, read -r id file digest debug release; do
        if [[ $id == run ]]; then continue; fi
        printf '%s  %s\n' "$digest" "$file" | sha256sum -c -
        case $file in
            *.test) MODE=$mode tests/run-test "$file" ;;
            *.py) python3 "$file" --mode "$mode" ;;
        esac
    done < "$runs"
done
```

A native pass requires a successful runner exit, a named fixture pass and
an aggregate pass. Script results require successful exit. For protocol fixtures
and explicit run ranges, the runner checks individual configurations. Each file retains its own seeds, timing
and observations. Independent review of the existing claims predates this
rerun. Completing the [depth targets](../../depth.md) still requires
checking the mandatory paths and boundaries against the original editions
and resolving the remaining conditions for each role.
