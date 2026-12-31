# RFC 8931 · selected topics

Use the [source manifest](sources.csv) to identify the edition. The [edition table](requirements.csv) lists the same entries. Follow a register group to see the reviewed examples and exclusions.

These topics may cover several rules or cite another edition. Check the original clause for conditions, roles and exceptions.

| Identifier | Locator | Topic | Register group |
| --- | --- | --- | --- |
| <a name="rfc8931-abort-1"></a>RFC8931-ABORT-1 | 6.1.2 | A later fragment without matching VRB elicits an abort acknowledgment | [rfc8931](../../../../../../tests/STANDARDS.md#rfc8931) |
| <a name="rfc8931-abort-2"></a>RFC8931-ABORT-2 | 6.3 | A NULL bitmap aborts transmission, except for the permitted first-fragment alternate-hop retry | [rfc8931](../../../../../../tests/STANDARDS.md#rfc8931) |
| <a name="rfc8931-ack-1"></a>RFC8931-ACK-1 | 6 | An acknowledgment-requested fragment triggers an RFRAG-ACK of received fragments | [rfc8931](../../../../../../tests/STANDARDS.md#rfc8931) |
| <a name="rfc8931-ack-2"></a>RFC8931-ACK-2 | 6 | ARQ use requires X on the last fragment | [rfc8931](../../../../../../tests/STANDARDS.md#rfc8931) |
| <a name="rfc8931-ack-3"></a>RFC8931-ACK-3 | 6.2 | An acknowledgment without reverse-path state is silently dropped | [rfc8931](../../../../../../tests/STANDARDS.md#rfc8931) |
| <a name="rfc8931-arq-1"></a>RFC8931-ARQ-1 | 6 | ARQ uses a retransmission timeout | [rfc8931](../../../../../../tests/STANDARDS.md#rfc8931) |
| <a name="rfc8931-arq-2"></a>RFC8931-ARQ-2 | 6 | All fragments are sent once before retries, and lost fragments are retried oldest first | [rfc8931](../../../../../../tests/STANDARDS.md#rfc8931) |
| <a name="rfc8931-ecn-1"></a>RFC8931-ECN-1 | 6 | The receiver echoes a received ECN mark at most once in the next acknowledgment | [rfc8931](../../../../../../tests/STANDARDS.md#rfc8931) |
| <a name="rfc8931-frag-1"></a>RFC8931-FRAG-1 | 3 | Headers outside the first recoverable fragment are not compressed | [rfc8931](../../../../../../tests/STANDARDS.md#rfc8931) |
| <a name="rfc8931-frag-2"></a>RFC8931-FRAG-2 | 4.1 | Fragment sizes fit the path minimum MTU and the first fragment reserves slack for recompression | [rfc8931](../../../../../../tests/STANDARDS.md#rfc8931) |
| <a name="rfc8931-frag-3"></a>RFC8931-FRAG-3 | 5.1 | Recoverable-fragment sizes and offsets refer to the compressed datagram | [rfc8931](../../../../../../tests/STANDARDS.md#rfc8931) |
| <a name="rfc8931-frag-4"></a>RFC8931-FRAG-4 | 5.1 | Sequence zero identifies the first fragment and its offset field carries datagram size | [rfc8931](../../../../../../tests/STANDARDS.md#rfc8931) |
| <a name="rfc8931-fwd-1"></a>RFC8931-FWD-1 | 4.4 | Changing first-fragment size adjusts the encoded datagram size | [rfc8931](../../../../../../tests/STANDARDS.md#rfc8931) |
| <a name="rfc8931-fwd-2"></a>RFC8931-FWD-2 | 4.4 | The first-fragment size delta is stored and applied to subsequent offsets | [rfc8931](../../../../../../tests/STANDARDS.md#rfc8931) |
| <a name="rfc8931-fwd-3"></a>RFC8931-FWD-3 | 6.1 | The first fragment contains the entire IPv6 header for routing | [rfc8931](../../../../../../tests/STANDARDS.md#rfc8931) |
| <a name="rfc8931-fwd-4"></a>RFC8931-FWD-4 | 6.1 | Retrying a datagram with smaller fragments aborts the original attempt and uses a new tag | [rfc8931](../../../../../../tests/STANDARDS.md#rfc8931) |
| <a name="rfc8931-param-1"></a>RFC8931-PARAM-1 | 7.1 | Window size is between 1 and 32 inclusive | [rfc8931](../../../../../../tests/STANDARDS.md#rfc8931) |
| <a name="rfc8931-param-2"></a>RFC8931-PARAM-2 | 7.1 | Configured protocol parameter bounds are respected | [rfc8931](../../../../../../tests/STANDARDS.md#rfc8931) |
