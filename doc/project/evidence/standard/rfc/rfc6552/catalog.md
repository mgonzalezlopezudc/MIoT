# RFC 6552 · selected statements

Read these summaries with the [pinned edition](sources.csv). The [statement table](statements.csv) lists the selected conditions and rules. See the [implementation review](../../../conformance/inspection.md#rfc6552) for model scope.

| Statement | Clause | Force | Condition | Rule |
| --- | --- | --- | --- | --- |
| <a name="rfc6552-step"></a>rfc6552-step | 4.1, 6.3 | Required | OF0 computes a stretched step | Keep the result between 1 and 9 inclusive. |
| <a name="rfc6552-rank"></a>rfc6552-rank | 4.1 | Algorithm | OF0 computes rank through a parent | Add (rank factor × step + stretch) × MinHopRankIncrease to parent rank. |
| <a name="rfc6552-factor"></a>rfc6552-factor | 4.1 | Recommended | Operator configures OF0 | Allow a configurable rank factor across links and peers. |
| <a name="rfc6552-eligible"></a>rfc6552-eligible | 4.2.1 (1) | Required | OF0 considers a parent | Exclude candidates violating RFC 6550 §8 reparenting rules. |
| <a name="rfc6552-tie"></a>rfc6552-tie | 4.2.1 (8–11) | Recommended | Earlier preferences tie under the default policy | Prefer lower resulting rank, then consider optional alternate availability, incumbency and recency in order. Configured policy can vary the order. |
| <a name="rfc6552-backup"></a>rfc6552-backup | 4.2.2 (1–3) | Required | OF0 selects a backup feasible successor | Select a different parent in the same or a later version. In the same version exclude rank above the node’s computed rank. |

## Reviewed topics

Use the [source manifest](sources.csv) to identify the edition. The [edition table](requirements.csv) lists the same entries. Follow a register group to see the reviewed examples and exclusions.

These topics may cover several rules or cite another edition. Check the original clause for conditions, roles and exceptions.

| Identifier | Locator | Topic | Register group |
| --- | --- | --- | --- |
| <a name="rpl-of0-factor"></a>RPL-OF0-FACTOR | RFC 6552 §§4.1, 6.2, 6.3 and 7.1 | Configure the OF0 rank factor on a relay | [rpl](../../../../../../tests/STANDARDS.md#rpl) |
