# Review 60 · Delivery deadlines and radio recovery

A completed transmission can leave the application waiting. The SCHC
echo needed another receive opportunity, the Thread light needed a retry
after reattachment, and a BLE request could time out before it left the
queue. The [delivery lab](../../../../doc/src/users-guide/lab-delivery.rst)
shows how to distinguish these outcomes using the timestamps at both
ends. The following results are from local runs on 31 December 2026.

## Which results apply to which build?

* The starting point was MIoT `9c6a5c5dfc614eb03a7bc69b0d8f50bbcf188641`
  with OMNeT++ 6.5.0 and INET 4.8.0 at
  `d32fbda99f64004f9797f40da6626b1b390cf033` on Linux x86-64.
  All [808 native fixtures](native.csv) passed in debug and release
  on the [original libraries](baseline-libraries.sha256) and again on
  the [rebuilt checkout](libraries.sha256). The unprefixed results
  refer to the rebuilt checkout. The four results on each row share
  the recorded fixture hash.
* The original run was interrupted at 627 and 726 completed invocations,
  and the rebuilt run at 1,150 and 1,217. Fixture and library hashes were checked
  before resuming the missing pairs and after completion. Each recorded
  pass requires a zero exit status, the named fixture pass and an aggregate
  pass. Interrupted attempts contribute no results.
* The revised source is identified by the [input hashes](inputs.sha256)
  alongside the base revision. The [scenario libraries](scenario-libraries.sha256)
  were built in an isolated copy using the same framework. All 25
  scripts selected by `make check-iot`, 20 examples, four LoRaWAN
  checks and the aiocoap replay passed in each mode. The [execution
  table](checks.csv) also records the gallery, DTLS and fault controls
  run on both revisions. A blank cell indicates an unrun mode.
* After rebuilding the main checkout, all eight revised scenario
  scripts passed again in debug and release. The 38 release gallery
  traces matched, and all 16 serialized DTLS cases passed in each
  mode. Release checks detected seven changes to application results,
  seven to test probes and seven to production sources. The release
  assertion control rejected a deliberately incorrect expectation.
* The five smoke scripts remain the default on ordinary pushes and
  pull requests. The two full jobs also install TShark and separately
  replay the CoAP capture with aiocoap 0.4.18. Actionlint 1.7.12
  accepted the workflow. The local run used the same peer installation
  command. Hosted jobs and fresh cache restoration remain unverified.
* The [ten independent reviews](reviews.csv) cover the [32 claims](claims.csv)
  in the revised checks, workflow and register. The
  [requirements table](requirements.csv) retains 583 of 610 entries
  with direct examples. The proxy fixture has a new fingerprint, and
  two partial entries gain related checks. A direct example establishes
  one observed decision under stated conditions. [Review 55](../55/README.md)
  remains the last independent review of the entire inventory.

The updated debug checks also ran against the original shared library.
Four stopped at the expected differences. The BLE checks saw the old
setup deadline and peer identifiers, the RPL trace lacked the parent
change, and the SCHC device sent no extra poll. These comparisons
use the updated scenario inputs and the pre-change binary.

## Measurements and controls

### A large echo has to wait for the next uplink

