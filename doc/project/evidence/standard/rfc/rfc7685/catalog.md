# RFC 7685 · selected statements

Read these summaries with the [pinned edition](sources.csv). The [statement table](statements.csv) lists the selected conditions and rules. See the [implementation review](../../../conformance/inspection.md#rfc7685) for model scope.

| Statement | Clause | Force | Condition | Rule |
| --- | --- | --- | --- | --- |
| <a name="rfc7685-padding-no-echo"></a>rfc7685-padding-no-echo | §3 | Required | A server receives a ClientHello with a padding extension. | The server does not echo the padding extension. |
