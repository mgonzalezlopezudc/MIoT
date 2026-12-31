# RFC 6282 · selected topics

Use the [source manifest](sources.csv) to identify the edition. The [edition table](requirements.csv) lists the same entries. Follow a register group to see the reviewed examples and exclusions.

These topics may cover several rules or cite another edition. Check the original clause for conditions, roles and exceptions.

| Identifier | Locator | Topic | Register group |
| --- | --- | --- | --- |
| <a name="rfc6282-addr-1"></a>RFC6282-ADDR-1 | 3.2.2 | IID bits that do not match the link-layer mapping cannot be elided | [rfc6282](../../../../../../tests/STANDARDS.md#rfc6282) |
| <a name="rfc6282-addr-2"></a>RFC6282-ADDR-2 | 3.1.1 | Stateless unicast SAM/DAM selects 128, 64, 16 or zero inline address bits | [rfc6282](../../../../../../tests/STANDARDS.md#rfc6282) |
| <a name="rfc6282-addr-3"></a>RFC6282-ADDR-3 | 3.1.1 | Stateful destination address combinations include reserved selectors | [rfc6282](../../../../../../tests/STANDARDS.md#rfc6282) |
| <a name="rfc6282-dispatch-1"></a>RFC6282-DISPATCH-1 | 5 | LOWPAN_IPHC preempts the old ESC value and reserves 0x40 as its replacement | [rfc6282](../../../../../../tests/STANDARDS.md#rfc6282) |
| <a name="rfc6282-frag-1"></a>RFC6282-FRAG-1 | 2 | A header that does not fit in the first RFC 4944 fragment is not compressed | [rfc6282](../../../../../../tests/STANDARDS.md#rfc6282) |
| <a name="rfc6282-iphc-1"></a>RFC6282-IPHC-1 | 3.1.1 | HLIM selects an inline value or the constants 1, 64 and 255 | [rfc6282](../../../../../../tests/STANDARDS.md#rfc6282) |
| <a name="rfc6282-iphc-2"></a>RFC6282-IPHC-2 | 3.1.1 | CID zero omits the extension and uses context zero for context-based compression | [rfc6282](../../../../../../tests/STANDARDS.md#rfc6282) |
| <a name="rfc6282-iphc-3"></a>RFC6282-IPHC-3 | 3.1.1 | CID one places an extension octet immediately after DAM | [rfc6282](../../../../../../tests/STANDARDS.md#rfc6282) |
| <a name="rfc6282-iphc-4"></a>RFC6282-IPHC-4 | 3.1.1 | SAC one and SAM zero encode the unspecified source address | [rfc6282](../../../../../../tests/STANDARDS.md#rfc6282) |
| <a name="rfc6282-iphc-5"></a>RFC6282-IPHC-5 | 3.2 | IPv6 Payload Length is elided and reconstructed from lower-layer information | [rfc6282](../../../../../../tests/STANDARDS.md#rfc6282) |
| <a name="rfc6282-legacy-1"></a>RFC6282-LEGACY-1 | 2 | New implementations should not transmit RFC 4944 HC1-compressed packets | [rfc6282](../../../../../../tests/STANDARDS.md#rfc6282) |
| <a name="rfc6282-mcast-1"></a>RFC6282-MCAST-1 | 3.1.1 | Stateless eight-bit multicast compression reconstructs ff02::00XX | [rfc6282](../../../../../../tests/STANDARDS.md#rfc6282) |
| <a name="rfc6282-mcast-2"></a>RFC6282-MCAST-2 | 3.1.1 | Stateless multicast DAM selects literal, 48-bit, 32-bit or 8-bit forms | [rfc6282](../../../../../../tests/STANDARDS.md#rfc6282) |
| <a name="rfc6282-nh-1"></a>RFC6282-NH-1 | 3.1.1 | NH selects inline Next Header or a LOWPAN_NHC encoding | [rfc6282](../../../../../../tests/STANDARDS.md#rfc6282) |
| <a name="rfc6282-nhc-1"></a>RFC6282-NHC-1 | 4.2 | Decompressed extension headers are padded to a multiple of eight octets | [rfc6282](../../../../../../tests/STANDARDS.md#rfc6282) |
| <a name="rfc6282-nhc-2"></a>RFC6282-NHC-2 | 4.2 | Extension headers exceeding 255 octets after the compressed Length field cannot use LOWPAN_NHC | [rfc6282](../../../../../../tests/STANDARDS.md#rfc6282) |
| <a name="rfc6282-nhc-3"></a>RFC6282-NHC-3 | 4.2 | An encapsulated IPv6 header uses EID seven, NH zero and LOWPAN_IPHC | [rfc6282](../../../../../../tests/STANDARDS.md#rfc6282) |
| <a name="rfc6282-tf-1"></a>RFC6282-TF-1 | 3.1.1 | TF selects four, three, one or zero inline octets for ECN/DSCP and Flow Label | [rfc6282](../../../../../../tests/STANDARDS.md#rfc6282) |
| <a name="rfc6282-udp-1"></a>RFC6282-UDP-1 | 4.3.2 | Checksum elision requires upper-layer authorization under an allowed integrity case | [rfc6282](../../../../../../tests/STANDARDS.md#rfc6282) |
| <a name="rfc6282-udp-2"></a>RFC6282-UDP-2 | 4.3.2 | The compressor verifies the UDP checksum with additional integrity protection in place and drops failures | [rfc6282](../../../../../../tests/STANDARDS.md#rfc6282) |
| <a name="rfc6282-udp-3"></a>RFC6282-UDP-3 | 4.3.2 | The decompressor restores an elided checksum and rejects missing or failed additional integrity protection | [rfc6282](../../../../../../tests/STANDARDS.md#rfc6282) |
| <a name="rfc6282-udp-4"></a>RFC6282-UDP-4 | 4.3.3 | UDP port mode zero carries both ports in full | [rfc6282](../../../../../../tests/STANDARDS.md#rfc6282) |
| <a name="rfc6282-udp-5"></a>RFC6282-UDP-5 | 4.3.3 | UDP port mode one elides the destination port high byte 0xf0 | [rfc6282](../../../../../../tests/STANDARDS.md#rfc6282) |
| <a name="rfc6282-udp-6"></a>RFC6282-UDP-6 | 4.3.3 | UDP port mode two elides the source port high byte 0xf0 | [rfc6282](../../../../../../tests/STANDARDS.md#rfc6282) |
| <a name="rfc6282-udp-7"></a>RFC6282-UDP-7 | 4.3.3 | UDP port mode three elides the common 0xf0b prefix of both ports | [rfc6282](../../../../../../tests/STANDARDS.md#rfc6282) |
| <a name="rfc6282-udp-8"></a>RFC6282-UDP-8 | 4.3.3 | UDP Length is elided and inferred from lower layers | [rfc6282](../../../../../../tests/STANDARDS.md#rfc6282) |
