# RFC 7390 · selected statements

Read these summaries with the [pinned edition](sources.csv). The [statement table](statements.csv) lists the selected conditions and rules. See the [implementation review](../../../conformance/inspection.md#rfc7390) for model scope.

| Statement | Clause | Force | Condition | Rule |
| --- | --- | --- | --- | --- |
| <a name="rfc7390-non"></a>rfc7390-non | 2.5 | Required | Sending a CoAP request over IP multicast | Use a Non-confirmable message. |
| <a name="rfc7390-suppression"></a>rfc7390-suppression | 2.7 | Recommended | A multicast resource has no useful response to return | Suppress unnecessary replies, including errors. Offer configurable suppression per multicast resource. |
| <a name="rfc7390-leisure"></a>rfc7390-leisure | 2.8 | Recommended | A server responds to an IP multicast request | Delay the response by a random interval within the configured Leisure. |
