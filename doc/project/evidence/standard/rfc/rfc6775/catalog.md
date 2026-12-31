# RFC 6775 · selected topics

Use the [source manifest](sources.csv) to identify the edition. The [edition table](requirements.csv) lists the same entries. Follow a register group to see the reviewed examples and exclusions.

These topics may cover several rules or cite another edition. Check the original clause for conditions, roles and exceptions.

| Identifier | Locator | Topic | Register group |
| --- | --- | --- | --- |
| <a name="rfc6775-abro-1"></a>RFC6775-ABRO-1 | 8.1.1 | Border routers using multihop distribution include ABRO and increment its version on information changes | [rfc6775](../../../../../../tests/STANDARDS.md#rfc6775) |
| <a name="rfc6775-abro-2"></a>RFC6775-ABRO-2 | 8.1.3 | Routers using RA-based multihop distribution silently ignore advertisements without ABRO | [rfc6775](../../../../../../tests/STANDARDS.md#rfc6775) |
| <a name="rfc6775-aro-1"></a>RFC6775-ARO-1 | 4.1, 6 | An ARO registration includes SLLAO and registers the NS source address | [rfc6775](../../../../../../tests/STANDARDS.md#rfc6775) |
| <a name="rfc6775-aro-2"></a>RFC6775-ARO-2 | 6.5 | A base ARO request with invalid Length or nonzero Status is silently ignored | [rfc6775](../../../../../../tests/STANDARDS.md#rfc6775) |
| <a name="rfc6775-aro-3"></a>RFC6775-ARO-3 | 6.5 | An ARO without SLLAO or with an unspecified NS source is ignored | [rfc6775](../../../../../../tests/STANDARDS.md#rfc6775) |
| <a name="rfc6775-aro-4"></a>RFC6775-ARO-4 | 6.5.1, 5.2 | Conflicting EUI-64 ownership returns duplicate status without modifying the cache | [rfc6775](../../../../../../tests/STANDARDS.md#rfc6775) |
| <a name="rfc6775-aro-5"></a>RFC6775-ARO-5 | 6.5.2, 5.5–5.6 | Base registration errors use the EUI-64-derived link-local destination | [rfc6775](../../../../../../tests/STANDARDS.md#rfc6775) |
| <a name="rfc6775-aro-6"></a>RFC6775-ARO-6 | 6.5.3 | A full cache returns status two when registration requires a new entry | [rfc6775](../../../../../../tests/STANDARDS.md#rfc6775) |
| <a name="rfc6775-aro-7"></a>RFC6775-ARO-7 | 6.5.3 | Zero registration lifetime deletes the existing neighbor entry and elicits an NA | [rfc6775](../../../../../../tests/STANDARDS.md#rfc6775) |
| <a name="rfc6775-aro-8"></a>RFC6775-ARO-8 | 6.5.3 | Expired registration removes the neighbor entry | [rfc6775](../../../../../../tests/STANDARDS.md#rfc6775) |
| <a name="rfc6775-ctx-1"></a>RFC6775-CTX-1 | 4.2 | A 6CO context longer than 64 bits has option Length three | [rfc6775](../../../../../../tests/STANDARDS.md#rfc6775) |
| <a name="rfc6775-ctx-2"></a>RFC6775-CTX-2 | 4.2 | A context with C clear is unavailable for compression but should remain usable for decompression | [rfc6775](../../../../../../tests/STANDARDS.md#rfc6775) |
| <a name="rfc6775-ctx-3"></a>RFC6775-CTX-3 | 4.2 | A zero Valid Lifetime removes a context immediately | [rfc6775](../../../../../../tests/STANDARDS.md#rfc6775) |
| <a name="rfc6775-ctx-4"></a>RFC6775-CTX-4 | 7.2 | Multiple border routers use consistent context information and CIDs | [rfc6775](../../../../../../tests/STANDARDS.md#rfc6775) |
| <a name="rfc6775-host-1"></a>RFC6775-HOST-1 | 5.1 | Hosts do not multicast Neighbor Solicitations | [rfc6775](../../../../../../tests/STANDARDS.md#rfc6775) |
| <a name="rfc6775-host-2"></a>RFC6775-HOST-2 | 5.3 | Router Solicitations include SLLAO and use a specified source address | [rfc6775](../../../../../../tests/STANDARDS.md#rfc6775) |
| <a name="rfc6775-host-3"></a>RFC6775-HOST-3 | 5.4 | Hosts ignore Prefix Information Options with the on-link flag set | [rfc6775](../../../../../../tests/STANDARDS.md#rfc6775) |
| <a name="rfc6775-host-4"></a>RFC6775-HOST-4 | 5.5.1 | Registration NS messages include SLLAO and cannot use the unspecified source address | [rfc6775](../../../../../../tests/STANDARDS.md#rfc6775) |
| <a name="rfc6775-host-5"></a>RFC6775-HOST-5 | 5.5.3 | A duplicate-address result stops use of the address and removes other registrations | [rfc6775](../../../../../../tests/STANDARDS.md#rfc6775) |
| <a name="rfc6775-router-1"></a>RFC6775-ROUTER-1 | 6.1 | Routers do not advertise the on-link flag in PIOs | [rfc6775](../../../../../../tests/STANDARDS.md#rfc6775) |
| <a name="rfc6775-router-2"></a>RFC6775-ROUTER-2 | 6.3 | An RS SLLAO cannot overwrite an existing neighbor entry | [rfc6775](../../../../../../tests/STANDARDS.md#rfc6775) |
| <a name="rfc6775-router-3"></a>RFC6775-ROUTER-3 | 6.3 | Router Advertisements include the router's SLLAO | [rfc6775](../../../../../../tests/STANDARDS.md#rfc6775) |
