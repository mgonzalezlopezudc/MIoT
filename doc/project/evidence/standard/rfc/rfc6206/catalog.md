# RFC 6206 · selected statements

Read these summaries with the [pinned edition](sources.csv). The [statement table](statements.csv) lists the selected conditions and rules. See the [implementation review](../../../conformance/inspection.md#rfc6206) for model scope.

| Statement | Clause | Force | Condition | Rule |
| --- | --- | --- | --- | --- |
| <a name="rfc6206-start"></a>rfc6206-start | 4.2 (1) | Algorithm | Node starts Trickle | Choose an interval between the configured minimum and maximum, inclusive. |
| <a name="rfc6206-schedule"></a>rfc6206-schedule | 4.2 (2) | Algorithm | Node begins an interval of length I | Clear the consistency count and choose a random transmission time in [I/2, I). |
| <a name="rfc6206-count"></a>rfc6206-count | 4.2 (3) | Algorithm | Node hears a consistent transmission | Increment the count using the embedding protocol’s consistency definition. |
| <a name="rfc6206-suppress"></a>rfc6206-suppress | 4.2 (4) | Algorithm | Node reaches the transmission time with positive redundancy k | Send exactly when the count is below k. |
| <a name="rfc6206-double"></a>rfc6206-double | 4.2 (5) | Algorithm | Node completes an interval | Double its duration up to the configured upper bound. |
| <a name="rfc6206-reset"></a>rfc6206-reset | 4.2 (6) | Algorithm | Node hears an inconsistency | Above the minimum, restart at the minimum. At the minimum, leave the interval running. External resets are separate. |
