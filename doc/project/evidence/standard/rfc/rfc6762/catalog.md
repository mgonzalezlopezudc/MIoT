# RFC 6762 · selected statements

Read these summaries with the [pinned edition](sources.csv). The [statement table](statements.csv) lists the selected conditions and rules. See the [implementation review](../../../conformance/inspection.md#rfc6762) for model scope.

| Statement | Clause | Force | Condition | Rule |
| --- | --- | --- | --- | --- |
| <a name="rfc6762-query"></a>rfc6762-query | 18.2–18.4 | Required | Transmitting a multicast DNS query | Clear QR, OPCODE and AA. |
| <a name="rfc6762-id"></a>rfc6762-id | 18.1 | Required | Handling a multicast DNS response | Send a zero identifier and ignore the identifier on receipt. |

## Reviewed topics

Use the [source manifest](sources.csv) to identify the edition. The [edition table](requirements.csv) lists the same entries. Follow a register group to see the reviewed examples and exclusions.

These topics may cover several rules or cite another edition. Check the original clause for conditions, roles and exceptions.

| Identifier | Locator | Topic | Register group |
| --- | --- | --- | --- |
| <a name="rfc6762-multicast-id"></a>RFC6762-MULTICAST-ID | §18.1 | Send a zero multicast response ID and ignore the received ID | [rfc6762](../../../../../../tests/STANDARDS.md#rfc6762) |
