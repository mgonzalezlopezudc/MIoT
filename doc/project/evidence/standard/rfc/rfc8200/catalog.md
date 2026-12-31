# RFC 8200 · selected topics

Use the [source manifest](sources.csv) to identify the edition. The [edition table](requirements.csv) lists the same entries. Follow a register group to see the reviewed examples and exclusions.

These topics may cover several rules or cite another edition. Check the original clause for conditions, roles and exceptions.

| Identifier | Locator | Topic | Register group |
| --- | --- | --- | --- |
| <a name="rfc8200-cksum-1"></a>RFC8200-CKSUM-1 | 8.1 | The UDP checksum is mandatory over IPv6. A zero checksum is discarded | [rfc8200](../../../../../../tests/STANDARDS.md#rfc8200) |
| <a name="rfc8200-cksum-2"></a>RFC8200-CKSUM-2 | 8.1 | The ICMPv6 checksum covers a pseudo-header | [rfc8200](../../../../../../tests/STANDARDS.md#rfc8200) |
| <a name="rfc8200-dlv-1"></a>RFC8200-DLV-1 | 4 | The destination demultiplexes on the next header field to the upper-layer header | [rfc8200](../../../../../../tests/STANDARDS.md#rfc8200) |
| <a name="rfc8200-ext-1"></a>RFC8200-EXT-1 | 4 | Nodes en route do not process, insert, or delete extension headers | [rfc8200](../../../../../../tests/STANDARDS.md#rfc8200) |
| <a name="rfc8200-ext-2"></a>RFC8200-EXT-2 | 4 | The destination processes extension headers strictly in order | [rfc8200](../../../../../../tests/STANDARDS.md#rfc8200) |
| <a name="rfc8200-ext-3"></a>RFC8200-EXT-3 | 4 | An unrecognized next header should discard the packet with Parameter Problem code 1 | [rfc8200](../../../../../../tests/STANDARDS.md#rfc8200) |
| <a name="rfc8200-frag-1"></a>RFC8200-FRAG-1 | 4.5 | Only source nodes fragment. Routers do not | [rfc8200](../../../../../../tests/STANDARDS.md#rfc8200) |
| <a name="rfc8200-frag-2"></a>RFC8200-FRAG-2 | 4.5 | The identification differs from any recent fragmented packet of the same source and destination | [rfc8200](../../../../../../tests/STANDARDS.md#rfc8200) |
| <a name="rfc8200-frag-3"></a>RFC8200-FRAG-3 | 4.5 | Fragments fit the path MTU. Each but the last is a multiple of 8 octets | [rfc8200](../../../../../../tests/STANDARDS.md#rfc8200) |
| <a name="rfc8200-frag-4"></a>RFC8200-FRAG-4 | 4.5 | First fragment with offset zero, M set and the upper-layer header | [rfc8200](../../../../../../tests/STANDARDS.md#rfc8200) |
| <a name="rfc8200-frag-5"></a>RFC8200-FRAG-5 | 4.5 | Subsequent fragment offsets, identification and final M bit | [rfc8200](../../../../../../tests/STANDARDS.md#rfc8200) |
| <a name="rfc8200-frag-6"></a>RFC8200-FRAG-6 | 4.5 | Fragments of one packet do not overlap | [rfc8200](../../../../../../tests/STANDARDS.md#rfc8200) |
| <a name="rfc8200-hdr-1"></a>RFC8200-HDR-1 | 3 | The version field is 6 | [rfc8200](../../../../../../tests/STANDARDS.md#rfc8200) |
| <a name="rfc8200-hdr-2"></a>RFC8200-HDR-2 | 3 | The payload length counts everything after the IPv6 header, extension headers included | [rfc8200](../../../../../../tests/STANDARDS.md#rfc8200) |
| <a name="rfc8200-hdr-3"></a>RFC8200-HDR-3 | 3 | The next header field names the header that follows | [rfc8200](../../../../../../tests/STANDARDS.md#rfc8200) |
| <a name="rfc8200-hdr-4"></a>RFC8200-HDR-4 | 3 | The source and destination fields carry the originator and the intended recipient | [rfc8200](../../../../../../tests/STANDARDS.md#rfc8200) |
| <a name="rfc8200-hl-1"></a>RFC8200-HL-1 | 3 | Each forwarding node decrements the hop limit by 1 | [rfc8200](../../../../../../tests/STANDARDS.md#rfc8200) |
| <a name="rfc8200-hl-2"></a>RFC8200-HL-2 | 3 | A forwarding node discards a packet whose hop limit was zero or reaches zero | [rfc8200](../../../../../../tests/STANDARDS.md#rfc8200) |
| <a name="rfc8200-hl-3"></a>RFC8200-HL-3 | 3 | The destination should not discard a packet for a hop limit of zero | [rfc8200](../../../../../../tests/STANDARDS.md#rfc8200) |
| <a name="rfc8200-mtu-1"></a>RFC8200-MTU-1 | 5 | Every link has an MTU of at least 1280 octets | [rfc8200](../../../../../../tests/STANDARDS.md#rfc8200) |
| <a name="rfc8200-mtu-2"></a>RFC8200-MTU-2 | 5 | A node accepts packets as large as the MTU of each attached link | [rfc8200](../../../../../../tests/STANDARDS.md#rfc8200) |
| <a name="rfc8200-mtu-3"></a>RFC8200-MTU-3 | 5 | A node should discover the path MTU, or send no more than 1280 octets | [rfc8200](../../../../../../tests/STANDARDS.md#rfc8200) |
| <a name="rfc8200-mtu-4"></a>RFC8200-MTU-4 | 5 | A node accepts a fragmented packet that reassembles to 1500 octets | [rfc8200](../../../../../../tests/STANDARDS.md#rfc8200) |
| <a name="rfc8200-mtu-5"></a>RFC8200-MTU-5 | 5 | Fragmented packets above 1500 octets should not be sent without assurance | [rfc8200](../../../../../../tests/STANDARDS.md#rfc8200) |
| <a name="rfc8200-reasm-1"></a>RFC8200-REASM-1 | 4.5 | A packet is reassembled only from fragments with the same source, destination, and identification | [rfc8200](../../../../../../tests/STANDARDS.md#rfc8200) |
| <a name="rfc8200-reasm-2"></a>RFC8200-REASM-2 | 4.5 | Reassembly order, Fragment header removal and final payload length | [rfc8200](../../../../../../tests/STANDARDS.md#rfc8200) |
| <a name="rfc8200-reasm-3"></a>RFC8200-REASM-3 | 4.5 | Reassembly is abandoned after 60 seconds. Time Exceeded code 1 if the first fragment arrived | [rfc8200](../../../../../../tests/STANDARDS.md#rfc8200) |
| <a name="rfc8200-reasm-4"></a>RFC8200-REASM-4 | 4.5 | A non-final fragment whose length is not a multiple of 8 is discarded, with Parameter Problem code 0 | [rfc8200](../../../../../../tests/STANDARDS.md#rfc8200) |
| <a name="rfc8200-reasm-5"></a>RFC8200-REASM-5 | 4.5 | Overlapping fragments abandon the reassembly | [rfc8200](../../../../../../tests/STANDARDS.md#rfc8200) |
| <a name="rfc8200-reasm-6"></a>RFC8200-REASM-6 | 4.5 | A fragment with offset 0 and M = 0 is processed as a whole packet | [rfc8200](../../../../../../tests/STANDARDS.md#rfc8200) |
| <a name="rfc8200-reasm-7"></a>RFC8200-REASM-7 | 4.5 | A first fragment without the upper-layer header should be discarded with Parameter Problem code 3 | [rfc8200](../../../../../../tests/STANDARDS.md#rfc8200) |
| <a name="rfc8200-reasm-8"></a>RFC8200-REASM-8 | 4.5 | A fragment that would push the reassembled length past 65,535 is discarded, with Parameter Problem code 0 | [rfc8200](../../../../../../tests/STANDARDS.md#rfc8200) |
| <a name="rfc8200-atomic-isolation"></a>RFC8200-ATOMIC-ISOLATION | §4.5 | An atomic fragment with a matching key leaves an unfinished datagram independently deliverable. | [rfc8200](../../../../../../tests/STANDARDS.md#rfc8200) |
