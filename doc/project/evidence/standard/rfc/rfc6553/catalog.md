# RFC 6553 · selected statements

Read these summaries with the [pinned edition](sources.csv). The [statement table](statements.csv) lists the selected conditions and rules. See the [implementation review](../../../conformance/inspection.md#rfc6553) for model scope.

| Statement | Clause | Force | Condition | Rule |
| --- | --- | --- | --- | --- |
| <a name="rfc6553-header"></a>rfc6553-header | 3 | Format | Carrying the original RPL option without sub-TLVs | Type 0x63 has four data octets containing flags, instance ID and 16-bit SenderRank. |
| <a name="rfc6553-rank"></a>rfc6553-rank | 3 and RFC 6550 §11.2.2.2 | Required | A router detects a rank inconsistency on a packet with Rank-Error already set | Discard the packet and reset the Trickle timer. A first inconsistency sets the flag. |
