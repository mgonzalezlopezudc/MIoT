# RFC 7925 · selected statements

Read these summaries with the [pinned edition](sources.csv). The [statement table](statements.csv) lists the selected conditions and rules. See the [implementation review](../../../conformance/inspection.md#rfc7925) for model scope.

| Statement | Clause | Force | Condition | Rule |
| --- | --- | --- | --- | --- |
| <a name="rfc7925-psk-suite"></a>rfc7925-psk-suite | 4.2 | Required | A device implements the constrained profile for pre-shared secrets | Support TLS_PSK_WITH_AES_128_CCM_8. |
| <a name="rfc7925-certificate-suite"></a>rfc7925-certificate-suite | 4.4 | Required | A device implements the constrained profile for certificates | Support TLS_ECDHE_ECDSA_WITH_AES_128_CCM_8. |
| <a name="rfc7925-sha256-option"></a>rfc7925-sha256-option | 5 | Required | An ECDHE_ECDSA client wants to select SHA-256 for signatures | Send signature_algorithms listing the acceptable signature and hash combination. The extension is inapplicable to the PSK suite in §4.2. |
