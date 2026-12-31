# RFC 4862 · selected statements

Read these summaries with the [pinned edition](sources.csv). The [statement table](statements.csv) lists the selected conditions and rules. See the [implementation review](../../../conformance/inspection.md#rfc4862) for model scope.

| Statement | Clause | Force | Condition | Rule |
| --- | --- | --- | --- | --- |
| <a name="rfc4862-autonomous-address"></a>rfc4862-autonomous-address | §5.5.3(a)–(d) | Algorithm | The host receives Prefix Information for a new stateless address | Ignore options with the Autonomous flag clear, a link-local prefix, or preferred lifetime exceeding valid lifetime. If valid lifetime is nonzero and the prefix and interface identifier lengths sum to 128, combine them and initialize both lifetimes. |
| <a name="rfc4862-valid-lifetime-update"></a>rfc4862-valid-lifetime-update | §5.5.3(e) | Algorithm | An unauthenticated advertisement updates an existing autonomous address | Always reset the preferred lifetime. Use the advertised valid lifetime if it exceeds two hours or the remaining valid lifetime. Otherwise retain the current deadline if at most two hours remain, or reset the remaining lifetime to two hours. |
| <a name="rfc4862-address-expiry"></a>rfc4862-address-expiry | §5.5.4 | Required | A configured address reaches its preferred or valid lifetime deadline | Continue to accept packets to a deprecated address while it remains valid. Once its valid lifetime expires, do not use it as an outgoing source or recognize it as a local destination. |
| <a name="rfc4862-base-dad"></a>rfc4862-base-dad | §5.4, §§5.4.2–5.4.5 | Required | A unicast address is subject to ordinary IPv6 Duplicate Address Detection | Keep it tentative until the required solicitations and observation complete successfully. A detected duplicate prevents assignment. The procedure excludes anycast and is disabled by a zero transmit count. |
