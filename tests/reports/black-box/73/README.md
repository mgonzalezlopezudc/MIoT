# Review 73 · MQTT broker failures and IPv6 adaptation

**Seven existing topics gained direct examples.** The five new fixtures
ran 11 scenarios in each build. The register now has examples for 621
of 638 topics. Five capabilities remain unsupported and twelve topics
fall outside the selected profiles. The [individual decisions](../../../../doc/project/evidence/conformance/decisions.md)
explain which observations settle the question within a stated scope
and which leave part of it open.

## Broker decisions

The [MQTT 3.1.1 fixture](../../../protocol/mqtt/Mqtt311BrokerFailures.test)
opens eight TCP connections. The first two distinguish a rejected
identifier, which elicits CONNACK code 2, from a configured refusal for
which no return code applies. In the latter case the client sees the
connection close without receiving MQTT bytes. The simulated condition
comes from the broker configuration. A closed socket by itself cannot
identify the reason.

A subscriber then watches all three publication QoS levels. Each
publisher first sends an allowed message and then a denied one on the
same connection. The broker chooses the closure option permitted by
MQTT-3.3.5-2. After each closure the subscriber receives only the
expected ping response during the observation window.

A separate one-shot processing failure closes the connection carrying
a QoS 1 publication. A fresh publication on a clean session receives
PUBACK and the subscriber sees one matching message. Identical message
bytes leave open the possibility of delayed delivery of the original.
The fixture does not exercise persistent-session retransmission.

## Which layer fragments the packet

The [UDP sender](../../../module/Ipv6UdpReassemblyAssurance.test) offers
1452 or 1453 payload bytes. The 40-byte IPv6 and eight-byte UDP headers
bring the totals to 1500 and 1501 bytes. Both exceed the 1280-byte
IPv6 interface MTU. With a configured reassembly bound of 1500, the
sender transmits the smaller packet and reports suppression of the
larger one. Raising only the bound to 1501 permits the larger send.
The probe compares the two IPv6 fragments with the delivered payload.
Radio fragmentation below IPv6 is a separate operation.

The [smaller retry](../../../protocol/6lowpan/Rfc8931SmallerRetry.test)
starts with a single 1280-byte IPv6 packet. A size filter on the first
link drops sequence-zero payloads above 48 bytes. In two runs, four
unsuccessful first fragments precede an old-tag reset and a fresh tag.
The new fragments cover the whole compressed datagram. An old-tag FULL
acknowledgement reaches source ingress before the second new fragment.
The destination sees the original IPv6 bytes with Hop Limit reduced
from 64 to 57, and the UDP application receives 1232 bytes.

These runs configure windows of one and four and a 32768-byte source
budget. With retry disabled or the source budget reduced to 1320 bytes,
the probe observes a reset and one source drop without delivery.
The fixture observes the reset at the sender and leaves cleanup at
intermediate nodes open.

## What the probes can observe

The [registration fixture](../../../protocol/6lowpan/Rfc8505RegistrationIndex.test)
requests two IPv6 registrations with the same ownership verifier.
A different owner encounters a conflict on the second address both
before and after the withdrawal request for the first. The authority
reports the registered IPv6 address on each observed lookup. All seven
confirmations are compared at the IPv6 upper boundary before checksum
completion. The sequence leaves expiry and actual removal unobserved.

In the [forwarding fixture](../../../protocol/6lowpan/Rfc8930ForwardTags.test)
both outgoing fragments of each datagram carry the expected tag for a
separate reference generator initialized with the same seed. Four
datagrams under each of two seeds give eight matches. The cumulative
draw counts agree at first transmissions and at finish. These runs
do not force collisions or establish the timing of individual draws.

## Reproduction

The [input hashes](inputs.sha256) identify the changes and harness
used with MIoT `87f6b8e4`, OMNeT++ 6.5.0 and INET 4.8.0. The
[checks](checks.csv) and [16 regression fixtures](regressions.csv)
record debug and release outcomes. The [independent reviews](reviews.csv)
cover each new fixture and the [register changes](requirements.csv).
The [claims](claims.csv) distinguish standards examples from local
controls. Run the new checks from the repository root after configuring
the build environment.

```bash
for mode in debug release; do
    make MODE="$mode"
    MODE="$mode" tests/run-test tests/protocol/mqtt/Mqtt311BrokerFailures.test \
        tests/module/Ipv6UdpReassemblyAssurance.test \
        tests/protocol/6lowpan/Rfc8505RegistrationIndex.test \
        tests/protocol/6lowpan/Rfc8930ForwardTags.test \
        tests/protocol/6lowpan/Rfc8931SmallerRetry.test
done
```
