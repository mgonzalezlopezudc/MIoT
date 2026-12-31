# RFC 4279 · selected statements

Read these summaries with the [pinned edition](sources.csv). The [statement table](statements.csv) lists the selected conditions and rules. See the [implementation review](../../../conformance/inspection.md#rfc4279) for model scope.

| Statement | Clause | Force | Condition | Rule |
| --- | --- | --- | --- | --- |
| <a name="rfc4279-psk-identity-vector"></a>rfc4279-psk-identity-vector | §2 | Format | A full handshake selects plain PSK key exchange. | ClientKeyExchange carries the PSK identity as an octet vector with a two-octet length. |
| <a name="rfc4279-no-hint-flight"></a>rfc4279-no-hint-flight | §2 | Required | A plain PSK server sends its full handshake flight without an identity hint. | The server omits ServerKeyExchange as well as Certificate and CertificateRequest. |
| <a name="rfc4279-default-hint-policy"></a>rfc4279-default-hint-policy | §5.2 | Required | The client is not using an application profile that defines identity hints. | The client ignores the server's PSK identity hint. |
