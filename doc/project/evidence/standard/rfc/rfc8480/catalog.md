# RFC 8480 · selected topics

Use the [source manifest](sources.csv) to identify the edition. The [edition table](requirements.csv) lists the same entries. Follow a register group to see the reviewed examples and exclusions.

These topics may cover several rules or cite another edition. Check the original clause for conditions, roles and exceptions.

| Identifier | Locator | Topic | Register group |
| --- | --- | --- | --- |
| <a name="sixtisch-6p-err-version"></a>SIXTISCH-6P-ERR-VERSION | RFC 8480 (November 2018) §3.4.1 | A 6P responder returns a version-zero error Response to an unsupported version Request. | [sixtisch](../../../../../../tests/STANDARDS.md#sixtisch) |
| <a name="sixtisch-6p-err-sfid"></a>SIXTISCH-6P-ERR-SFID | RFC 8480 (November 2018) §3.4.2 | A 6P responder returns RC_ERR_SFID echoing an unsupported SFID. | [sixtisch](../../../../../../tests/STANDARDS.md#sixtisch) |
| <a name="sixtisch-6p-add"></a>SIXTISCH-6P-ADD | RFC 8137 (May 2017) §5; RFC 8480 (November 2018) §§3.1.1, 3.2.1–3.2.4, 3.3.1 | A two-step 6P ADD responder reports a usable candidate and installs the complementary receive cell after the Response ACK. | [sixtisch](../../../../../../tests/STANDARDS.md#sixtisch) |
| <a name="sixtisch-6p-count"></a>SIXTISCH-6P-COUNT | RFC 8480 (November 2018) §§3.2.3, 3.3.4 | A 6P COUNT response gives the number of cells matching the initiator's options and neighbor identity. | [sixtisch](../../../../../../tests/STANDARDS.md#sixtisch) |
| <a name="sixtisch-6p-list-eol"></a>SIXTISCH-6P-LIST-EOL | RFC 8480 (November 2018) §3.3.5 | A 6P LIST reply identifies the matching cell and uses RC_EOL when it returns the last cell. | [sixtisch](../../../../../../tests/STANDARDS.md#sixtisch) |
| <a name="sixtisch-6p-relocate"></a>SIXTISCH-6P-RELOCATE | RFC 8480 (November 2018) §3.3.3 | Two-step 6P RELOCATE changes the selected slot after the Response ACK. | [sixtisch](../../../../../../tests/STANDARDS.md#sixtisch) |
| <a name="sixtisch-6p-delete"></a>SIXTISCH-6P-DELETE | RFC 8480 (November 2018) §3.3.2 | A two-step 6P DELETE reports a peer's matching cell and removes it on success. | [sixtisch](../../../../../../tests/STANDARDS.md#sixtisch) |
| <a name="sixtisch-6p-clear"></a>SIXTISCH-6P-CLEAR | RFC 8480 (November 2018) §3.3.6; RFC 9033 (May 2021) §3 | A 6P CLEAR ignores SeqNum mismatch, resets the neighbor counter and preserves the autonomous receive cell. | [sixtisch](../../../../../../tests/STANDARDS.md#sixtisch) |
| <a name="sixtisch-6p-seqnum"></a>SIXTISCH-6P-SEQNUM | RFC 8480 (November 2018) §3.4.6 | A 6P responder keeps separate neighbor SeqNum values and wraps from 255 to 1. | [sixtisch](../../../../../../tests/STANDARDS.md#sixtisch) |
| <a name="sixtisch-6p-concurrent-reset"></a>SIXTISCH-6P-CONCURRENT-RESET | RFC 8480 (November 2018) §§3.4.3, 3.4.6.1, 3.4.7 and 6.2.4 Figure 38 | The responder queues RC_RESET for a second same-direction Request received before the first Response is sent. Its schedule links match the original at the checked points. | [sixtisch](../../../../../../tests/STANDARDS.md#sixtisch) |
| <a name="sixtisch-6p-three-step"></a>SIXTISCH-6P-THREE-STEP | RFC 8480 §§3.1.2, 3.2, 3.3.1 and 3.4.3 | Install complementary cells after a three-step ADD | [sixtisch](../../../../../../tests/STANDARDS.md#sixtisch) |
| <a name="sixtisch-6p-late-confirmation"></a>SIXTISCH-6P-LATE-CONFIRMATION | RFC 8480 §3.4.4 | Prevent a late confirmation from installing a cell after the wait for confirmation | [sixtisch](../../../../../../tests/STANDARDS.md#sixtisch) |
| <a name="sixtisch-6p-clear-peers"></a>SIXTISCH-6P-CLEAR-PEERS | RFC 8480 §§3.3.4, 3.3.6 and 3.4.6 | Clear negotiated cells and restart the next transaction at sequence zero | [sixtisch](../../../../../../tests/STANDARDS.md#sixtisch) |
