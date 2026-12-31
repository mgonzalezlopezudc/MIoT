# RFC 9176 · selected statements

Read these summaries with the [pinned edition](sources.csv). The [statement table](statements.csv) lists the selected conditions and rules. See the [implementation review](../../../conformance/inspection.md#rfc9176) for model scope.

| Statement | Clause | Force | Condition | Rule |
| --- | --- | --- | --- | --- |
| <a name="rfc9176-create"></a>rfc9176-create | 5 | Required | Directory accepts a CoAP registration | Return 2.01 with a stable Location-Path and no location query or fragment. |
| <a name="rfc9176-attributes"></a>rfc9176-attributes | 5, 9.3.1 | Required | Directory receives an additional registered attribute whose semantics it does not know | Store the key and values as an endpoint attribute for lookup. |
| <a name="rfc9176-lifetime"></a>rfc9176-lifetime | 5, 5.3.1 | Recommended | Registrant omits lifetime | Default to 90000 seconds initially. Reuse the last lifetime on update. |
| <a name="rfc9176-renew"></a>rfc9176-renew | 5.3.1 | Algorithm | Owner successfully updates a registration by empty POST to its location | Refresh the registration and return 2.04 Changed. |
| <a name="rfc9176-base"></a>rfc9176-base | 5.3.1 | Algorithm | Owner supplies a new valid base on update | Use the new base to interpret the original relative links. Retain the prior explicit base if omitted. |
| <a name="rfc9176-expire"></a>rfc9176-expire | 5.3 | Recommended | Registration lifetime expires | Suppress discovery for the expired endpoint. |
| <a name="rfc9176-retain"></a>rfc9176-retain | 5.3 | Recommended | Expired registration has not yet been garbage collected | Keep the location accessible for refresh. Eventual garbage collection is permitted. |
| <a name="rfc9176-delete"></a>rfc9176-delete | 5.3.2 | Algorithm | Owner removes a registration using DELETE | Return 2.02 on success and 4.04 for a nonexistent registration. |
| <a name="rfc9176-filter"></a>rfc9176-filter | 6, 6.2 | Required | Lookup supplies multiple criteria | Return only matches satisfying all criteria and keep endpoint and resource result types distinct. |

## Reviewed topics

Use the [source manifest](sources.csv) to identify the edition. The [edition table](requirements.csv) lists the same entries. Follow a register group to see the reviewed examples and exclusions.

These topics may cover several rules or cite another edition. Check the original clause for conditions, roles and exceptions.

| Identifier | Locator | Topic | Register group |
| --- | --- | --- | --- |
| <a name="rfc9176-base-1"></a>RFC9176-BASE-1 | 5.3.1, 6.1 | Resolve relative targets again on update and preserve absolute targets | [rfc9176](../../../../../../tests/STANDARDS.md#rfc9176) |
| <a name="rfc9176-filter-1"></a>RFC9176-FILTER-1 | RFC 9176 6.2 and RFC 6690 4.1 | Combine an attribute prefix and another criterion in endpoint and resource lookup | [rfc9176](../../../../../../tests/STANDARDS.md#rfc9176) |
| <a name="rfc9176-replace-1"></a>RFC9176-REPLACE-1 | 5, 6.1 | Replace a registration at its stable location and resolve a new link against the requester | [rfc9176](../../../../../../tests/STANDARDS.md#rfc9176) |
| <a name="rfc9176-types-1"></a>RFC9176-TYPES-1 | 5, 5.3.1, 6.2, 6.4, 9.3.1 | Expose repeated endpoint types and replace values of an updated attribute | [rfc9176](../../../../../../tests/STANDARDS.md#rfc9176) |
