# RFC 768 · selected statements

Read these summaries with the [pinned edition](sources.csv). The [statement table](statements.csv) lists the selected conditions and rules. See the [implementation review](../../../conformance/inspection.md#rfc768) for model scope.

| Statement | Clause | Force | Condition | Rule |
| --- | --- | --- | --- | --- |
| <a name="rfc768-ports"></a>rfc768-ports | Fields (Source Port, Destination Port) | Format | Endpoint sends a UDP datagram | Interpret the destination port in the context of the destination IP address. A meaningful source port identifies the sender and can be used for replies. Use zero if the source port is unused. |
| <a name="rfc768-datagrams"></a>rfc768-datagrams | Introduction, User Interface | Recommended | Application sends or receives via UDP | Provide a send operation for one datagram and a receive operation that returns its data octets with the source address and port. |
| <a name="rfc768-length"></a>rfc768-length | Fields (Length) | Format | UDP datagram header is emitted or reconstructed | Set the length to the sum of the eight-octet UDP header and the data length. |
| <a name="rfc768-checksum"></a>rfc768-checksum | Fields (Checksum) | Algorithm | Sender computes the UDP checksum | Use the ones’ complement checksum of the IP pseudo-header, UDP header and data with padding of an odd final octet. Represent a computed zero as all ones. The original IPv4 format uses a transmitted zero to indicate omission. |
