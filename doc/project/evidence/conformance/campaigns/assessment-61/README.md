# MIoT standards assessment · 31 December 2026

**Keep the 13 live verification levels undeclared.** The campaigns
exercised the selected profiles in both builds and found a Bluetooth
disconnect defect. The fix and the stronger observations narrow several
gaps. None of the live profiles has a complete catalog and a defensible
verdict for every applicable behavior at its [target depth](../../depth.md).
The original CoAP Edge result and INET survey retain their historical scope.

The [disposition of 53 independent findings](../../../../../../tests/reports/black-box/64/disposition.csv)
records 18 rechecked claims, including all 17 that directly supported
register entries. Thirty-five findings remain open outside those direct
links. The [620 decisions](topics.csv) include 593 topics with a reviewed
sample, 12 outside the selected scope, ten unsupported, three partial and
two supported by inspection only.

[Review 66](../../../../../../tests/reports/black-box/66/README.md) subsequently
rechecked the remaining 35 findings and added direct examples for three
topics. The counts and verdicts below describe the earlier assessment.

## Reading the results

Start with the [620 topic decisions](topics.csv). Use the direct claim IDs
to find the [case observations](observations.csv), the edition and clause,
the participating roles, the stimulus and expected result, the build
evidence and the limits. A sample means the selected run met its checked
conditions. An open challenge identifies a way those conditions could
mislead. Mixed evidence retains a separate unchallenged sample. Indirect
links are leads only. An implementation inspection cannot substitute for
a missing peer observation.

The [independent qualification](../../../../../../tests/reports/black-box/61/README.md)
covers the frozen inputs. The [first follow-up](../../../../../../tests/reports/black-box/62/README.md)
and [radio and adaptation checks](../../../../../../tests/reports/black-box/63/README.md)
identify the revised sources. The [last follow-up](../../../../../../tests/reports/black-box/64/README.md)
covers the remaining direct challenges. The shared summary tracks reproducible links.
This assessment records judgments separately so that changing an example
does not silently change a past verdict.

## Application protocols

### CoAP over UDP and DTLS

[All 46 registered topics](coap.csv) have a role, stimulus and next
boundary. The five RFCs contain 466 indexed modal occurrences in 265
numbered sections. At the start of this assessment 72 sections containing
152 occurrences of MUST or MUST NOT lacked a literal locator match.
[Clause decisions](coap-clauses.csv) separate 31 endpoint checks, 18
conditional cases, seven dependencies, ten exclusions, four registration
matters, one configuration check and the revised cancellation locator.
A literal match can miss neighboring clauses and cannot establish coverage
of a complete section. Tables and requirements phrased without a modal
verb still need manual assessment.

The malformed-datagram run now checks ingress at the server application
before relying on silence. Eleven byte sequences reach that boundary.
The raw peer watches each case for 100 ms. The duplicate NON, confirmable
retry and discovery checks now distinguish actual arrivals and complete
bytes from a matching count or substring. The Observe checks establish
a successful initial response before evaluating refresh or removal.
Delayed responses, reordering and notification loss retain the individual
bounds in the case records.

In the [external exchange](../2026-12-31/replay.csv), aiocoap assembled
two concurrent Block1 bodies of 178 and 173 bytes. The follow-up replayed
the six ACKs into a running MIoT proxy. Delaying the last ACK by 250 ms
left one client pending. Releasing it completed both clients. This uses
two simulations and a UDP peer. A live bridge, independent downstream
token correlation and the Empty ACK remain open. Next, exercise Message
ID reuse, option multiplicity, cache validators and Request-Tag lifetime
across retries and association replacement. Repeat transport-sensitive
checks under DTLS before extending a UDP verdict to that profile.

### MQTT 3.1.1 over TCP

Of 141 printed identifiers, 131 have direct examples. Keep seven exclusions
for the optional assignment of an empty client ID, a broker without
wildcards, four WebSocket rules and the combined-role rule. Retain the
following three as **unsupported**. The current broker has no input that
selects those paths. Adding new policies would change the simulated service.

