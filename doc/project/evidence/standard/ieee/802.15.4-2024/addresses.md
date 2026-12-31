# IEEE 802 addressing references

IEEE 802.15.4-2024 §6.6.2 uses a definition from IEEE 802. The identifiers
below preserve the references used in the [feature map](../../../protocol/ieee802154/features.md).
They belong to the companion document and carry no separate MIoT verdict.

## IEEE802-ADDRESS-1

IEEE 802-2024 §8.2.2 and Figure 10 identify the individual or group bit
in the first address octet. The [address checks](../../../protocol/ieee802154/checks.md)
distinguish that bit from the bit at the opposite end of the address.

## IEEE802-ADDRESS-2

IEEE 802-2024 §8.2.2 identifies the all-ones broadcast address as a
particular group address. A broadcast-only example cannot test the
remaining group addresses.

## Source

The [original INET source record](https://github.com/mgonzalezlopezudc/inet/blob/28aa65083a01a7b2ebee8fe82077166333dc2f75/doc/project/evidence/standard/ieee802/source.md)
identifies a 99-page IEEE 802-2024 PDF with SHA-256
`411315b0c409747f5e9653023d6b0b6b4c589972862efd4cbe7bbe5081f7df61`.

The [MIoT copy](../802-2024/sources.csv) has the same page count and
a different SHA-256 digest. In that copy, see PDF page 41 for §8.2.2
and page 43 for Figure 10.
