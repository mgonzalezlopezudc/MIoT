# RFC 9011 · selected statements

Read these summaries with the [pinned edition](sources.csv). The [statement table](statements.csv) lists the selected conditions and rules. See the [implementation review](../../../conformance/inspection.md#rfc9011) for model scope.

| Statement | Clause | Force | Condition | Rule |
| --- | --- | --- | --- | --- |
| <a name="rfc9011-ports"></a>rfc9011-ports | 5.1–5.2 | Required | Peers provision SCHC rules | Share the eight-bit RuleID in advance, carry it in FPort and use different fragmentation identifiers for each direction. |
| <a name="rfc9011-numbers"></a>rfc9011-numbers | 5.2 | Recommended | Peers choose interoperable identifiers | Use 20 for uplink fragmentation, 21 for downlink fragmentation and 22 for uncompressed traffic. |
| <a name="rfc9011-support"></a>rfc9011-support | 5.3 | Required | Implementation supports the profile | Provide the specified device interface identifier computation. |
| <a name="rfc9011-use"></a>rfc9011-use | 5.3 | Recommended | Peers select a device interface identifier | Use the specified computation for the device identifier. |
| <a name="rfc9011-shared"></a>rfc9011-shared | 5.3 | Required | Peers use another source of interface identifiers | Use the same device identifier at the compressor and decompressor. |
| <a name="rfc9011-zero"></a>rfc9011-zero | 5.4 | Required | Sender pads a SCHC message | Set every padding bit to zero. |
| <a name="rfc9011-uplink"></a>rfc9011-uplink | 5.6.2 | Format | Device fragments an uplink in ACK-on-Error mode | Use 10-byte regular tiles, 63 tiles per window and at most four windows. |
| <a name="rfc9011-last"></a>rfc9011-last | 5.6.2 | Required | Device places the final tile | Do not deliver that tile through both a regular fragment and All-1 in one session. If included in All-1 it must fit the current budget. |
| <a name="rfc9011-policy"></a>rfc9011-policy | 5.6.2 | Required | Peers select the acknowledgment policy in the rule context | Support both per-window acknowledgment and feedback at the end of all windows. |
| <a name="rfc9011-unicast"></a>rfc9011-unicast | 5.6.3 | Format | Gateway fragments a unicast downlink | Use ACK-Always with one tile per window and a one-bit window number. |
| <a name="rfc9011-device"></a>rfc9011-device | 5.6.3 | Required | Device implements downlink fragmentation | Support multicast reception in No-ACK mode. |
| <a name="rfc9011-gateway"></a>rfc9011-gateway | 5.6.3 | Permitted | Gateway selects multicast capability | Multicast transmission is optional. If implemented, use No-ACK. |
| <a name="rfc9011-regular"></a>rfc9011-regular | 5.6.3.5.1 | Required | Class A device receives All-0 | Send an acknowledgment and retry up to the request limit of eight before aborting if progress stops. |
| <a name="rfc9011-final"></a>rfc9011-final | 5.6.3.5.1 | Required | Class A gateway times out waiting for final feedback | Request retransmission of the acknowledgment. |
| <a name="rfc9011-opportunity"></a>rfc9011-opportunity | 5.6.3.5.1 | Required | Class A device creates opportunities after All-1 | Send uplinks at the retransmission interval divided by eight and by the opportunity factor, which must exceed one. |

## Reviewed topics

Use the [source manifest](sources.csv) to identify the edition. The [edition table](requirements.csv) lists the same entries. Follow a register group to see the reviewed examples and exclusions.

These topics may cover several rules or cite another edition. Check the original clause for conditions, roles and exceptions.

| Identifier | Locator | Topic | Register group |
| --- | --- | --- | --- |
| <a name="rfc9011-iid-1"></a>RFC9011-IID-1 | 5.3 | Compute the SCHC device interface identifier from DevEUI and AppSKey | [rfc9011](../../../../../../tests/STANDARDS.md#rfc9011) |
| <a name="rfc9011-multicast-1"></a>RFC9011-MULTICAST-1 | 5.6.3 and RFC 8724 §8.4.1 | Receive multicast fragments in No-ACK mode on the device | [rfc9011](../../../../../../tests/STANDARDS.md#rfc9011) |
