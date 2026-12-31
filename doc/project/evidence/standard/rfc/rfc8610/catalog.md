# RFC 8610 · selected statements

Read these summaries with the [pinned edition](sources.csv). The [statement table](statements.csv) lists the selected conditions and rules. See the [implementation review](../../../conformance/inspection.md#rfc8610) for model scope.

| Statement | Clause | Force | Condition | Rule |
| --- | --- | --- | --- | --- |
| <a name="rfc8610-array"></a>rfc8610-array | 3.2, 3.4 | Format | Reading an array schema with a single entry marked `1*` | The array contains one or more occurrences of that entry. RFC 8428 §11 uses this notation in its informative SenML pack schema. |
| <a name="rfc8610-map"></a>rfc8610-map | 3.5.3 | Algorithm | Matching a map with distinct literal keys | Match each member against the whole map regardless of the order in which the keys appear. |
