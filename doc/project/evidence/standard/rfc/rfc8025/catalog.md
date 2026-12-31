# RFC 8025 · selected topics

Use the [source manifest](sources.csv) to identify the edition. The [edition table](requirements.csv) lists the same entries. Follow a register group to see the reviewed examples and exclusions.

These topics may cover several rules or cite another edition. Check the original clause for conditions, roles and exceptions.

| Identifier | Locator | Topic | Register group |
| --- | --- | --- | --- |
| <a name="rfc8025-nalp-1"></a>RFC8025-NALP-1 | 4 | NALP is defined only for the first octet of the packet | [rfc8025](../../../../../../tests/STANDARDS.md#rfc8025) |
| <a name="rfc8025-order-1"></a>RFC8025-ORDER-1 | 4 | Mesh headers precede the first page-one paging dispatch | [rfc8025](../../../../../../tests/STANDARDS.md#rfc8025) |
| <a name="rfc8025-order-2"></a>RFC8025-ORDER-2 | 4 | RFC 4944 fragmentation headers precede the first page-one paging dispatch | [rfc8025](../../../../../../tests/STANDARDS.md#rfc8025) |
| <a name="rfc8025-page-1"></a>RFC8025-PAGE-1 | 3 | Paging dispatch uses 1111 followed by the four-bit page number | [rfc8025](../../../../../../tests/STANDARDS.md#rfc8025) |
| <a name="rfc8025-page-2"></a>RFC8025-PAGE-2 | 3 | Each packet starts in the default page-zero parsing context | [rfc8025](../../../../../../tests/STANDARDS.md#rfc8025) |
| <a name="rfc8025-page-3"></a>RFC8025-PAGE-3 | 3 | A selected page stays active until another paging dispatch | [rfc8025](../../../../../../tests/STANDARDS.md#rfc8025) |
| <a name="rfc8025-page-4"></a>RFC8025-PAGE-4 | 4 | Page one retains the LOWPAN_IPHC encodings from page zero | [rfc8025](../../../../../../tests/STANDARDS.md#rfc8025) |
