# RFC 6719 · selected statements

Read these summaries with the [pinned edition](sources.csv). The [statement table](statements.csv) lists the selected conditions and rules. See the [implementation review](../../../conformance/inspection.md#rfc6719) for model scope.

| Statement | Clause | Force | Condition | Rule |
| --- | --- | --- | --- | --- |
| <a name="rfc6719-limit"></a>rfc6719-limit | 3.2.2 | Recommended | Candidate link exceeds MAX_LINK_METRIC | Exclude the link from parent selection. |
| <a name="rfc6719-minimum"></a>rfc6719-minimum | 3.2.2 | Required | Node selects among candidates without a floating-root or hysteresis exception | Choose a lowest-cost path. Equal minima permit a tie breaker. |
| <a name="rfc6719-retain"></a>rfc6719-retain | 3.2.2 (3) | Permitted | Best path improves on the incumbent by less than PARENT_SWITCH_THRESHOLD | The node may retain its current preferred parent. Equality with the threshold gives no such exception. |
| <a name="rfc6719-empty"></a>rfc6719-empty | 3.2.2 (4) | Required | No neighbors are discovered and floating roots are disabled | Have no preferred parent and set the current minimum cost to MAX_PATH_COST. |
