# MQTT-SN length encoding

Both 255- and 256-byte WILLMSG datagrams round-tripped. Only the designated truncated CONNECT could fail decoding. A short PINGRESP followed it.

## Evidence

Each native fixture passed in debug and release. Blank cells denote support files.
The [source hashes and results](affected.csv) identify the tested inputs.
The [claim register](evidence.csv) distinguishes direct examples from local
checks. Each [independent review](reviews.csv) binds the file and its claims.
The reviewers used the listed file snapshots with dependencies from
`6a5961db331d247d243e3af48503faf94cc73aa3` or the listed companion snapshots.

## Negative controls

- `mqtt-120` rejected `bool extended = bytes.size() == 256 → bool extended = bytes.size() == 255`.