| Rule | Decision for this profile | Reopen when |
| --- | --- | --- |
| MQTT-3.2.2-6 | Decoded refusals have defined codes 1, 2 or 4. A malformed CONNECT exercises another path. | The broker can refuse a valid CONNECT for a reason with no matching code. |
| MQTT-3.3.5-2 | Connection credentials do not trigger publication authorization. | An accepted client can be denied publication on a particular topic. |
| MQTT-4.8.0-2 | Exhausting outbound packet IDs leaves inbound processing available. | A temporary resource failure can prevent processing an incoming packet. |

The admission fixture covers all 256 Requested QoS octets on one filter,
then varies a second filter after a valid first one. The reviewed matcher
permits a live PUBLISH before SUBACK. After a clean-session boundary it
also permits identical retained copies when QoS drops from 1 to 0.
The read deadlines and exact grants are local choices. Persistence after
a broker restart remains a separate question.

### MQTT 5.0 over TCP

The [statement list](../../mqtt5.csv) contains 251 distinct rules and
one editorial alias. The [topic cross-reference](mqtt5-topics.csv)
reconciles the previous 38 entries and six additions. Of 44 topics, 29
map to statements and 15 address fields or tables only. Of the 251 rules,
51 implemented and two partial rules have example links. The remaining
198 comprise 157 implementation leads, 12 partial rules, 22 excluded
triggers, four outside rules and three unsupported behaviors. Start with
the 12 partial rules lacking examples. Do not count the alias twice.

For both sending roles, the new cases advertise Receive Maximum 1 or 2,
delay acknowledgments and test PUBREL and other control traffic with
publication credit exhausted. The reconnect changes the limit while
resuming the session. Retransmitted publications retain their identifiers
and carry DUP. A sender may choose a smaller positive initial quota.
Other cases check the 30/31-byte outgoing boundary, the local 40/41-byte
receive policy, alias assignment and rebinding, and alias state across a
new connection. The broker omits an expired queued message and reduces
the live message's eight-second expiry to five or six seconds. Exact
disconnect policy and integer rounding require their own qualifications.

### MQTT-SN 1.2 and LwM2M 1.2.2

The MQTT-SN cases compare a partition with normal routing. After missed
pings and two retries the sensor tries the alternative gateway. The
script checks SUBACK correlation and delivery of A then B. Separate
cases insert stale, unmatched and wrong-source PUBACKs, repeat a sleep
request, change its duration and poll buffered traffic. Gateway selection
is a recommendation. Delivery counts and timing are local outcomes.
The connected-gateway test now separates CONNACK from PINGREQ by
200 ms. The keepalive control answers the first retry in one cycle
and waits for the second retry in another. Neither cycle exhausts the
unanswered retry budget.
Exercise delayed replies from the former gateway during a sleep transition
before combining these observations into a recovery verdict.

For LwM2M, read Core §§6.2.1–2 and 6.3.1 alongside Transport §§6.4.3–4,
6.7 and 6.8.1. The UDP cases follow POST to /rd, Created and Location-Path,
the update at the assigned location, two GETs, Content and an absent
resource error. The SenML CBOR case covers the four basic value types
in Core §7.5.7 and RFC 8428. An independent decoder checked the fixed
vector. Registration with a live external server, additional error paths
and transport of that vector in a management exchange remain separate.

## Transport, forwarding and routing

### DTLS

[Endpoint measurements](../../../../../../tests/reports/black-box/61/dtls.csv)
agree across builds. The 1.3 fragmentation case delivered 20 packets
and LossyHandshake delivered 50. For both 1.2 and 1.3 the reconnect
configuration recorded two establishments per endpoint and 19 server
receives. The mixed offer selected the legacy server profile. Count
agreement by itself says little about individual records.

