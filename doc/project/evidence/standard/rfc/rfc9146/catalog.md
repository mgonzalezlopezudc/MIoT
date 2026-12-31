# RFC 9146 · selected statements

Read these summaries with the [pinned edition](sources.csv). The [statement table](statements.csv) lists the selected conditions and rules. See the [implementation review](../../../conformance/inspection.md#rfc9146) for model scope.

| Statement | Clause | Force | Condition | Rule |
| --- | --- | --- | --- | --- |
| <a name="rfc9146-offer"></a>rfc9146-offer | 3 | Required | Client offers extension 54 | Encode the identifier the client wants to receive. An empty value still offers to send with an identifier. |
| <a name="rfc9146-send"></a>rfc9146-send | 3, 4 | Required | DTLS 1.2 sender selects the record header | Use outer type 25 for encrypted records with a negotiated nonempty destination identifier. Use the ordinary header for plaintext or an absent or empty directional identifier. |
| <a name="rfc9146-length"></a>rfc9146-length | 3 | Required | Endpoint fixes the length of its own receive identifier | Still support sending identifiers of different peer-selected lengths. |
| <a name="rfc9146-receive"></a>rfc9146-receive | 3 | Required | Ordinary protected record maps by tuple to an association expecting a nonempty identifier | Treat the datagram as invalid. |
| <a name="rfc9146-path"></a>rfc9146-path | 6 | Required | Receiver sees a new source address on an identified record | Do not replace the send address without verification, a newer record in epoch and sequence order, and a strategy for confirming peer reachability. |
