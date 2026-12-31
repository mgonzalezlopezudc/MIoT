# RFC 9325 · selected statements

Read these summaries with the [pinned edition](sources.csv). The [statement table](statements.csv) lists the selected conditions and rules. See the [implementation review](../../../conformance/inspection.md#rfc9325) for model scope.

| Statement | Clause | Force | Condition | Rule |
| --- | --- | --- | --- | --- |
| <a name="rfc9325-exclude-1-0"></a>rfc9325-exclude-1-0 | 3.1.2 | Required | An implementation negotiates a DTLS association under the BCP | Exclude DTLS 1.0 from negotiation. |
| <a name="rfc9325-support-1-2"></a>rfc9325-support-1-2 | 3.1.2 | Required | An implementation follows the general DTLS deployment guidance | Support DTLS 1.2. |
| <a name="rfc9325-prefer-1-3"></a>rfc9325-prefer-1-3 | 3.1.2 | Required | DTLS 1.3 is implemented and both peers can negotiate it | Prefer DTLS 1.3 to earlier versions. |
