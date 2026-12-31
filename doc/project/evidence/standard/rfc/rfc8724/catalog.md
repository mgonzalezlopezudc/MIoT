# RFC 8724 · selected statements

Read these summaries with the [pinned edition](sources.csv). The [statement table](statements.csv) lists the selected conditions and rules. See the [implementation review](../../../conformance/inspection.md#rfc8724) for model scope.

| Statement | Clause | Force | Condition | Rule |
| --- | --- | --- | --- | --- |
| <a name="rfc8724-match"></a>rfc8724-match | 7.2 | Required | Compressor selects a rule | Discard rules with unmatched header fields, direction, position or failed matching operators. Choice among valid matches is local. |
| <a name="rfc8724-fallback"></a>rfc8724-fallback | 7.2 | Required | Valid input has no matching compression rule | Send the uncompressed packet with the dedicated rule identifier. |
| <a name="rfc8724-residue"></a>rfc8724-residue | 7.2 | Format | Compressor emits the compression residue | Concatenate nonempty field residues in descriptor order before the payload. |
| <a name="rfc8724-padding"></a>rfc8724-padding | 8.2.3 | Required | Fragment sender computes a reassembly check sequence | Include the entire SCHC packet and padding from the last tile’s fragment. Zero extension to a byte boundary is recommended. |
| <a name="rfc8724-noack-feedback"></a>rfc8724-noack-feedback | 8.4.1 | Required | Receiver operates in No-ACK mode | Send neither an acknowledgment nor a Receiver-Abort. |
| <a name="rfc8724-noack-rcs"></a>rfc8724-noack-rcs | 8.4.1.2 | Required | No-ACK receiver receives All-1 | Include its payload and padding in the integrity check and discard the packet on failure. |
| <a name="rfc8724-noack-timer"></a>rfc8724-noack-timer | 8.4.1.2 | Required | No-ACK receiver is assembling a packet | Restart the inactivity timer on every regular fragment and discard the incomplete packet when it expires. |
| <a name="rfc8724-tiles"></a>rfc8724-tiles | 8.4.3.1 | Required | ACK-on-Error sender groups tiles in a regular fragment | Preserve contiguous packet order and encode the first tile’s window and fragment counter. |
| <a name="rfc8724-retry"></a>rfc8724-retry | 8.4.3.1 | Required | ACK-on-Error sender times out after the final window | Below the request limit send All-1 or request the last window’s acknowledgment. At the limit send Sender-Abort. |
| <a name="rfc8724-repair"></a>rfc8724-repair | 8.4.3.1 | Required | ACK-on-Error sender receives an incomplete final-window acknowledgment reporting missing tiles | Resend the missing tiles and follow the rule for soliciting feedback appropriate to the profile’s final-tile placement. |
| <a name="rfc8724-window"></a>rfc8724-window | 8.4.3.2 | Required | ACK-on-Error receiver gets All-1 or an acknowledgment request and knows of missing tiles | Report the earliest window with a gap. |
| <a name="rfc8724-integrity"></a>rfc8724-integrity | 8.4.3.2 | Required | ACK-on-Error receiver has received All-1 and prepares feedback for the final window | Check reassembly integrity before reporting completion. |
| <a name="rfc8724-expire"></a>rfc8724-expire | 8.4.3.2 | Required | ACK-on-Error receiver’s inactivity timer expires during reassembly | Send Receiver-Abort. |

## Reviewed topics

Use the [source manifest](sources.csv) to identify the edition. The [edition table](requirements.csv) lists the same entries. Follow a register group to see the reviewed examples and exclusions.

These topics may cover several rules or cite another edition. Check the original clause for conditions, roles and exceptions.

| Identifier | Locator | Topic | Register group |
| --- | --- | --- | --- |
| <a name="rfc9011-multicast-1"></a>RFC9011-MULTICAST-1 | 5.6.3 and RFC 8724 §8.4.1 | Receive multicast fragments in No-ACK mode on the device | [rfc9011](../../../../../../tests/STANDARDS.md#rfc9011) |
| <a name="rfc8724-noack-rcs"></a>RFC8724-NOACK-RCS | 8.2.3 and 8.4.1.2 | Discard a No-ACK packet after an integrity check failure | [rfc8724](../../../../../../tests/STANDARDS.md#rfc8724) |
| <a name="rfc8724-noack-inactivity"></a>RFC8724-NOACK-INACTIVITY | 8.4.1.2 | Refresh No-ACK inactivity on regular tiles and discard incomplete data on expiry | [rfc8724](../../../../../../tests/STANDARDS.md#rfc8724) |
