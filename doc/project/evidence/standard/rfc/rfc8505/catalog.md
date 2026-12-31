# RFC 8505 · selected topics

Use the [source manifest](sources.csv) to identify the edition. The [edition table](requirements.csv) lists the same entries. Follow a register group to see the reviewed examples and exclusions.

These topics may cover several rules or cite another edition. Check the original clause for conditions, roles and exceptions.

| Identifier | Locator | Topic | Register group |
| --- | --- | --- | --- |
| <a name="rfc8505-addr-1"></a>RFC8505-ADDR-1 | 5.5 | An NS with EARO is a registration only when it also includes SLLAO | [rfc8505](../../../../../../tests/STANDARDS.md#rfc8505) |
| <a name="rfc8505-addr-2"></a>RFC8505-ADDR-2 | 5.5 | Extended registration identifies the registered address in the NS and NA Target Address | [rfc8505](../../../../../../tests/STANDARDS.md#rfc8505) |
| <a name="rfc8505-addr-3"></a>RFC8505-ADDR-3 | 5.6 | The registration source is a link-local address already registered or being registered | [rfc8505](../../../../../../tests/STANDARDS.md#rfc8505) |
| <a name="rfc8505-addr-4"></a>RFC8505-ADDR-4 | 5.6 | Without an existing registered address, the first registration uses a link-local address as source and target | [rfc8505](../../../../../../tests/STANDARDS.md#rfc8505) |
| <a name="rfc8505-cap-1"></a>RFC8505-CAP-1 | 4.3 | An updated router signals EARO support with the 6CIO E flag | [rfc8505](../../../../../../tests/STANDARDS.md#rfc8505) |
| <a name="rfc8505-compat-1"></a>RFC8505-COMPAT-1 | 6 | A node uses base-compatible behavior until the router is known to support the extension | [rfc8505](../../../../../../tests/STANDARDS.md#rfc8505) |
| <a name="rfc8505-compat-2"></a>RFC8505-COMPAT-2 | 6 | An updated router answers both ARO and EARO requests with EARO | [rfc8505](../../../../../../tests/STANDARDS.md#rfc8505) |
| <a name="rfc8505-compat-3"></a>RFC8505-COMPAT-3 | 6.1 | Capability options accompany discovery unless already known, and an RS with 6CIO always elicits RA with 6CIO | [rfc8505](../../../../../../tests/STANDARDS.md#rfc8505) |
| <a name="rfc8505-compat-4"></a>RFC8505-COMPAT-4 | 6.2 | An updated router accepts a valid base-only host registration and uses base DAR/DAC messages | [rfc8505](../../../../../../tests/STANDARDS.md#rfc8505) |
| <a name="rfc8505-compat-5"></a>RFC8505-COMPAT-5 | 6.3 | Registration to a base-only router uses a 64-bit ROVR | [rfc8505](../../../../../../tests/STANDARDS.md#rfc8505) |
| <a name="rfc8505-earo-1"></a>RFC8505-EARO-1 | 5.1 | An EARO carries a TID with T set | [rfc8505](../../../../../../tests/STANDARDS.md#rfc8505) |
| <a name="rfc8505-earo-2"></a>RFC8505-EARO-2 | 5.1 | A host-only registering node sets R to request reachability services | [rfc8505](../../../../../../tests/STANDARDS.md#rfc8505) |
| <a name="rfc8505-earo-3"></a>RFC8505-EARO-3 | 5.1 | EARO is backward compatible with ARO only when option Length is two | [rfc8505](../../../../../../tests/STANDARDS.md#rfc8505) |
| <a name="rfc8505-rovr-1"></a>RFC8505-ROVR-1 | 5.3 | ROVR is scoped to one IPv6 address and cannot correlate different addresses | [rfc8505](../../../../../../tests/STANDARDS.md#rfc8505) |
| <a name="rfc8505-rovr-2"></a>RFC8505-ROVR-2 | 5.3 | Recognized different ROVR namespaces remain distinct even when values match | [rfc8505](../../../../../../tests/STANDARDS.md#rfc8505) |
| <a name="rfc8505-rovr-3"></a>RFC8505-ROVR-3 | 5.3 | ROVR cannot be the registering-node key or registration index | [rfc8505](../../../../../../tests/STANDARDS.md#rfc8505) |
| <a name="rfc8505-state-1"></a>RFC8505-STATE-1 | 5.7 | Renewal is reported by the router to the border router | [rfc8505](../../../../../../tests/STANDARDS.md#rfc8505) |
| <a name="rfc8505-tid-1"></a>RFC8505-TID-1 | 5.2 | Each re-registration increments the transaction identifier | [rfc8505](../../../../../../tests/STANDARDS.md#rfc8505) |
| <a name="rfc8505-tid-2"></a>RFC8505-TID-2 | 5.2 | Parallel registrations of the same transaction use the same TID | [rfc8505](../../../../../../tests/STANDARDS.md#rfc8505) |
