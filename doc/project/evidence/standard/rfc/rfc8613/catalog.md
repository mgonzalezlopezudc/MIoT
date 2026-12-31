# RFC 8613 · selected statements

Read these summaries with the [pinned edition](sources.csv). The [statement table](statements.csv) lists the selected conditions and rules. See the [implementation review](../../../conformance/inspection.md#rfc8613) for model scope.

| Statement | Clause | Force | Condition | Rule |
| --- | --- | --- | --- | --- |
| <a name="rfc8613-fields"></a>rfc8613-fields | 6.1 | Format | Both kid and kid context flags are set and a Partial IV is present | After the flags, carry the indicated Partial IV bytes, one context length byte, the context and finally the kid. |
| <a name="rfc8613-reserved"></a>rfc8613-reserved | 6.1 | Required | A receiver encounters a nonzero reserved high flag bit in the defined option format | Treat the option as malformed and fail decompression. |
