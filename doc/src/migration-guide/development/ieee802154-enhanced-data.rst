Select version 2 for a DATA request
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

An interface can support enhanced frames without changing every client
that uses it. Enabling enhanced frames at the interface still leaves DATA
requests in legacy mode by default. To send an enhanced frame,
also select version 2 in the copied request or packet tag.
The supported profile uses unsecured DATA
and optional enhanced acknowledgements. Inspect the terminal status
for unsupported layouts and IE features.

The receiver can resolve an omitted PAN from its association. Its
metadata preserves whether the source PAN appeared on the wire.
Read the copied Header and Payload IE lists from the indication.
The delivered packet contains only the MSDU.
