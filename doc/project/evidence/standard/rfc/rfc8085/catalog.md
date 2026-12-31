# RFC 8085 · selected statements

Read these summaries with the [pinned edition](sources.csv). The [statement table](statements.csv) lists the selected conditions and rules. See the [implementation review](../../../conformance/inspection.md#rfc8085) for model scope.

| Statement | Clause | Force | Condition | Rule |
| --- | --- | --- | --- | --- |
| <a name="rfc8085-aggregate"></a>rfc8085-aggregate | 3.1 | Recommended | Application sends UDP without a congestion-controlled transport | Control the aggregate sending rate to a destination host across UDP traffic sources such as multiple sockets. |
| <a name="rfc8085-low-volume-backoff"></a>rfc8085-low-volume-backoff | 3.1.3 | Permitted | Low-volume application can detect loss but cannot reliably estimate RTT | Use a predetermined transmission interval with exponential backoff when a datagram is deemed lost. |
| <a name="rfc8085-size"></a>rfc8085-size | 3.2 | Recommended | UDP application chooses the size of unicast output | Avoid originating IP packets larger than the path MTU. Use path MTU information or discovery where available and apply the effective send MTU guidance when the path MTU is unknown. |
| <a name="rfc8085-headers"></a>rfc8085-headers | 3.2 | Required | Application derives a UDP payload limit from a known path MTU | Subtract the full IP header including options or extensions and the eight-octet UDP header from the path MTU. |
