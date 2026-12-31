# RFC 4443 · selected statements

Read these summaries with the [pinned edition](sources.csv). The [statement table](statements.csv) lists the selected conditions and rules. See the [implementation review](../../../conformance/inspection.md#rfc4443) for model scope.

| Statement | Clause | Force | Condition | Rule |
| --- | --- | --- | --- | --- |
| <a name="rfc4443-quote"></a>rfc4443-quote | §2.4(c) | Required | An ICMPv6 error is generated | Quote as much of the invoking IPv6 packet as fits without exceeding the IPv6 minimum MTU for the entire error packet. |
| <a name="rfc4443-suppress"></a>rfc4443-suppress | §2.4(e) | Required | A router considers an ICMPv6 error in response to a packet | Suppress errors in response to ICMPv6 errors, Redirects, multicast or link broadcasts, or a source that does not identify a single node. The specified Packet Too Big and Parameter Problem Code 2 exceptions apply to multicast and broadcast. |
| <a name="rfc4443-pointer"></a>rfc4443-pointer | §3.4 | Format | An ICMPv6 Parameter Problem reports an erroneous header field | Use Type 4, Code 0 and an octet pointer measured from the start of the invoking IPv6 packet. |
| <a name="rfc4443-hop-limit"></a>rfc4443-hop-limit | §2.4(e)–(f), §3.3 | Required | A router receives Hop Limit zero or decrements Hop Limit to zero in transit | Discard the invoking packet and send Time Exceeded Type 3 Code 0 to its source, subject to the rules for originating errors. |

## Reviewed topics

Use the [source manifest](sources.csv) to identify the edition. The [edition table](requirements.csv) lists the same entries. Follow a register group to see the reviewed examples and exclusions.

These topics may cover several rules or cite another edition. Check the original clause for conditions, roles and exceptions.

| Identifier | Locator | Topic | Register group |
| --- | --- | --- | --- |
| <a name="rpl-rh3-count"></a>RPL-RH3-COUNT | RFC 6554 §4.2 and RFC 4443 §§2.4 and 3.4 | Reject an excessive count and point to Segments Left | [rpl](../../../../../../tests/STANDARDS.md#rpl) |
| <a name="rpl-rh3-loop"></a>RPL-RH3-LOOP | RFC 6554 §4.2 and RFC 4443 §3.4 | Reject separated local aliases in the routing header | [rpl](../../../../../../tests/STANDARDS.md#rpl) |
| <a name="rpl-rh3-broadcast"></a>RPL-RH3-BROADCAST | RFC 4443 §2.4(e.5) | Reject an excessive count tagged as a link-layer broadcast without an observed error | [rpl](../../../../../../tests/STANDARDS.md#rpl) |
| <a name="rpl-rh3-hop"></a>RPL-RH3-HOP | RFC 6554 §4.2 and RFC 4443 §§2.4 and 3.3 | Report expired Hop Limit on a source-routed transit packet | [rpl](../../../../../../tests/STANDARDS.md#rpl) |
