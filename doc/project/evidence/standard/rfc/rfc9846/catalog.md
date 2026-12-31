# RFC 9846 · selected statements

Read these summaries with the [pinned edition](sources.csv). The [statement table](statements.csv) lists the selected conditions and rules. See the [implementation review](../../../conformance/inspection.md#rfc9846) for model scope.

| Statement | Clause | Force | Condition | Rule |
| --- | --- | --- | --- | --- |
| <a name="rfc9846-versions"></a>rfc9846-versions | 1.2, E.5 | Required | TLS endpoints negotiate a version | Exclude TLS 1.0 and 1.1 from negotiation. |
| <a name="rfc9846-share"></a>rfc9846-share | 4.3.8 | Required | Client or server starts a different connection | Do not reuse a key share across connections. |
| <a name="rfc9846-binder"></a>rfc9846-binder | 4.1, 4.3.11.2 | Algorithm | Client constructs a second ClientHello after HelloRetryRequest with a PSK binder | Use the negotiated hash for the synthetic first-message digest even if the PSK hash differs. |
| <a name="rfc9846-hello"></a>rfc9846-hello | 4.2.2 | Format | Client encodes the TLS 1.3 ClientHello extension vector | Use a length of 7 to 65535 octets inclusive. |
| <a name="rfc9846-update"></a>rfc9846-update | 4.7.3 | Required | Sender has requested a peer KeyUpdate | Wait for a subsequent peer KeyUpdate before sending another update_requested message. |
| <a name="rfc9846-limit"></a>rfc9846-limit | 5.5 | Required | Sender approaches the usage limit for one set of traffic keys | Update keys or close before reaching the limit. Early data cannot use KeyUpdate and must stay within its limit. |
| <a name="rfc9846-request"></a>rfc9846-request | 4.4.2 | Format | Server encodes CertificateRequest | The extension vector syntax spans 0 to 65535 octets inclusive. |
| <a name="rfc9846-signature"></a>rfc9846-signature | 4.4.2 | Required | Server sends CertificateRequest under the base specification | Include signature_algorithms even though the extension vector has a zero lower bound. |
| <a name="rfc9846-ticket"></a>rfc9846-ticket | 4.7.1 | Required | Client receives NewSessionTicket without supporting resumption | Silently ignore the ticket. |
| <a name="rfc9846-vector"></a>rfc9846-vector | 4.7.1 | Format | Server encodes NewSessionTicket extensions | The extension vector permits up to 65535 octets including the individual extension headers. |
| <a name="rfc9846-close"></a>rfc9846-close | 6.1 | Required | Sender emits close_notify | Use warning level. |
| <a name="rfc9846-cancel"></a>rfc9846-cancel | 6.1 | Required | Sender emits user_canceled | Follow it with close_notify. |
| <a name="rfc9846-read"></a>rfc9846-read | 6.1 | Recommended | Receiver gets user_canceled | Continue reading until close_notify. Logging is allowed. |
| <a name="rfc9846-generic"></a>rfc9846-generic | 6.2 | Recommended | Sender has a more specific error available | Prefer the specific alert. General_error (117) can conceal details or describe an otherwise unspecified error. |
