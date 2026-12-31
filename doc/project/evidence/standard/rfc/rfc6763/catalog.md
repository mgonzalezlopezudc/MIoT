# RFC 6763 · selected statements

Read these summaries with the [pinned edition](sources.csv). The [statement table](statements.csv) lists the selected conditions and rules. See the [implementation review](../../../conformance/inspection.md#rfc6763) for model scope.

| Statement | Clause | Force | Condition | Rule |
| --- | --- | --- | --- | --- |
| <a name="rfc6763-browse"></a>rfc6763-browse | 4.1 | Format | Enumerating instances of a service in a domain | A PTR question for the service and domain yields zero or more service instance names. |
| <a name="rfc6763-resolve"></a>rfc6763-resolve | 5 | Format | Resolving a discovered service instance | Use SRV for target host and port and TXT for service information under the instance name. |
