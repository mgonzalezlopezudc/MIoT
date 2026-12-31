# RFC 6554 · selected statements

Read these summaries with the [pinned edition](sources.csv). The [statement table](statements.csv) lists the selected conditions and rules. See the [implementation review](../../../conformance/inspection.md#rfc6554) for model scope.

| Statement | Clause | Force | Condition | Rule |
| --- | --- | --- | --- | --- |
| <a name="rfc6554-vector"></a>rfc6554-vector | 3, 4.1 | Format | Originator builds a type 3 route | Put the first destination in the IPv6 header and subsequent hops in traversal order in the vector. |
| <a name="rfc6554-compression"></a>rfc6554-compression | 3 | Format | Originator elides prefixes | Use CmprI for intermediate entries and CmprE for the last. Account separately for trailing padding in the extension length. |
| <a name="rfc6554-advance"></a>rfc6554-advance | 4.2 | Algorithm | Router processes a valid unicast segment with hops remaining | Decrement Segments Left and swap the next vector entry with the destination. At zero on entry, continue with the next header. |
| <a name="rfc6554-count"></a>rfc6554-count | 4.2 | Algorithm | Router receives Segments Left greater than the decoded address count | Discard and issue ICMPv6 Parameter Problem code 0 pointing at the count, subject to ICMPv6 error rules. |
| <a name="rfc6554-loop"></a>rfc6554-loop | 4.2 | Required | Router finds two addresses assigned to itself separated by a nonlocal entry | Discard the packet even when the two local addresses differ. |

## Reviewed topics

Use the [source manifest](sources.csv) to identify the edition. The [edition table](requirements.csv) lists the same entries. Follow a register group to see the reviewed examples and exclusions.

These topics may cover several rules or cite another edition. Check the original clause for conditions, roles and exceptions.

| Identifier | Locator | Topic | Register group |
| --- | --- | --- | --- |
| <a name="rpl-rh3-swap"></a>RPL-RH3-SWAP | RFC 6554 §§3 and 4.2 | Advance a compact three-entry type 3 route at counts 1 through 3 | [rpl](../../../../../../tests/STANDARDS.md#rpl) |
| <a name="rpl-rh3-count"></a>RPL-RH3-COUNT | RFC 6554 §4.2 and RFC 4443 §§2.4 and 3.4 | Reject an excessive count and point to Segments Left | [rpl](../../../../../../tests/STANDARDS.md#rpl) |
| <a name="rpl-rh3-loop"></a>RPL-RH3-LOOP | RFC 6554 §4.2 and RFC 4443 §3.4 | Reject separated local aliases in the routing header | [rpl](../../../../../../tests/STANDARDS.md#rpl) |
| <a name="rpl-rh3-hop"></a>RPL-RH3-HOP | RFC 6554 §4.2 and RFC 4443 §§2.4 and 3.3 | Report expired Hop Limit on a source-routed transit packet | [rpl](../../../../../../tests/STANDARDS.md#rpl) |
