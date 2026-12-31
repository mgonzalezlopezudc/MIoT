# IEEE 802.15.4-2024 reference notes

## Extraction boundary

The [topic catalog](catalog.md) follows the live register. The original
[INET selection](https://github.com/mgonzalezlopezudc/inet/blob/28aa65083a01a7b2ebee8fe82077166333dc2f75/doc/project/evidence/standard/ieee802154/catalog.md#extraction-boundary)
covered specific data and acknowledgement frames, channel access, scanning,
service primitives and scheduled operation. Check the [feature map](../../../protocol/ieee802154/features.md)
for the scope of each mechanism. The [address definitions](addresses.md)
come from a separate edition of IEEE 802.

## PIB field domains

The PAN information base (PIB) holds MAC and PHY attributes. Use the
[pinned PDF](sources.csv) to determine the permitted values, defaults and
access markers for a given attribute. Table 8-36 covers base MAC attributes,
Table 8-37 covers functional organization flags and Table 12-2 covers
generic PHY attributes. Read the markers with §8.4.3.1. An unspecified
default supplies no expected numeric value.

The [historical field inventory](https://github.com/mgonzalezlopezudc/inet/blob/28aa65083a01a7b2ebee8fe82077166333dc2f75/doc/project/evidence/standard/ieee802154/catalog.md#pib-field-domains)
and the [model selection](../../../model/ieee802154/pib.md) have different
scopes. Use the latter to decide which attributes the interface exposes.

## Enhanced frames

These identifiers connect the [original enhanced-frame catalog](https://github.com/mgonzalezlopezudc/inet/blob/28aa65083a01a7b2ebee8fe82077166333dc2f75/doc/project/evidence/standard/ieee802154/enhanced-catalog.md)
to the [check descriptions](../../../protocol/ieee802154/enhanced-checks.md).
They retain their historical scope and add no rows to the live register.

| Identifier | Subject | Where to look |
| --- | --- | --- |
| <a name="ieee802154-enhanced-1"></a>IEEE802154-ENHANCED-1 | PAN field presence | §7.2.2.6, Table 7-2 |
| <a name="ieee802154-enhanced-2"></a>IEEE802154-ENHANCED-2 | Sequence number suppression | §§7.2.2.7–8, 7.2.3 |
| <a name="ieee802154-enhanced-3"></a>IEEE802154-ENHANCED-3 | Sequence counters and retransmissions | §§6.6.1, 6.6.3.4 |
| <a name="ieee802154-enhanced-4"></a>IEEE802154-ENHANCED-4 | Information element descriptors and applicability | §7.4, Tables 7-6 to 7-10 |
| <a name="ieee802154-enhanced-5"></a>IEEE802154-ENHANCED-5 | Header and payload list termination | §§7.4.2.4–5, 7.4.3.4 |
| <a name="ieee802154-enhanced-6"></a>IEEE802154-ENHANCED-6 | Auxiliary security header layout | §§7.2.8, 9.2, 9.4, Table 9-6 |
| <a name="ieee802154-enhanced-7"></a>IEEE802154-ENHANCED-7 | Frame check sequence and overhead | §7.2.11, Table 8-31 |
| <a name="ieee802154-enhanced-8"></a>IEEE802154-ENHANCED-8 | Eligibility for an enhanced acknowledgement | §6.6.2 |
| <a name="ieee802154-enhanced-9"></a>IEEE802154-ENHANCED-9 | Enhanced acknowledgement fields | §7.3.3, Figure 7-16 |
| <a name="ieee802154-enhanced-10"></a>IEEE802154-ENHANCED-10 | Response timing | §6.6.3.3 |
| <a name="ieee802154-enhanced-11"></a>IEEE802154-ENHANCED-11 | Data confirmation contents | Table 8-31 |
| <a name="ieee802154-enhanced-12"></a>IEEE802154-ENHANCED-12 | Enhanced beacon request format | §§6.5.2, 7.5.3 |
| <a name="ieee802154-enhanced-13"></a>IEEE802154-ENHANCED-13 | Beacon filter selection | §§4.6, 7.4.4.2, Figure 7-28, Table 6-1 |
| <a name="ieee802154-enhanced-14"></a>IEEE802154-ENHANCED-14 | Automatic and upper-layer responses | §§6.5.2, 7.3.1.2, Table 8-25 |
| <a name="ieee802154-enhanced-15"></a>IEEE802154-ENHANCED-15 | Superframe and guaranteed time slot information | §§7.3.1.4–5, 10.2.8.1, 10.25.1, 10.25.8.1 |
| <a name="ieee802154-enhanced-16"></a>IEEE802154-ENHANCED-16 | Beacon attributes | Table 8-39 |
| <a name="ieee802154-enhanced-17"></a>IEEE802154-ENHANCED-17 | Active scan and one-shot beacon generation | Tables 8-18 and 8-22, §§7.3.1.1–2, 7.3.1.7, 8.2.4.3 |
