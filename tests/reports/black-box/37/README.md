# Review 37 · Priority-one corrections

[Qualification 36](../36/README.md) measured 793 passing fixtures in
each build. The independent audit challenged 165 claims in 160 files.
All 18 priority-one findings now have corrected, independently reviewed
evidence. The [14 fixtures](native.csv) passed in debug and release.
These corrections cover the [26 decisions](affected.csv) where every
example had drawn a challenge. The remaining 147 findings await separate
adjudication. The measurements in review 36 describe its original inputs.

One fresh reviewer per file checked the [claims](claims.csv) and
recorded [observations and limits](reviews.csv). A separate review
checked the [register](requirements.csv), including the 81 updated
evidence digests. The set of 597 decisions and the direct links stayed
the same. No simulation model changed.

All 14 [release controls](controls.csv) failed as expected. To reproduce
a control, make the first indicated substitution in a temporary copy
of the fixture at the same relative path and run it in release mode.
The two missing PASS markers show that the full check did not complete.
These controls challenge the test's expectations. They do not measure
how many production defects the suite would detect.

## How to reproduce a correction

Use the [original findings](../36/findings.csv) for the claim IDs.
The source snapshot for comparison is `0613074`. For example, after
building both modes with the [project instructions](../../../../README.md),
exercise the two MQTT cases separately.

```bash
source setenv
for mode in debug release
do
    MODE=$mode tests/run-test tests/protocol/mqtt/MqttSession.test
    MODE=$mode tests/run-test tests/protocol/mqtt/Mqtt311Admission.test
done
```

For `mqtt-037`, the subscriber now compares the topic of each queued message as well as
its payload and QoS. An eight-second simulation limit leaves the full
half-second silence check even at the last permitted reconnect deadline.
For `gk-H-broker-stream`, the admission client closes its TCP socket after DISCONNECT. Error cases
still require a peer-initiated close.

For `radio-061`, the CoAP peer checks the complete four-octet Reset. For `dtls-060`, the DTLS resumption
fixture walks the length-delimited records at each peer so that a single
datagram can carry multiple records. The actual run includes a cookie
challenge and a second ClientHello. It exercises the default packetization.

## 6LoWPAN

| Finding | Disposition |
| --- | --- |
| `gk-J-options-order` | Compare the four raw option-data octets and enclosing Next Header together at each callback. Repeating the Hop-by-Hop data in the Destination callback fails before UDP delivery. The UDP checks also require completions at input positions 0, 1, 2, 3 and 5. |
| `lowpan-071` | Embed a distinct input index in each IPv6 payload. Check the receive gate, full packet and active injection, and require delivery before the next injection. A duplicate cannot cover another input, including a CID pair. |
| `lowpan-003` | Identify each receive probe by cutoff and priority, preserve that priority on the injected frame, and require its expected outcome exactly once at the corresponding cutoff. The claim attributes the deadline settings to the fixture. |
| `gk-J-pio` | Check each address after its RA at the same simulation time, before the next RA. Retain the finish checks and the autonomous /64 address control. RFC 6775 §5.4 covers L=1 and RFC 4862 §5.5.3(d) covers the /63 with the RFC 4944 §6 IID. |
| `gk-J-sllao` | Establish the updated peer's link-local binding, then try the same distinct global Target Address without and with SLLAO. Check the binding and registration response for both phases. An ordinary Neighbor Advertisement without a registration option is permitted. Describe the base comparison by NS source and the updated comparison by NS target. |
| `lowpan-036` | Compare exact 255-octet encoding outside the rejection handler. Only the 256-octet serialization call can satisfy the exception expectation. |

## IEEE 802.15.4

- `gk-I-realignment` checks the complete Coordinator Realignment command in cases 1 and 13. An optional octet may encode channel bits 8–14 as specified in Figure 7-30. Both channel 11 encodings are accepted, and an extension that changes the channel to 267 fails.
- `gk-I-tracking-loss` checks each numbered miss against the corresponding absent RF beacon opportunity in case 35. The last measured parent beacon and the BO 3 interval give independent bounds. Reports of multiple misses before the fourth opportunity fail even if the child has already sent three beacons.
- `radio-018` decodes the RF DATA and corresponding ACK in cases 59–61. A legacy exchange in the same slot fails the version check. The ACK must follow DATA, come from the coordinator toward the original transmitter, carry the same DSN and contain no optional content for this configuration.
- `gk-I-removal` rejects a zero-start descriptor for the removed device grant in all observed beacon constructions after device-initiated removal in case 0, even when the CAP and other descriptors have yet to reflect repacking. The coordinator-initiated control already checks persistence across successive beacon starts.
- `radio-020` requires the idle transmit grant to occupy slots 14–15 at SO 0 in the BO 0, 8 and 9 cases. The existing deadline at active-superframe end now corresponds to the verified grant end. The period is derived from §10.25.7 and the exact callback instant is a model timing check.
- `gk-I-group` clears AR at submission for cases 15 and 16 before the existing address mutator. Both inputs are checked byte-for-byte with independently validated FCS. Both require successful unacknowledged transmission, and only the enabled group receiver delivers the payload. The positive case observes sender confirmation and receiver delivery in either order because a sender with AR clear confirms without waiting for its peer.
- `gk-I-monitor-data` retains the local AR=1 Data Request in case 26 and configures its recipient as a PAN coordinator with management enabled because §10.22.4.1 requires AR=1 and §10.23.1 invokes the processing in §6.6.2. The oracle requires complete FCS-free monitor bytes, a matching Imm-Ack and successful sender confirmation without fixing the order of the monitor and ACK observations. Case 24 separately retains the management-disabled command regression.
- `gk-I-short` applies the same AR=0 probe and independent input validation to case 31. The local short unicast and injected AR broadcast regressions remain separately observable in cases 30 and 17.
