# RFC 4861 · selected statements

Read these summaries with the [pinned edition](sources.csv). The [statement table](statements.csv) lists the selected conditions and rules. See the [implementation review](../../../conformance/inspection.md#rfc4861) for model scope.

| Statement | Clause | Force | Condition | Rule |
| --- | --- | --- | --- | --- |
| <a name="rfc4861-ra-validation"></a>rfc4861-ra-validation | §6.1.2 | Required | A native host receives a Router Advertisement | Silently discard an advertisement with a source other than a link-local address, Hop Limit other than 255, invalid checksum, nonzero code, ICMP length below 16 octets or an option with zero length. |
| <a name="rfc4861-ns-validation"></a>rfc4861-ns-validation | §7.1.1 | Required | A native node receives a Neighbor Solicitation with unspecified IPv6 source | Require a solicited-node multicast destination and absence of a Source Link-Layer Address option, along with the ordinary Neighbor Solicitation validity checks. |
| <a name="rfc4861-router-lifetime"></a>rfc4861-router-lifetime | §6.3.4 | Algorithm | A host accepts a Router Advertisement | Add or refresh the default router entry from that source when Router Lifetime is nonzero and expire its existing entry immediately when Router Lifetime is zero. |
| <a name="rfc4861-ra-unspecified-parameters"></a>rfc4861-ra-unspecified-parameters | §4.2, §6.3.4 | Required | An accepted Router Advertisement has an unspecified Cur Hop Limit or Retrans Timer | Keep the corresponding host parameter unchanged when the advertised field is zero. |
