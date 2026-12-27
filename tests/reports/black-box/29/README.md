# Standards examples and DTLS correction

The reviewed examples below cover individual decisions in specified profiles. A matching result does not certify the protocol.

## Evidence

Each native fixture passed in debug and release. Blank cells denote support files.
The [source hashes and results](affected.csv) identify the tested inputs.
The [claim register](evidence.csv) distinguishes direct examples from local
checks. Each [independent review](reviews.csv) binds the file and its claims.
The reviewers used the listed file snapshots with dependencies from
`13fdfb1725649d9e7e187e04fd71d4e27068e641`, `d0a8b18a184ce96b417385a99a4ad96581eebffb`, `f5efebb521208d8c6320edd755bc03815468dfda` or the listed companion snapshots.

## Negative controls

- `ble-map` rejected `2480}; → 2479};`.
- `coap-reply-types` rejected `reply.messageId == 0x1234 → reply.messageId == 0x1235`.
- `dtls-inner-bytes` rejected `type != 23 → type != 22`.
- `lora-fopts` rejected `bytes.at(8 + size) != 223 → bytes.at(8 + size) != 222`.
- `lowpan-mcast` rejected `B(size - 40) → B(size - 39)`.
- `mqtt311-topic-bytes` rejected `getPayload(0) != 0xf1 → getPayload(0) != 0xf2`.
- `mqtt5-minimum` rejected `check(128, {128, 1}); → check(128, {129, 1});`.
- `radio-unsecured` rejected `pending[0] = 0x51 → pending[0] = 0x41`.

## Model discrepancy closed

[Review 15](../15/README.md) observed alert 110 for both retry inputs.
At `d0a8b18` the revised fixture failed in debug. A pre-shared key offered
by the client is recognized but forbidden in HelloRetryRequest.
[RFC 8446 §4.2](https://www.rfc-editor.org/rfc/rfc8446#section-4.2)
specifies illegal_parameter (47) for that case. The other run injects
an unsolicited extension and expects unsupported_extension (110).
The fixture requires alert emission in both cases.

Commit `6a5961d` separated these cases. Both runs passed in both builds.
The earlier report preserves the original observation. The new inner
content test checks simulated framing only.

## Sources for the added profiles

- [OASIS MQTT 5.0, 7 March 2019](https://docs.oasis-open.org/mqtt/mqtt/v5.0/os/mqtt-v5.0-os.html) §§1.5.5 and 2.1.4 govern the length boundaries.
- [Bluetooth Core 5.4, Vol 6 Part B](https://www.bluetooth.com/wp-content/uploads/Files/Specification/HTML/Core-54/out/en/low-energy-controller/link-layer-specification.html) Table 1.3 and §4.5.8.2 give the channel mapping and selection rules.
- [LoRaWAN L2 TS001-1.0.4](https://resources.lora-alliance.org/getting-started-with-lorawan/ts001-1-0-4-lorawan-l2-1-0-4-specification) §§4.3.1.6 and 4.3.2 define frame options and port placement.

The MQTT 5 control changes the declared length but leaves the body intact.
It fails on inconsistent framing. The positive fixture separately challenges
redundant encodings at the correct body length.
