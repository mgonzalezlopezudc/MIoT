# RFC 7668 · selected statements

Read these summaries with the [pinned edition](sources.csv). The [statement table](statements.csv) lists the selected conditions and rules. See the [implementation review](../../../conformance/inspection.md#rfc7668) for model scope.

| Statement | Clause | Force | Condition | Rule |
| --- | --- | --- | --- | --- |
| <a name="rfc7668-setup"></a>rfc7668-setup | 3, 3.1 | Algorithm | Bluetooth LE peers prepare to carry IPv6 | Establish a suitable link before IP traffic. The Internet Protocol Support Profile (IPSP) defines discovery and setup. |
| <a name="rfc7668-mtu"></a>rfc7668-mtu | 3.1 | Recommended | Peers choose the IPv6 link MTU | Use 1280 octets. Larger MTUs are possible. |
| <a name="rfc7668-iid"></a>rfc7668-iid | 3.2.2, Figures 6–7 | Required | Node or border router initializes the interface | Form the link-local address from the connection address by inserting FFFE and preserving all device bits. Keep it throughout the L2CAP channel lifetime. |
| <a name="rfc7668-register"></a>rfc7668-register | 3.2.3 | Required | Node has a non-link-local address | Register it with the border router using Neighbor Solicitation with an Address Registration Option and process the Neighbor Advertisement. Exclude link-local addresses from registration. |
| <a name="rfc7668-context"></a>rfc7668-context | 3.2.4 | Required | Border router advertises a prefix for stateless address configuration | Supply a matching 6LoWPAN Context Option for each such prefix. |
| <a name="rfc7668-order"></a>rfc7668-order | 3.1 | Required | Peer sends IPv6 over Bluetooth LE | Use network byte order for IPv6 traffic. |
| <a name="rfc7668-elide"></a>rfc7668-elide | 3.2, 3.2.4 | Required | Node sends a link-local source to the border router | Use RFC 6282 compression with the source address fully elided. |
