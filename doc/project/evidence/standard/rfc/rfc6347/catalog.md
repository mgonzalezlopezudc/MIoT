# RFC 6347 · selected topics

Use the [source manifest](sources.csv) to identify the edition. The [edition table](requirements.csv) lists the same entries. Follow a register group to see the reviewed examples and exclusions.

These topics may cover several rules or cite another edition. Check the original clause for conditions, roles and exceptions.

| Identifier | Locator | Topic | Register group |
| --- | --- | --- | --- |
| <a name="rfc6347-retry-parameters"></a>RFC6347-RETRY-PARAMETERS | 4.2.1 | Echo the cookie and preserve ClientHello parameters after HelloVerifyRequest | [rfc6347](../../../../../../tests/STANDARDS.md#rfc6347) |
| <a name="rfc6347-retry-sequence"></a>RFC6347-RETRY-SEQUENCE | 4.2.2 | Same message sequence in a fresh record on retransmission | [rfc6347](../../../../../../tests/STANDARDS.md#rfc6347) |
| <a name="rfc6347-initial-record"></a>RFC6347-INITIAL-RECORD | RFC 6347 §4.1 | A first OpenSSL handshake record yields the expected content type, wire version, zero epoch and sequence, and 119-byte length. | [rfc6347](../../../../../../tests/STANDARDS.md#rfc6347) |
| <a name="rfc6347-handshake-range"></a>RFC6347-HANDSHAKE-RANGE | RFC 6347 §4.2.2 | A first unfragmented ClientHello header carries message sequence zero and a full range. | [rfc6347](../../../../../../tests/STANDARDS.md#rfc6347) |
