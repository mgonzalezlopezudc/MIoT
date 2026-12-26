# MIoT black-box review 01

After fixture repairs on 26 December 2026, **751 of 752 debug fixtures
passed**. The remaining failure reproduced a stock INET capture issue.
The reader returned five bytes for a packet with only three bytes in
the capture.

To match a result to the exact fixture, compare its path and SHA-256
with the [native results](native.csv). A blank release or batch count
means the review recorded no result in that column.

## What failed

[Ieee802154Capture_1](../../../unit/Ieee802154Capture_1.test) writes a
five-byte acknowledgement with a capture limit of three bytes. The two
complete-record checks passed. The reader then reported five bytes for
the truncated packet and the byte comparison failed. Later radiotap checks
in that fixture did not execute. Reproduce in a debug build with
`tests/run-test tests/unit/Ieee802154Capture_1.test`.

After the source-only review, inspection of stock INET 4.8.0 confirmed
that its PCAP reader sizes the returned data from the original packet
length. The [historical repair](../../../../doc/project/evidence/model/ieee802154/capture-reader-repair.md)
applied to the earlier source branch. This run used unmodified INET.
The fixture still requires exactly the three captured bytes.

## What the tests establish

Three independent reviewers started from the test sources, configurations,
shared helpers and scripted peers at `9a1b430da8ff1715986009860182eb23ceb78011`.
They grouped related assertions across fixture families. The counts cover selected claims. A single claim can span several
assertions. The review did not cover every protocol requirement or
certify conformance to a standards edition.

| Batch | Files | Claims | Weak |
| --- | ---: | ---: | ---: |
| DTLS | 399 | 399 | 64 |
| 6LoWPAN, MQTT and MQTT-SN | 241 | 241 | 66 |
| IEEE 802.15.4, CoAP and Python checks | 145 | 169 | 27 |
| Total before follow-up | 785 | 809 | 157 |

Each changed fixture and each new test or runner file received a fresh
[per-file review](reviews.csv). The resulting
[register](claims.csv) contained 828 claims for 789 files.
Of these, 672 checked regressions and 156 remained weak. This archived
register was the input to the [standards review](../02/README.md).
Its SHA-256 is
`3e5f0c54c68fde1645d355b76db4ee10cffacf475f6d5618c2f0d31c40e9e2b9`.

### Controls

- The DTLS verifier accepted a duplicate of one endpoint's log entry in
  place of the other endpoint's entry for both Reconnect and Migration.
  Removing the second entry failed. This replay used the original scalar
  exports and modified logs. Counts cannot identify which peer succeeded.
- The port showcase accepted a synthetic nine-byte delivery at 3.1 s
  during the displayed 2–7 s outage. Changing its size to eight bytes
  failed. This exercised scenario analysis in isolation. The separate
  gallery comparison also checks timestamps against the saved replay.
- The slotted deferral fixture printed success in release. An independent
  count at finish showed zero channel assessments and zero completions.
  Moving requests out of assertions and requiring two assessments and
  one completion in both modes closed this gap.
- The invalid ACK configuration batch originally passed with one error
  and one skipped run. With stop-on-error disabled, both configurations
  started and produced two matching errors. The runner now checks the
  ordered starts and diagnostic count. The stderr lines lack run numbers.

## Other fixture repairs

- Updated the constant signal-to-noise-and-interference test source for
  interval queries. The PHY exercise now submits packets in both builds
  and compares the reported lengths with the sent sequence in debug.
- Selected the registered IEEE 802.15.4 dissector for enhanced frames and
  information elements. Enhanced-frame submissions now execute in release.
- Set both IPHC interfaces to the inline Hop Limit of 30 and required a first
  fragment from each radio. Selected the MIoT IPv6 layer for the registration
  requester and supplied INET's netfilter probe to the queued route test.
- Declared the peer completion signal in five MQTT fixtures and one MQTT-SN
  fixture so that debug signal validation could remain enabled.
- Made four implicit run selections explicit. They cover the superframe
  clock drift, managed radio modes and two CoAP seed sweeps.

## Execution scope

Local runs used OMNeT++ 6.5.0 and INET 4.8.0. The debug total combines the
36 selected integration fixtures, 716 other fixtures and focused reruns.
It counts each file once with its final result. Six DTLS invocations
interrupted during runner editing passed on rerun. The full set was run
in stages as the runner evolved. All 98 explicit batches were checked
against the final transcript rules, covering 2,309 starts. These include
two expected initialization failures. The 36 integration fixtures and
18 affected cases also ran through the final runner. Release smoke checks
covered the 17 edited fixtures and the queued route fixture. They cannot
establish debug-only assertions.

Both builds passed all 20 example simulations. In release the 16 DTLS
scenarios passed and all 20 gallery traces matched. The managed example
checker accepted both runs with the 12 selected application scalars.
Scapy 2.8.0 checked both generated legacy capture vectors and all six
sender captures from the slotted retry fixture. See the [run instructions](../../../README.md).