Use RFC 6347 with the legacy record and whole-flight retry fixtures.
Use RFC 9147 with the 1.3 fragment, selective ACK, replay and restart
fixtures. Keep endpoint order, record order, duplicate handling, late
fragments, negotiated extension direction and association replacement
separate. Challenges concerning a shared driver, aggregate byte counts
or a missing header guard limit the corresponding observations. Review
the RFC 9146 connection identifier (CID) exchange separately for 1.2.
Apply RFC 9846 changes to the TLS 1.3 dependency without relabeling
earlier RFC 8446 results. A heartbeat after a path change does not
exercise RFC 9853 Return Routability Check. The protection, certificate
and processing-cost models supply no cryptographic validation.

### IPv6 and 6LoWPAN

Two register entries call for source inspection. The following references
use the reviewed revision under `src/miot/linklayer/lowpan/`.

* **RFC 8505 §5.3.** In `LowpanIpv6NeighbourDiscovery.cc`,
  `registrationScope` retains the interface for link-local addresses
  and normalizes it to −1 for other addresses. The registration authority
  looks up the IPv6 address and its transaction before comparing the
  Registration Ownership Verifier (ROVR) with `sameOwner`. The ROVR
  is not the registration index in those paths. Two addresses sharing
  a verifier provide a useful withdrawal control but cannot establish
  the internal key choice.
* **RFC 8930 §7.** `LowpanFragmentForwarding.cc` calls
  `LowpanLayer::allocateDatagramTag`. With forwarding enabled the initial
  candidate comes from `intrand(65536)`. The other path is sequential.
  `LowpanSelectiveRecovery.cc` uses `intrand(256)` for the smaller space.
  The allocators scan past protected tags, wrap and return no allocation
  when full. This supports a pseudorandom starting point in the forwarding
  profile. Occupied tags can bias the final selection. The recommendation
  does not establish unpredictability from a simulation seed.

Keep both entries classified as implementation evidence. The working
profile retains six explicit gaps.

| Register entry | Profile decision and missing observation |
| --- | --- |
| RFC4944-LEGACY-1 | Use IPHC or no compression. There is no legacy HC1 sender. |
| RFC6282-UDP-2 | Carry the UDP checksum. Elision would need authorization, integrity protection and pre-elision verification. |
| RFC8066-ORDER-1 | Keep unsupported extensions rejected. Ordering requires a sender that can compose ESC and IPHC. |
| RFC8200-MTU-5 | Bound the tested IPv6 send to 1,500 octets including headers. Above that size the profile lacks a destination reassembly-capacity check. |
| RFC8505-ROVR-2 | Compare one verifier namespace. Equal byte strings from distinct recognized namespaces remain untested. |
| RFC8931-FWD-4 | Retry the original ranges. Repartitioning must first address cancellation of the old attempt and assignment of a fresh tag. |

### RPL, Bluetooth LE and HaLow

Retain three partial topics. In the RPL objective function zero case,
the relay migrated at 11.07143707794 s. The child changed next hop at
12.078548520237 s to a reachable parent with lower rank and 24 reports
arrived at the original root. This is one topology and objective function.
It does not establish a general rule for choosing between routing graphs.

In Bluetooth enhanced setup, two Pending responses arrived at 0.763880
and 2.263672 s. Early success opened five channels. Success after the
initial extended timeout, but before a hypothetical restarted deadline,
opened none. The link-loss run continued past both deadlines. The 60 s
timer is a profile choice. Five valid disconnect exchanges preserved both
channel IDs and the signaling Identifier. An unknown destination originally
elicited silence. The corrected endpoint returns Invalid CID, ignores the
known destination with mismatched source and answers the valid pair.
See Bluetooth Core 5.4, Vol 3, Part A §§4.1 and 4.6.

The private HaLow restricted access window produced 24 deliveries for
page 0, association IDs 64–67. Restricting membership to 65–66 admitted
both endpoints and excluded the adjacent stations, giving 12 deliveries.
Page 1 gave zero. This demonstrates membership in the simulated window.
Standard parameter encoding and airtime still need independent checks.

