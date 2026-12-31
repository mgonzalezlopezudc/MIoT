# RFC 8066 · selected topics

Use the [source manifest](sources.csv) to identify the edition. The [edition table](requirements.csv) lists the same entries. Follow a register group to see the reviewed examples and exclusions.

These topics may cover several rules or cite another edition. Check the original clause for conditions, roles and exceptions.

| Identifier | Locator | Topic | Register group |
| --- | --- | --- | --- |
| <a name="rfc8066-esc-1"></a>RFC8066-ESC-1 | 3 | The ESC dispatch octet is 0x40 | [rfc8066](../../../../../../tests/STANDARDS.md#rfc8066) |
| <a name="rfc8066-esc-2"></a>RFC8066-ESC-2 | 3 | The octet immediately after ESC identifies the extension type | [rfc8066](../../../../../../tests/STANDARDS.md#rfc8066) |
| <a name="rfc8066-esc-3"></a>RFC8066-ESC-3 | 3 | Extensions cannot redefine existing ESC extension codes | [rfc8066](../../../../../../tests/STANDARDS.md#rfc8066) |
| <a name="rfc8066-esc-4"></a>RFC8066-ESC-4 | 3 | An extension does not change existing dispatch semantics | [rfc8066](../../../../../../tests/STANDARDS.md#rfc8066) |
| <a name="rfc8066-esc-5"></a>RFC8066-ESC-5 | 3.1 | Processing an unknown EET drops the packet | [rfc8066](../../../../../../tests/STANDARDS.md#rfc8066) |
| <a name="rfc8066-esc-6"></a>RFC8066-ESC-6 | 3.1 | A router should forward an EET-bearing packet when it does not process unknown extension octets | [rfc8066](../../../../../../tests/STANDARDS.md#rfc8066) |
| <a name="rfc8066-order-1"></a>RFC8066-ORDER-1 | 3.2 | ESC dispatches precede LOWPAN_IPHC | [rfc8066](../../../../../../tests/STANDARDS.md#rfc8066) |
