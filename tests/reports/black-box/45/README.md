# Review 45 · Standards boundaries

All [ten fixtures](native.csv) passed in debug and release. Nine are new.
The tenth adds a four-case run selection to the existing paging test.
The [claim rows](claims.csv) give the exact clauses and the [independent
reviews](reviews.csv) record what each check leaves open.

Of the [604 decisions](requirements.csv), 580 now have at least one
direct example. Seven decisions are new. One previously unverified
decision has a direct check. These counts apply to the selected topics.
They cannot be used to calculate whole-standard coverage.

## How to read the cases

| Input | Observation | Boundary |
| --- | --- | --- |
| MQTT 5.0 | Fourteen non-PUBLISH controls decode with their assigned flags. All 210 alternative nibbles fail. Six valid text inputs and 24 malformed field placements exercise UTF-8. | Decoder errors leave peer disconnect behavior open. |
| MQTT-SN 1.2 | Extended WILLMSG lengths include 5 and 65,535 octets. Each of six valid vectors is also tested one byte short and one byte long. | Network packet sizes can be smaller. |
| CoAP | A six-by-six matrix crosses the extension boundaries for option number differences and lengths. Thirty reserved combinations and a trailing empty payload marker must fail. | Synthetic options check message framing only. |
| DTLS 1.3 | A vector of 4,095 record-number pairs fits the length field. The next pair overflows it. | A real record cannot carry the largest test vector. |
| 6LoWPAN | A receiver discards all 64 NALP prefixes. With that prefix removed, the packet delivers the same octet inside the IPv6 payload. | The observed drop code is local. |
| IEEE 802.15.4 and TSCH | All 256 sequence numbers and 6,144 individual bit errors exercise immediate ACKs. All 8,192 combinations check signed timing correction and acknowledgment status. | A field check cannot measure clock adjustment. |
| 6TiSCH | All 544 combinations of flags, reserved bits and network ID lengths preserve the Join Information fields. | Clearing reserved bits on send is recommended. Ignoring them on receipt is required. |
| Bluetooth LE | For each of 666 two-channel maps and 12 hop increments, the channel selector follows a 37-event cycle. | The test supplies the hop increment. |
| LoRaWAN | Both directions exercise every FOpts length, the two application port endpoints, omitted ports and the port-zero restriction. | Framing leaves MAC command processing and authentication unchecked. |
| LwM2M | A SenML CBOR pack preserves four typed values under two key orders. Truncations and two text versus binary type errors fail. | The paths are synthetic. No server operation runs. |

## Remaining decisions without a direct example

Twelve triggers fall outside the selected profiles. Ten require unsupported
behavior. Two have implementation leads. Independent registrations with
the same verifier can show that the addresses coexist, but cannot reveal
the internal registration index. Similarly, observing different relay
tags cannot establish pseudorandom generation. The register retains
those limits and the relevant model locations. No model code changed.

After building both modes, source `setenv` and run each listed file with
`MODE=debug tests/run-test path` and `MODE=release tests/run-test path`.
Use `make check-python` to validate the register and the review records.