At DR0 with a 1% band duty limit, a 1280-byte IPv6 packet reached
the far UDP socket at 7036.169 s. The SCHC completion acknowledgment
already occupied the final uplink's Class A opportunity. Without a
new poll, even a 600 s queue entry expired. With the optional poll,
the default 30 s lifetime elapsed before the MAC could transmit again.
With both the poll and 600 s lifetime the application verified the
returned bytes at 9959.065 s. Both settings retain their previous
defaults. The [eight cases](../../../../examples/schc/README.md#return-a-1280-byte-ipv6-packet)
also cover a five-tile repair, a repeated final fragment, concurrent
devices and adjacent upload and reply limits.

A separate release diagnostic isolated the receiver's 2520-byte
limit. A temporary sender allowed 2521 bytes, encoded all 252 numbered
tiles, and put one extra byte and the packet CRC in the last window's
All-1. The receiver returned `ffff` and the application received
nothing. Removing only the combined-size check in that copy yielded
`e0` and one verified UDP delivery. The ordinary sender rejects the
input before transmission. The check limits the joined packet per
session. It does not impose a global memory budget across devices.

### The same request can fail at different stages

In the [Thread and Matter pairs](../../../../examples/matter/continuity.md),
the short retry budget expired at 19.163 s before reattachment at
21.744 s. A later interaction recovered from a stale locator. When
the light had already acted and its reply was suppressed, retransmission
through the new parent produced one command and a final state of on.
An expired service lease prevented the first request entirely. The
eight scenarios used both structured packets and raw bytes. Four altered
traces challenged route identity, retry timing, duplicate handling
and service expiry. Each caused a check to fail.

The [CoAP experiment](../../../../examples/coap/roundtrip.md) replayed
six captured Block1 PUTs through one loopback socket. aiocoap reported
no complete body on the first four, then completed the 178-byte and
173-byte bodies in order. MIoT decoded all six actual responses. The [message hashes](coap.csv)
match between the two build modes.
Altering a token or Block1 option, or withholding a reply, caused
the release probe to fail. The exchange stops at the codec. A running
simulated client has yet to consume the external peer's responses.

### A radio exchange must fit its time and channel

| Case | What changed | Discriminating observation |
| --- | --- | --- |
| [BLE timing](../../../../examples/ble/README.md#negotiate-several-channels-in-one-exchange) | The controller reports the first transmission of the request. The host waits until then to start RTX and match responses. | Under queue pressure a request previously expired at 1.013464 s. It now transmits at 2.263154 s and expires at 3.263154 s. A repeated transmission leaves the first deadline intact. |
| [BLE reconfiguration](../../../check-ble-reconfiguration.py) | The request uses the sender's identifiers. Only the listed enhanced channels change size or close on timeout. The first frame's SDU length is outside the payload limit. | Both probed channels deliver 64 bytes after success. Only the listed channel delivers 65. An ordinary channel opened during enhanced setup delivers after timeout. |
| [RPL](../../../../examples/rpl/README.md#when-the-same-relay-advertises-a-different-root) | A neighbor that advertises a different compatible graph leaves the old parent set immediately. Pinning still constrains the new root. | When the relay changed roots, zero of 24 readings reached the new sink in the starting build. The revised child followed it and delivered all 24 in order. A pinned child detached and delivered none. |
| [HaLow](../../../../examples/access/README.md) | The station accounts for two propagation delays when deciding if the data and ACK fit. | At 12 m the old ACK finished 80.056 ns late with a 5288 µs slot. The station now defers there and succeeds at 5300 µs. Colocated radios finish exactly at 5288 µs. |

The Bluetooth references are [Core 5.4 Vol 3 Part A](https://www.bluetooth.com/wp-content/uploads/Files/Specification/HTML/Core-54/out/en/host/logical-link-control-and-adaptation-protocol-specification.html)
§§3.4.3, 4.27, 6.2 and 7.11. The one-second RTX interval is a local
choice. RPL parent membership and migration follow the distinction in
[RFC 6550 §§8.2.2.1 and 8.2.2.7](https://www.rfc-editor.org/rfc/rfc6550.html#section-8.2.2.1).
The migration run has no surviving parent in the original graph. The
HaLow experiment assumes a fixed reciprocal path and a private beacon.
It leaves the full RPS element and FCS-derived offset in IEEE Std
802.11-2024 §§9.4.2.190 and 10.23.5 outside the tested profile.

### A measured gap remains in the radio budget

The [poll measurements](poll.csv) cover 600 complete cycles across
ten simulated channel-11 runs, with three additional controls. Charge
above sleep averaged 13.95 µC per empty poll, about 21% below
[Nordic's published 17.63 µC](https://devzone.nordicsemi.com/nordic/nordic-blog/b/blog/posts/analyzing-power-consumption-in-thread-sleepy-end-devices).
The [integration method](../../../../examples/energy/calibration/thread-poll.md)
explains the one-second windows, the shorter stock run and sensitivity
to the current assigned during transitions. The next measurement needs
packet-aligned current samples from the same device. The aggregate
comparison supplies no basis for tuning a particular state or predicting
battery life.
