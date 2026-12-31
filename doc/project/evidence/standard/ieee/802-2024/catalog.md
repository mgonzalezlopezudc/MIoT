# IEEE Std 802-2024 · selected statements

Read these summaries with the [pinned edition](sources.csv). The [statement table](statements.csv) lists the selected conditions and rules. See the [implementation review](../../../conformance/inspection.md#802-2024) for model scope.

| Statement | Clause | Force | Condition | Rule |
| --- | --- | --- | --- | --- |
| <a name="802-2024-group"></a>802-2024-group | 8.2.2 | Format | Classifying a destination MAC address | The low bit of the first octet distinguishes an individual address (zero) from a group address (one). |
| <a name="802-2024-broadcast"></a>802-2024-broadcast | 8.2.2 | Format | Identifying the all-stations broadcast address | All bits are one. This address is a special case of a group address. |
