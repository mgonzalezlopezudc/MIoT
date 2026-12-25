Select version 2 for a DATA request
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The default DATA request still selects a legacy transmission. Enable
enhanced frames at the interface and select version 2 in the copied
request or packet tag. The supported profile uses unsecured DATA
and optional enhanced acknowledgements. Inspect the terminal status
for unsupported layouts and IE features.

The receiver can resolve an omitted PAN from its association. Its
metadata preserves whether the source PAN appeared on the wire.
Read the copied Header and Payload IE lists from the indication.
The delivered packet contains only the MSDU.
