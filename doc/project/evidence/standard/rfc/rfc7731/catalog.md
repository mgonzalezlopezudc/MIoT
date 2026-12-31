# RFC 7731 · selected statements

Read these summaries with the [pinned edition](sources.csv). The [statement table](statements.csv) lists the selected conditions and rules. See the [implementation review](../../../conformance/inspection.md#rfc7731) for model scope.

| Statement | Clause | Force | Condition | Rule |
| --- | --- | --- | --- | --- |
| <a name="rfc7731-seed"></a>rfc7731-seed | 6.1 | Format | An MPL option of type 0x6d has S equal to zero | Use the IPv6 source as seed identifier and omit explicit seed bytes. The sequence occupies one octet. |
| <a name="rfc7731-duplicates"></a>rfc7731-duplicates | 9.3 | Required | A seed entry exists and the sequence is below MinSequence or already buffered | Discard the MPL data message. |
