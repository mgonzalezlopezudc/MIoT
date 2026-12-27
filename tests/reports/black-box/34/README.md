# Packet comparisons, standards examples and model corrections

**571 of 596 catalog entries have a directly reviewed example.** The
[register](requirements.csv) preserves all 507 entries from [review 33](../33/README.md).
It adds 89 and provides direct examples for four previously open IPv6
entries. The denominator counts selected decisions. It excludes the
[standards discovery index](../../../../doc/project/evidence/conformance/README.md),
where a shared clause is only a lead.

The changes cover [25 files](affected.csv) with 122 [claims](evidence.csv).
Each [reviewer](reviews.csv) worked from a pinned test snapshot before
reading the proposed claims. Six direct reviews used Terra High and 19
complex reviews used Sol Medium. The register review checked the source
and claim fingerprints of 446 referenced files. The [native results](native.csv)
cover all 792 fixtures in debug and release. Both runs of every fixture
reported a single pass without skips, expected failures or errors.

## What changed in the models

The input revision was `287a49882e199c65a722681ba206932f395623ae`.
The same final fixtures failed on that model in both builds. The correction
commits change model sources separately from the tests.

* **IPv6 over 6LoWPAN** — [9a3ae43](https://github.com/mgonzalezlopezudc/MIoT/commit/9a3ae43)
  implements the receive behavior in MIoT's IPv6 and ICMPv6 subclasses.
  [LowpanIpv6Errors](../../../module/LowpanIpv6Errors.test) stopped at
  64.02 s on the old model when it attempted to read an empty chunk.
  The first fragment ended after Destination Options without the UDP
  header. The corrected receiver reports Parameter Problem code 3.
  The independent probes in review 33 also found a delivered zero-checksum
  UDP packet, overlap acceptance, missing timeout and incorrect error
  pointers. The fixture checks those cases, late completion and an atomic
  datagram with the same reassembly key and a distinct payload. It compares
  16 inputs, five deliveries, five error quotes and the timeout exactly
  60 seconds after first arrival. See [RFC 8200 §§4.5 and 8.1](https://www.rfc-editor.org/rfc/rfc8200.html#section-4.5)
  and [RFC 4443 §§3.3–3.4](https://www.rfc-editor.org/rfc/rfc4443.html#section-3.3).
  This verifies the MIoT binding on INET 4.8.0. It leaves stock INET
  unchanged. Remote ICMP reception, truncated quotes, all possible extension
  chains and the correctness of nonzero UDP checksums remain untested here.
* **6P requests** — [412a615](https://github.com/mgonzalezlopezudc/MIoT/commit/412a615)
  corrects a second Request from the same neighbor before the original
  Response. [SixTischConcurrentRequest](../../../unit/SixTischConcurrentRequest.test)
  previously observed code 8 at SeqNum 2. It now receives RC_RESET (3),
  verifies the original COUNT transaction, compares the schedule and sends
  a fresh COUNT. [RFC 8480 §3.4.3](https://www.rfc-editor.org/rfc/rfc8480.html#section-3.4.3)
  distinguishes this case from conflicts in the opposite direction.

## What the reference packets establish

The [ten comparisons](peers.csv) cover selected MQTT, CoAP, DTLS, IEEE
802.15.4, UDP compression, Bluetooth, LoRaWAN, RPL, TSCH and 6TiSCH fields.
The [generators](../../../interop/README.md) reproduce the
[packet fingerprints](packets.sha256) apart from the simulator.
A successful external dissection does not establish a working session
between implementations. In particular, the LoRaWAN trailer is a model
marker and the DTLS comparison stops before the ClientHello body.

The Paho capture exposed two incorrect expected MQTT packet identifiers.
The corrected level 5 SUBSCRIBE and UNSUBSCRIBE use 4 and 5. All 22 captured
packets match the fixed vectors. The seven additional packets are manually
constructed. In LoRaWAN, both boundary values of DevNonce have symmetric
octets. Adding 0x1234 let the reviewer distinguish the required order
34 12 from 12 34. TShark also decoded the value as 4660.

The RPL fixtures exercise control fields and sequence arithmetic. The TSCH
checks include slot repetition, hopping, priority and timing information
elements. The 6TiSCH checks include 6P error and allocation paths and
initial MSF cells. These observations leave clock acquisition, changing
radio conditions, long-run scheduling and multi-peer convergence open.
The LwM2M manager observes registration, two Reads and a refresh at the
assigned path. It leaves update-response handling and full object
interoperability open.

## Negative controls

The six revised legacy DTLS fixtures check combined handshake delivery,
records arriving during callback closure, request and response counts
with and without connection IDs, denied probe results and timeout counts.
An exception inside an event filter can be treated as a nonmatch.
For the combined handshake the test saves the result for the first
ClientHello and checks it in a test action.

All 15 temporary release variants below failed at their targeted check or
lost the required protocol success marker. The remaining changed native
fixture, LowpanIpv6Errors, is exercised by five automated mutations.

| Fixture | Deliberately wrong expectation |
| --- | --- |
| MqttPeerPackets | CONNECT Keep Alive 0x0202 instead of 0x0203 |
| Lwm2mPeers | Change the expected response MID from 0x1183 to 0x1182 |
| PeerHeaders | Record length 120 instead of 119 |
| BlePeerPackets | Hop increment one larger |
| LoRaWanPeerPackets | Confirmed delay 14 instead of 15 |
| RplControlProfile | DIO Rank 292 instead of 291 |
| TschProfile | Selected channel 12 instead of 11 |
| SixTischProfile | Change the last octet of the expected ADD Response |
| SixTischConcurrentRequest | Expect the old code 8 |
| Rfc6347Coalesced | Require zero combined records |
| Rfc6347CallbackClose | Expect one arrival |
| Rfc6347Heartbeat and Rfc6347HeartbeatCid | Require two responses |
| Rfc6347HeartbeatPermissions | Forbid a successful permitted client probe |
| Rfc6347HeartbeatTimeout | Expect only two requests |

The [scheduled release job](../../../../.github/workflows/verification.yml)
also runs on full manual dispatch. The [mutation runner](../../../runner/check_mutations.py)
first requires passing originals. Seven temporary faults simulate duplicate
delivery, a wrong identifier, a one-tick timeout error, a malformed pointer,
a missed observation, a failed acknowledgment and an omitted relocation
completion. All seven triggered the specified assertion diagnostic in
two local runs. No mutation survived. Stale substitutions, unrelated
failures and survivors fail the job. The faults alter inputs and observations
in the temporary probes. They do not measure production mutation coverage.

The register checker rejected a stale digest, regression-only direct link,
missing historical ID, changed catalog, unknown ID, scope contradiction
and duplicate link. All 23 Python runner checks passed.

## Remaining decisions

The register lists 12 exclusions, ten unsupported capabilities, two
implementation leads and one unresolved distinction. A black-box run
cannot determine which internal index stores a verifier. A single observed
tag change cannot establish pseudorandom generation. The NALP rule
distinguishes the first octet from an interior one without requiring
separate diagnostic codes. These three entries still lack a decisive
behavioral example. The wider index also identifies work beyond the
selected register, including MQTT 5 re-authentication and session expiry.
