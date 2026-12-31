# RFC 9293 · selected statements

Read these summaries with the [pinned edition](sources.csv). The [statement table](statements.csv) lists the selected conditions and rules. See the [implementation review](../../../conformance/inspection.md#rfc9293) for model scope.

| Statement | Clause | Force | Condition | Rule |
| --- | --- | --- | --- | --- |
| <a name="rfc9293-stream"></a>rfc9293-stream | 2.2, 3.9.1.3 | Required | TCP delivers bytes from one connection in receive buffers | Provide a reliable, in-order byte stream and associate each receive buffer with the specified connection. |
| <a name="rfc9293-split"></a>rfc9293-split | 3.7, 3.9.1.3 | Permitted | TCP delivers part of an application write in a receive buffer | Allow a receive buffer to contain only part of an application message because TCP provides no correspondence between segment, write and read boundaries. |
| <a name="rfc9293-coalescing"></a>rfc9293-coalescing | 3.7, 3.9.1.2 (MAY-16) | Permitted | TCP serves consecutive SEND calls without the PUSH flag | Allow aggregation of bytes from multiple sends and preserve their order without application record boundaries. |
