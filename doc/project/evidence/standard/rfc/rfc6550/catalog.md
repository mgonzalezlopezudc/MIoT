# RFC 6550 · selected topics

Use the [source manifest](sources.csv) to identify the edition. The [edition table](requirements.csv) lists the same entries. Follow a register group to see the reviewed examples and exclusions.

These topics may cover several rules or cite another edition. Check the original clause for conditions, roles and exceptions.

| Identifier | Locator | Topic | Register group |
| --- | --- | --- | --- |
| <a name="rpl-dio-base"></a>RPL-DIO-BASE | RFC 6550 (March 2012) §§6, 6.3.1 | An unsecured DIO carries its instance, version, rank, mode, DTSN and DODAGID in the base format. | [rpl](../../../../../../tests/STANDARDS.md#rpl) |
| <a name="rpl-dio-config"></a>RPL-DIO-CONFIG | RFC 6550 (March 2012) §6.7.6 | The DODAG Configuration option carries the selected interval, rank, objective function and lifetime fields. | [rpl](../../../../../../tests/STANDARDS.md#rpl) |
| <a name="rpl-unknown-option"></a>RPL-UNKNOWN-OPTION | RFC 6550 (March 2012) §§6.7.1–6.7.2 | The RPL message decoder steps over an unknown option and accepts a single-octet Pad1. | [rpl](../../../../../../tests/STANDARDS.md#rpl) |
| <a name="rpl-dis-solicited"></a>RPL-DIS-SOLICITED | RFC 6550 (March 2012) §§6.2.1, 6.7.9 | The unsecured DIS codec handles the base object and decodes the Solicited Information fields. | [rpl](../../../../../../tests/STANDARDS.md#rpl) |
| <a name="rpl-dao-target-transit"></a>RPL-DAO-TARGET-TRANSIT | RFC 6550 (March 2012) §§6.4.1, 6.7.7–6.7.8 | The unsecured non-storing DAO encodes the acknowledgement request, sequence number, /128 Target and Transit fields. | [rpl](../../../../../../tests/STANDARDS.md#rpl) |
| <a name="rpl-dao-ack-base"></a>RPL-DAO-ACK-BASE | RFC 6550 (March 2012) §6.5.1 | The unsecured DAO-ACK codec carries the instance, sequence and status fields. | [rpl](../../../../../../tests/STANDARDS.md#rpl) |
| <a name="rpl-counter-wrap"></a>RPL-COUNTER-WRAP | RFC 6550 (March 2012) §7.2 rule 2 | RPL increments wrap at both the linear and circular maxima. | [rpl](../../../../../../tests/STANDARDS.md#rpl) |
| <a name="rpl-counter-window"></a>RPL-COUNTER-WINDOW | RFC 6550 (March 2012) §7.2 rule 3 | RPL counter ordering changes at the 16-step boundary across regions. | [rpl](../../../../../../tests/STANDARDS.md#rpl) |
| <a name="rpl-dodag-choice"></a>RPL-DODAG-CHOICE | RFC 6550 §§8.2.2.7 and 8.4 | DODAG choice after parent loss | [rpl](../../../../../../tests/STANDARDS.md#rpl) |
