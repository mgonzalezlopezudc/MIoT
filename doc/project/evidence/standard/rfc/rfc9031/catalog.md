# RFC 9031 · selected statements

Read these summaries with the [pinned edition](sources.csv). The [statement table](statements.csv) lists the selected conditions and rules. See the [implementation review](../../../conformance/inspection.md#rfc9031) for model scope.

| Statement | Clause | Force | Condition | Rule |
| --- | --- | --- | --- | --- |
| <a name="rfc9031-post"></a>rfc9031-post | 8.1.1 | Required | Pledge sends the Join Request | Send a confirmable CoAP POST with Proxy-Scheme coap, Uri-Host 6tisch.arpa, path j, OSCORE and a CBOR Join_Request. |
| <a name="rfc9031-proxy"></a>rfc9031-proxy | 7.1, 8.1.1 | Algorithm | Stateless join proxy forwards a Join Request | Forward toward the registrar as a non-confirmable message. |
| <a name="rfc9031-response"></a>rfc9031-response | 8.1.2 | Required | Registrar accepts a join | Send 2.04 Changed carrying a CBOR Configuration object. |
| <a name="rfc9031-network"></a>rfc9031-network | 8.4.1 | Required | Pledge builds a request for any role | Include the network identifier as a byte string. |
| <a name="rfc9031-role"></a>rfc9031-role | 8.4.1 | Required | Registrar receives a request omitting role | Assume role 0, the ordinary 6TiSCH node. |
| <a name="rfc9031-keys"></a>rfc9031-keys | 8.4.2 | Required | Configuration includes a link-layer key set | Include at least one key. The set itself is optional. |
