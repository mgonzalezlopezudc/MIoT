# RFC 8422 · selected statements

Read these summaries with the [pinned edition](sources.csv). The [statement table](statements.csv) lists the selected conditions and rules. See the [implementation review](../../../conformance/inspection.md#rfc8422) for model scope.

| Statement | Clause | Force | Condition | Rule |
| --- | --- | --- | --- | --- |
| <a name="rfc8422-offered-group"></a>rfc8422-offered-group | 4, 5.1, 5.1.1 | Required | A client lists groups for a new ECC session | Select an ECC suite only when the handshake can respect the listed capabilities. The secp256r1 identifier is 23. |
| <a name="rfc8422-point-formats"></a>rfc8422-point-formats | 5.1.2, 5.2 | Required | The client sends a point-format list while offering a group defined by RFC 8422 | Abort with illegal_parameter if the list lacks uncompressed (0). When selecting an ECC suite in response to a client list, return a list containing 0. |
| <a name="rfc8422-p256-key-exchange"></a>rfc8422-p256-key-exchange | 5.4, 5.4.1, 5.7 | Format | A full ECDHE handshake uses secp256r1 | Encode named_curve (3) and group 23 in ServerKeyExchange. In both key exchanges use a length-prefixed 65-octet point with format byte 4 and two 32-octet coordinates. |

## Reviewed topics

Use the [source manifest](sources.csv) to identify the edition. The [edition table](requirements.csv) lists the same entries. Follow a register group to see the reviewed examples and exclusions.

These topics may cover several rules or cite another edition. Check the original clause for conditions, roles and exceptions.

| Identifier | Locator | Topic | Register group |
| --- | --- | --- | --- |
| <a name="rfc8422-point-format-alert"></a>RFC8422-POINT-FORMAT-ALERT | §§5.1.1–5.1.2 and RFC 5246 §7.2.2 | Reject a group 23 offer with only compressed format 1 | [rfc8422](../../../../../../tests/STANDARDS.md#rfc8422) |
