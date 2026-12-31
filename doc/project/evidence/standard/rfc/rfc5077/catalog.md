# RFC 5077 · selected statements

Read these summaries with the [pinned edition](sources.csv). The [statement table](statements.csv) lists the selected conditions and rules. See the [implementation review](../../../conformance/inspection.md#rfc5077) for model scope.

| Statement | Clause | Force | Condition | Rule |
| --- | --- | --- | --- | --- |
| <a name="rfc5077-legacy-ticket-extension"></a>rfc5077-legacy-ticket-extension | §3.2 | Required | A legacy server intends to send a NewSessionTicket message. | It sends a zero-length SessionTicket extension in ServerHello only if the ClientHello included the extension. |
| <a name="rfc5077-legacy-ticket-order"></a>rfc5077-legacy-ticket-order | §3.3 | Required | A legacy server advertises a ticket in ServerHello or a client receives that ticket. | The server sends NewSessionTicket before its ChangeCipherSpec and after verifying the client Finished in a full handshake. The client treats the ticket as valid only after verifying the server Finished. |
| <a name="rfc5077-legacy-ticket-session-id"></a>rfc5077-legacy-ticket-session-id | §3.4 | Required | ClientHello presents a nonempty ticket with a nonempty Session ID. | If accepting the ticket the server echoes the ID. The server must not use that ID to attempt stateful resumption. |
