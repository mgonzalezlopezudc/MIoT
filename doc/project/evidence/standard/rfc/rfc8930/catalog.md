# RFC 8930 · selected topics

Use the [source manifest](sources.csv) to identify the edition. The [edition table](requirements.csv) lists the same entries. Follow a register group to see the reviewed examples and exclusions.

These topics may cover several rules or cite another edition. Check the original clause for conditions, roles and exceptions.

| Identifier | Locator | Topic | Register group |
| --- | --- | --- | --- |
| <a name="rfc8930-fwd-1"></a>RFC8930-FWD-1 | 5 | First-fragment forwarding and state creation are atomic | [rfc8930](../../../../../../tests/STANDARDS.md#rfc8930) |
| <a name="rfc8930-fwd-2"></a>RFC8930-FWD-2 | 5 | Each forwarding hop rewrites the tag using its own namespace | [rfc8930](../../../../../../tests/STANDARDS.md#rfc8930) |
| <a name="rfc8930-fwd-3"></a>RFC8930-FWD-3 | 5 | Later fragments use source-address and tag state. Missing state causes a drop | [rfc8930](../../../../../../tests/STANDARDS.md#rfc8930) |
| <a name="rfc8930-fwd-4"></a>RFC8930-FWD-4 | 5 | The first fragment is transmitted before later fragments | [rfc8930](../../../../../../tests/STANDARDS.md#rfc8930) |
| <a name="rfc8930-gap-1"></a>RFC8930-GAP-1 | 5 | Consecutive fragments are separated to allow progress beyond the next hop and interference domain | [rfc8930](../../../../../../tests/STANDARDS.md#rfc8930) |
| <a name="rfc8930-sec-1"></a>RFC8930-SEC-1 | 7 | A firewall should reassemble and inspect uncompressed IP packets before forwarding fragments | [rfc8930](../../../../../../tests/STANDARDS.md#rfc8930) |
| <a name="rfc8930-sec-2"></a>RFC8930-SEC-2 | 7 | A firewall drops a datagram whose overlapping fragments disagree | [rfc8930](../../../../../../tests/STANDARDS.md#rfc8930) |
| <a name="rfc8930-tag-1"></a>RFC8930-TAG-1 | 7 | Tags should be assigned pseudorandomly to reduce prediction attacks | [rfc8930](../../../../../../tests/STANDARDS.md#rfc8930) |
| <a name="rfc8930-vrb-1"></a>RFC8930-VRB-1 | 7 | VRB allocation is capacity-bounded and old VRBs expire on a timer | [rfc8930](../../../../../../tests/STANDARDS.md#rfc8930) |
