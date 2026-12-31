# RFC 4944 · selected topics

Use the [source manifest](sources.csv) to identify the edition. The [edition table](requirements.csv) lists the same entries. Follow a register group to see the reviewed examples and exclusions.

These topics may cover several rules or cite another edition. Check the original clause for conditions, roles and exceptions.

| Identifier | Locator | Topic | Register group |
| --- | --- | --- | --- |
| <a name="rfc4944-addr-1"></a>RFC4944-ADDR-1 | 6 | Stateless autoconfiguration uses a 64-bit prefix | [rfc4944](../../../../../../tests/STANDARDS.md#rfc4944) |
| <a name="rfc4944-dispatch-1"></a>RFC4944-DISPATCH-1 | 5 | Stacked headers follow the prescribed mesh, broadcast, fragmentation order | [rfc4944](../../../../../../tests/STANDARDS.md#rfc4944) |
| <a name="rfc4944-dispatch-2"></a>RFC4944-DISPATCH-2 | 5 | Encapsulation header and dispatch for protocol datagrams | [rfc4944](../../../../../../tests/STANDARDS.md#rfc4944) |
| <a name="rfc4944-frag-1"></a>RFC4944-FRAG-1 | 5.3 | Oversized datagrams use fragmentation, with eight-octet alignment except for the last fragment | [rfc4944](../../../../../../tests/STANDARDS.md#rfc4944) |
| <a name="rfc4944-frag-2"></a>RFC4944-FRAG-2 | 5.3 | Subsequent fragments carry the subsequent-fragment header | [rfc4944](../../../../../../tests/STANDARDS.md#rfc4944) |
| <a name="rfc4944-frag-3"></a>RFC4944-FRAG-3 | 5.3 | The fragment datagram size describes the uncompressed IP packet | [rfc4944](../../../../../../tests/STANDARDS.md#rfc4944) |
| <a name="rfc4944-frag-4"></a>RFC4944-FRAG-4 | 5.3 | All fragments share a tag, incremented for successive datagrams with wrap at 65535 | [rfc4944](../../../../../../tests/STANDARDS.md#rfc4944) |
| <a name="rfc4944-frag-5"></a>RFC4944-FRAG-5 | 5.3 | Subsequent-fragment offsets count eight-octet units from the start of the datagram | [rfc4944](../../../../../../tests/STANDARDS.md#rfc4944) |
| <a name="rfc4944-legacy-1"></a>RFC4944-LEGACY-1 | 10.3.1 | Legacy HC1 carries Hop Limit after the encoding fields | [rfc4944](../../../../../../tests/STANDARDS.md#rfc4944) |
| <a name="rfc4944-link-1"></a>RFC4944-LINK-1 | 2 | IPv6 packets use IEEE 802.15.4 data frames | [rfc4944](../../../../../../tests/STANDARDS.md#rfc4944) |
| <a name="rfc4944-link-2"></a>RFC4944-LINK-2 | 3 | Multicast broadcast frames carry the destination PAN identifier | [rfc4944](../../../../../../tests/STANDARDS.md#rfc4944) |
| <a name="rfc4944-link-3"></a>RFC4944-LINK-3 | 3 | Multicast broadcast frames use short destination address 0xffff | [rfc4944](../../../../../../tests/STANDARDS.md#rfc4944) |
| <a name="rfc4944-mesh-1"></a>RFC4944-MESH-1 | 5.2 | The V bit identifies the originator address width | [rfc4944](../../../../../../tests/STANDARDS.md#rfc4944) |
| <a name="rfc4944-mesh-2"></a>RFC4944-MESH-2 | 5.2 | The F bit identifies the final destination address width | [rfc4944](../../../../../../tests/STANDARDS.md#rfc4944) |
| <a name="rfc4944-mesh-3"></a>RFC4944-MESH-3 | 5.2 | Each forwarder decrements Hops Left and stops forwarding at zero | [rfc4944](../../../../../../tests/STANDARDS.md#rfc4944) |
| <a name="rfc4944-mesh-4"></a>RFC4944-MESH-4 | 11 | Transmission through a mesh forwarder includes originator and ultimate destination addresses | [rfc4944](../../../../../../tests/STANDARDS.md#rfc4944) |
| <a name="rfc4944-mtu-1"></a>RFC4944-MTU-1 | 4 | The IPv6 link MTU is 1280 octets | [rfc4944](../../../../../../tests/STANDARDS.md#rfc4944) |
| <a name="rfc4944-reasm-1"></a>RFC4944-REASM-1 | 5.3 | Reassembly identifies a datagram by source, destination, size and tag | [rfc4944](../../../../../../tests/STANDARDS.md#rfc4944) |
| <a name="rfc4944-reasm-2"></a>RFC4944-REASM-2 | 5.3 | An overlapping fragment with a different size or offset discards accumulated fragments | [rfc4944](../../../../../../tests/STANDARDS.md#rfc4944) |
| <a name="rfc4944-reasm-3"></a>RFC4944-REASM-3 | 5.3 | Incomplete reassembly is discarded on timeout, with a maximum timeout of 60 seconds | [rfc4944](../../../../../../tests/STANDARDS.md#rfc4944) |
