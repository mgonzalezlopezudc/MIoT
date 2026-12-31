# RFC 5288 · selected statements

Read these summaries with the [pinned edition](sources.csv). The [statement table](statements.csv) lists the selected conditions and rules. See the [implementation review](../../../conformance/inspection.md#rfc5288) for model scope.

| Statement | Clause | Force | Condition | Rule |
| --- | --- | --- | --- | --- |
| <a name="rfc5288-suite-identifiers"></a>rfc5288-suite-identifiers | 1, 3, 5 | Format | Negotiation uses a suite defined by RFC 5288 | Use the assigned two-octet suite code in the range 0x009c–0x00a7. PSK and elliptic-curve GCM suites have separate assignments. |
| <a name="rfc5288-explicit-nonce"></a>rfc5288-explicit-nonce | 3 | Format | A legacy GCM record uses the RFC 5288 nonce layout | Carry the sender's eight-octet explicit nonce in the record and leave the four-octet salt implicit. |
| <a name="rfc5288-tag-length"></a>rfc5288-tag-length | 3 | Format | A record uses either of the RFC 5288 GCM algorithms | Budget 16 octets for the authentication tag. |
