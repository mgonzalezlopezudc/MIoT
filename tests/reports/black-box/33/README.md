# Standards examples and remaining gaps

**478 of 507 catalog entries now have a reviewed example.** The previous
[register](https://github.com/mgonzalezlopezudc/MIoT/blob/fdb16e113e36534451a61eb0c9f7b807f6f0fde2/tests/quality/requirements.csv)
had 207. The [snapshot](requirements.csv) gives a decision for each entry.
An example exercises one condition in a selected profile. It cannot certify
an entire clause or a protocol.

| Group | Entries examined | Newly covered entries | Remaining gaps |
| --- | ---: | ---: | ---: |
| CoAP and its DTLS binding | 14 | 14 | 0 |
| MQTT 3.1.1 | 111 | 101 | 10 |
| IEEE 802.15.4 | 62 | 61 | 1 |
| 6LoWPAN and IPv6 | 105 | 87 | 18 |
| MQTT 5, Bluetooth LE and LoRaWAN | 8 | 8 | 0 |
| **All** | **300** | **271** | **29** |

## Why 29 entries still lack a direct example

The selected profiles exclude 12 entries and lack a capability needed
for another 11. Three entries have partial evidence, two have only
implementation evidence and one remains unverified. In that last case,
the parser returns the same result at two packet positions. We cannot
tell whether the node recognizes NALP (Not a LoWPAN packet) only at the
start of the packet.
See [RFC 8025 §4](https://www.rfc-editor.org/rfc/rfc8025#section-4).

The [register](requirements.csv) explains each decision. Two registrations
can use the same verifier without proving which key a router uses
internally. Similarly, one changed fragment tag does not establish
how the forwarding node chooses its tags. These are the two entries with
implementation evidence only.

The IPv6 findings below account for three partial entries, one missing
capability and limits on three otherwise useful examples. Other gaps
include operations without a modeled trigger, such as a transient broker
capacity failure, and roles outside the profile, such as WebSocket
transport and an IPv6 firewall. See the [standards table](../../../STANDARDS.md)
for individual decisions.

## What changed

- **CoAP and DTLS.** A scripted peer distinguishes exact and prefix
  discovery filters, observes repeated registration and checks which
  notification follows an ACK. Other cases check admission after an
  Empty ACK, block offsets after renegotiation, the default secure port
  and distinct tokens in a run with key updates.
- **MQTT 3.1.1.** Raw TCP probes check refusals, message fields, ordered
  acknowledgements and send deadlines. Scripted subscribers distinguish
  live delivery, retained replay, subscription replacement and session
  takeover. They share the decoder with the model. A retained message can
  arrive before or after SUBACK.
- **IEEE 802.15.4.** The radio checks include power thresholds and ACK
  start times. The MAC cases cover frame admission, indirect retries,
  grants, discovery and synchronization loss. In the beacon loss case,
  the fourth missed beacon and the loss indication must have the same
  timestamp. Their callback order is immaterial.
- **IPv6 over 6LoWPAN.** Separate cases exercise link reassembly, IPv6
  fragmentation, registration, relay state and recovery. The tests keep
  link-layer tags separate from IPv6 fragment identifiers.
- **Selected additional profiles.** [MQTT 5](https://docs.oasis-open.org/mqtt/mqtt/v5.0/os/mqtt-v5.0-os.html) checks credential flags and
  malformed properties. [Bluetooth LE](https://www.bluetooth.com/wp-content/uploads/Files/Specification/HTML/Core-54/out/en/low-energy-controller/link-layer-specification.html) examples cover advertising bytes
  and channel selection across counter rollover. Three [LoRaWAN](https://resources.lora-alliance.org/getting-started-with-lorawan/ts001-1-0-4-lorawan-l2-1-0-4-specification) runs
  compare the gateway bytes with server counters 65,535 through 65,537.
  In the runs without retries, only the confirmed downlink produces
  an ACK on the second uplink. The adaptive data rate case starts with
  63 unanswered uplinks and uses a threshold of 64.

## Three model corrections

Both builds reproduced the first two failures at `fdb16e1` and the third
at `6f32a9e`. Each correction has its own commit.

1. The idle MQTT 3.1.1 client waited **1.004036 s** from CONNECT to
   PINGREQ with a one-second Keep Alive. Waiting for CONNACK consumed
   part of that interval. [MQTT 3.1.1 §3.1.2.10](https://docs.oasis-open.org/mqtt/mqtt/v3.1.1/os/mqtt-v3.1.1-os.html)
   measures the deadline from the previous outgoing packet. Commit
   `c5644b3` uses the last send time. The fixture timestamps application
   signals and does not measure Ethernet serialization.
2. The O-QPSK energy detector returned zero at 3.16227766026838 × 10⁻¹¹ W,
   slightly above −75 dBm. IEEE Std 802.15.4-2024 §§11.2.6 and 13.3.4
   reserve zero for power strictly below the threshold in this profile.
   Commit `6f32a9e` sets a lower limit of one at and above the threshold.
   The [rounding and saturation choices](../../../../doc/project/evidence/model/ieee802154/phy-provider.md)
   remain specific to this model.
3. After a second router reported a duplicate global address, the
   6LoWPAN host queued a withdrawal to the first router but deleted the
   address before IPv6 could encapsulate it. Only four of five expected
   Neighbor Solicitations reached the adaptation layer. Commit `f8a2e3c`
   immediately prevents data use and completes address removal after
   the queued requests at the same simulation time. The fifth solicitation
   now requests a lifetime of zero as required by
   [RFC 6775 §5.5.3](https://www.rfc-editor.org/rfc/rfc6775#section-5.5.3).
   The fixture checks the request and local interface, leaving the remote
   router’s deletion untested.

All three reproducers passed in debug and release after the corrections.

## Limits observed in INET

Five additional IPv6 probes exposed discrepancies in **both builds**.
The first two used temporary variants of
[the native input fixture](../../../module/LowpanNativeFragmentInput.test)
and checked the adaptation output before checking the UDP sink.
The unchanged fixture expects delivery at zero-based steps 0, 1, 6, 7,
8, 9, 14 and 18.

- The first probe repeated the local packet with UDP checksum octets
  46 and 47 zeroed. The sink received it at step 19. This input used
  ordinary UDP with a computed-checksum configuration. There was no
  tunnel exception. See [RFC 8200 §8.1](https://www.rfc-editor.org/rfc/rfc8200#section-8.1).
- The second probe sent IPv6 fragments with identification 0x1234562c
  covering bytes 0–31 and 24–47 of the same UDP datagram. The sink
  received it at step 20 despite the eight-byte overlap.
  [RFC 8200 §4.5](https://www.rfc-editor.org/rfc/rfc8200#section-4.5)
  requires abandonment of that reassembly. This differs from the
  [6LoWPAN rule](https://www.rfc-editor.org/rfc/rfc4944#section-5.3)
  for overlapping adaptation fragments.

Three more probes used [the header fixture](../../../module/LowpanHeaderInput.test)
or the native input setup. The relevant rules appear in
[RFC 8200 §§4 and 4.5](https://www.rfc-editor.org/rfc/rfc8200#section-4).

- For an unknown Next Header, an invalid nonfinal length and a fragment
  ending at 65,536, the three Parameter Problem messages quoted the
  original packets and returned codes 1, 0 and 0. Each Pointer was
  zero. The relevant field offsets were 6, 4 and 42. The direct examples
  check the codes and quotations only.
- An initial fragment containing an eight-byte Destination Options header
  and no following UDP header stopped the simulation at 1.22 s with an
  empty-chunk error. The recommended response is Parameter Problem code 3.
- A matching tail arrived 61 s after a first fragment. No UDP datagram
  arrived. The only Time Exceeded response coincided with the tail at
  62.22 s and used code 0. The recommended code is 1. This observation
  does not establish when the receiver cleared its internal state.

The pinned INET UDP deserializer marks a zero checksum disabled, and the
IPv6 fragment buffer writes replacement ranges. These observations are
separate from the passing inventory. No external dependency was changed.

## What was reviewed and run

The [independent reviews](reviews.csv) cover 33 files with
[182 claims](evidence.csv), including regressions. Reviewers used the
[listed snapshots](affected.csv) with test dependencies at
`fdb16e113e36534451a61eb0c9f7b807f6f0fde2` or the listed companion files.
Each file had its own fresh reviewer. Four direct checks used
`gpt-6.1-terra` at high effort. The other 29 reviews used `gpt-6.2-sol`
at medium effort. The register review also checked
the earlier direct links whose source fingerprints changed.

All [783 native fixtures](native.csv) passed in both builds with the fixture
hashes listed in the inventory. Each recorded invocation reported one pass
and zero failures, errors, expected failures or skips. The inventory includes
15 new fixtures. The main batch included the MQTT and energy corrections. All 122
6LoWPAN fixtures were run again after the host correction.
The run used OMNeT++ 6.5.0 (`ccd51e11a4`) and INET 4.8.0
(`d32fbda99f`, OSG enabled). The 20 example runs and five protocol
checks passed in each build. All 26 application traces matched the replay.
All 16 DTLS scenarios passed in each build with both chunk and serialized
records, for 64 runs in total.

## Negative controls

Temporary copies challenged the checks independently of the model changes.
Examples included an altered discovery attribute, a premature ACK release,
the wrong secure port, a repeated token expectation, reversed subscription
grants, a retained flag on a live Will, a changed fragment offset and
a nonzero withdrawal lifetime. Each failed at the intended observation.
The LoRaWAN checker also rejected altered ACK, counter and ADR traces.
The release probe caught a wrong assertion. The application controls
detected five altered gallery measurements and two DTLS callback sequences
that attributed both endpoints’ events to the same endpoint.

The register checker rejected seven changes to temporary copies. These
used a stale fingerprint, a regression as direct evidence, a missing
historical ID, a changed catalog, an unknown claim, an inconsistent
scope and a duplicate direct and related link. In five representative
files a claim-only edit changed the review fingerprint.

## Repeating a check

From the repository root, source `setenv` and build both modes as in the
[test guide](../../../README.md). To repeat an individual example, run

```bash
MODE=debug tests/run-test tests/protocol/mqtt/Mqtt311FirstPing.test
MODE=release tests/run-test tests/protocol/mqtt/Mqtt311FirstPing.test
python3 tests/validation/lorawan/check_uplinks.py --mode debug
python3 tests/validation/lorawan/check_uplinks.py --mode release
```

The [live standards table](../../../STANDARDS.md) tracks later changes.
