# Qualification 52 · 29 December 2026

**557 of 606 selected requirements retain at least one unchallenged
example.** Reviewers challenged [60 claims](findings.csv) across 58
files. For 24 requirements every direct example drew a challenge, so
those are the first tests to revisit. These counts describe the selected
[register](requirements.csv). They cannot establish compliance with a
whole standard.

All [805 native fixtures](native.csv) passed in debug and release on
[revision `68a1675`](revision.txt). The run covered every file in the
full selection. Each of the 1,610 results matched its reviewed source
hash and passed the runner’s checks for the selected runs.

## Where the evidence is weakest

Start with the 16 priority-one claims in the [findings](findings.csv).
The [coverage table](coverage.csv) follows each claim to every requirement
it supports. A challenge can affect several decisions, and another
example may still support some of them.

| Direct evidence | Requirements | How to read the result |
| --- | ---: | --- |
| Unflagged | 537 | All linked examples survived this review |
| Mixed | 20 | At least one example survived and at least one drew a challenge |
| All flagged | 24 | Every direct example needs another look |
| None | 25 | Twelve outside the profile, ten unsupported, two internal implementation questions and one partial observation |

Three examples show why passing tests can leave a requirement open.

* **MQTT retained messages.** In [the clearing test](../../../protocol/mqtt/MqttRetained.test),
  the broker first replays a retained value and a later subscriber sees
  no such value after an empty publication. MQTT 3.1.1 §3.3.1 permits
  the broker to discard a retained QoS 0 value at any time. It could
  therefore ignore the clear and still pass. Start with a retained QoS 1
  value to isolate the clearing operation. This affects three decisions
  linked to `mqtt-035`.
* **6LoWPAN fragmentation.** [The boundary sweep](../../../protocol/6lowpan/LowpanNativeFragmentBoundaries.test)
  expects the first datagram tag to be zero. RFC 4944 §5.3 specifies how
  the tag advances and wraps but leaves its starting value open. Taking
  the first observed tag as the starting point would let the test check
  progression without rejecting a permitted implementation.
* **CoAP responses.** [The options fixture](../../../protocol/coap/Rfc7252OptionsAndConditions.test)
  allows a matching Reset for the non-confirmable request with message
  ID `0x200C`. A later exchange sends a non-confirmable response with
  an unknown critical option and ID `0x5501`. A permitted Reset for
  that response can reach the peer before the acknowledgment for
  `0x5503` and fail the test. Allow just that matching Reset while
  still requiring the acknowledgment and the later Reset for `0x5502`.

Ten priority-two claims affect requirements that retain another example.
Four priority-three standards claims have no direct link in the register.
The remaining 30 priority-four findings concern regression checks or
their descriptions. Related links remain leads throughout.

## What changed since qualification 47

[Reviews 49](../49/README.md), [50](../50/README.md) and [51](../51/README.md)
followed up on 130 earlier challenges. The [comparison](comparison.csv)
pairs each earlier concern with the evidence in this revision. Of those
IDs, 125 drew no new challenge. Five appeared again, including the CoAP
case above where the concern moved to another exchange. The other 55
findings involve different IDs. Changes in tests, claims and reviewers
limit what the counts alone can tell us about model quality.

## Scope and reproducibility

The [tested revision](https://github.com/mgonzalezlopezudc/MIoT/tree/68a1675f0cb11b485c31409cd32a146971d9d517)
was checked out separately. The [audit](audit.csv) records the source
hash, review fingerprint, reviewer context, observations and limits for
each of 940 files, including helpers, captures, Python checks and CI.
Each of 35 independent reviewers recorded observations before assessing
the assigned [claims](claims.csv). We reconciled all 1,403 IDs and
checked the requirement links against the pinned register. Each challenge
describes a limitation of a test or its interpretation. A model defect
would need separate evidence.

The build used OMNeT++ 6.5.0, INET 4.8.0 at
`d32fbda99f64004f9797f40da6626b1b390cf033`, Clang 21.1.8
and Python 3.14.4. The [runner](../../../run-test) builds fixtures
separately, keeps probe assertions active and checks the selected
runs against the simulator output.

## Scenario and peer results

All [418 recorded checks](scenarios.csv) passed. The table contains 201
debug entries, 206 release entries and 11 external checks. Several entries
summarize multiple runs, and the same scenario may contribute to more
than one check. For instance, each build exercised ten Thread sleepy-child
configurations with structured packets and serialized bytes, including the always-listening
control, poll exhaustion and address reuse. The six showcase families
completed 14 runs per build. The release gallery also matched 38 traces.

The [peer inventory](peers.csv) separates ten offline comparisons from
three loopback exchanges. The reference generators reproduced the
[nine packet digests](../34/packets.sha256). All four regenerated
captures matched byte for byte, and Scapy decoded both MAC vectors.
Mosquitto, Paho, aiocoap and OpenSSL exchanges passed in both builds.
Python owned the sockets, so the exchanges only exercise the protocol
steps listed in the inventory.

The release controls detected seven corrupt application results, seven
[probe faults](../../../runner/check_mutations.py) and seven
[model faults](../../../runner/check_model_mutations.py). A separate
probe evaluated both expressions and rejected an incorrect assertion.
These controls establish sensitivity to the selected faults.
