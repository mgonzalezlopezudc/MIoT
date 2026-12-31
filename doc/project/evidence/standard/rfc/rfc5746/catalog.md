# RFC 5746 · selected statements

Read these summaries with the [pinned edition](sources.csv). The [statement table](statements.csv) lists the selected conditions and rules. See the [implementation review](../../../conformance/inspection.md#rfc5746) for model scope.

| Statement | Clause | Force | Condition | Rule |
| --- | --- | --- | --- | --- |
| <a name="rfc5746-initial-client-signal"></a>rfc5746-initial-client-signal | §§3.2–3.4 | Required | A legacy client implementing the extension starts a full or resumed initial handshake. | ClientHello carries an empty renegotiation_info extension or the renegotiation signaling value 0x00ff. |
| <a name="rfc5746-initial-server-signal"></a>rfc5746-initial-server-signal | §§3.2, 3.6 and 4.3 | Required | A legacy server receives a valid initial ClientHello with an empty renegotiation_info field or the signaling value 0x00ff. | The server sends renegotiation_info with a zero-length renegotiated_connection field even when the server refuses renegotiation. |
| <a name="rfc5746-initial-server-length"></a>rfc5746-initial-server-length | §§3.2 and 3.6 | Required | A legacy server receives an initial ClientHello whose renegotiation_info contains a nonempty renegotiated_connection field. | The server aborts the handshake with a fatal handshake_failure alert. |
| <a name="rfc5746-initial-client-length"></a>rfc5746-initial-client-length | §§3.2 and 3.4 | Required | An initial ServerHello contains a nonempty renegotiated_connection field. | The client aborts the handshake with a fatal handshake_failure alert. |

## Reviewed topics

Use the [source manifest](sources.csv) to identify the edition. The [edition table](requirements.csv) lists the same entries. Follow a register group to see the reviewed examples and exclusions.

These topics may cover several rules or cite another edition. Check the original clause for conditions, roles and exceptions.

| Identifier | Locator | Topic | Register group |
| --- | --- | --- | --- |
| <a name="rfc5746-initial-signal"></a>RFC5746-INITIAL-SIGNAL | §§3.2–3.4 and 3.6 | Signal support on the initial DTLS 1.2 handshake | [rfc5746](../../../../../../tests/STANDARDS.md#rfc5746) |
| <a name="rfc5746-initial-alert"></a>RFC5746-INITIAL-ALERT | §§3.2, 3.4 and 3.6 | Send fatal handshake_failure for a nonempty initial renegotiated_connection | [rfc5746](../../../../../../tests/STANDARDS.md#rfc5746) |