## MAC service and scheduling

Keep IEEE 802.15.4 MLME-SET at named, whole-attribute operations.
The binding has no hierarchical index. A misspelled attribute cannot
exercise the invalid-index result in Table 8-11. Keep IEEE802154-PIB-8
unsupported until indexed operations have a consumer. The [sender
capture results](../../../../../../tests/reports/black-box/61/sender.csv)
supply independent evidence for retransmission counts and sequence
correlation. Repeated ACK records do not distinguish individual emissions.

The TSCH examples cover repeating slotframes, hopping, precedence
and information elements. The new 6P checks inspect both schedules.
A successful three-step ADD produces complementary cells. The responder
queues RC_RESET for a concurrent COUNT in the same direction. Using
different sequence numbers avoids the duplicate rule in RFC 8480
§3.4.6.1. No initiator rollback is inferred from this queue observation. On a failed confirmation
the initiator sees transmission failure. After 383 s and an explicit
responder update, delivering the withheld confirmation leaves both negotiated
sets empty. CLEAR followed by COUNT establishes sequence zero on each
path. This is a service-level state check. Wall-clock timer dispatch
and independent over-the-air agreement still require separate evidence.

## LoRaWAN Class A

Bind TS001-1.0.4 §§3.3, 4.3.1 and 5.2 to RP002-1.0.4 EU863–870
§§2.4.2–3 and 2.4.7, including Table 14. The [13 pairs of runs](lorawan.csv)
share seed set zero. Each row gives both run IDs and log hashes. Attempts
are counter/attempt, downlinks are counter/window/ACK, receiver settings
are window/hertz/data-rate index, and radio starts are seconds/hertz/index.
The extracted fields agree across modes. Blank cells mean no matching
observation in the run.

* At a local return delay of 955 ms, RX1 was used at 2.061696 s,
  868.1 MHz, DR5. One picosecond later the response moved to RX2 at
  3.061696 s, 869.525 MHz, DR0. At 1,955 ms RX2 still worked. One
  picosecond later there was no gateway transmission. These thresholds
  include simulated path delay.
* Retry kept FCntUp at 0 for both attempts. The server saw both and
  the device received ACK with downlink counter 1. NoAck left ACK clear.
  Restart crossed 65,535 to 65,536 in each direction. The second downlink
  appeared at the device in Fresh and was absent in Replay.
* In Settings the device moved from DR5 to DR4. The server received
  command answers `050708030704` and the receiver used DR3 and DR2.
  Fixed and Adaptive deliberately lost the second gateway report. The
  second radio transmission used DR4 and DR5 respectively, but the
  server saw only the first. Backoff started with 128 unanswered uplinks
  and transmitted at DR4. This initial state does not show 128 preceding
  losses.

## Edition decisions and continuation

[All 55 editions without direct rows](editions.csv) have a disposition.
Add 11 to the relevant catalog work, retain 22 subject to a profile
condition, track 12 as dependencies, exclude nine and apply one update.
Start with RFCs 8724 and 9011 for SCHC, 9146 and 9846 for DTLS, and
6206, 6552, 6554 and 6719 for RPL. Split repair, abort and fragment
direction from compression. In RPL distinguish Trickle timing, the
objective functions and source routing. Regional binding in this campaign
does not create a reviewed RP002 register entry.

Prioritize the three challenged standards claims outside direct links.
For dtls-022 separate the local alert policy from rejection of an
invalid record. For dtls-192 start observing before the synchronous probe
call. For radio-017 distinguish an implementation deadline from a maximum
wait. The other 32 open findings are listed individually in the disposition
table. Add missing mandatory cases in the selected roles and repeat the
affected checks before declaring depth. Keep Thread, Matter, Bluetooth
Mesh and cellular results as engineering regressions. Improvements to
common validation belong in `standards-tools`.
