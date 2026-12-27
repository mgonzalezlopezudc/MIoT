# MQTT-SN acknowledgements

The client retried after stale and wrong-peer acknowledgements. Five subscription cases checked the upstream grant or refusal before the sensor received the gateway response.

## Evidence

Each native fixture passed in debug and release. Blank cells denote support files.
The [source hashes and results](affected.csv) identify the tested inputs.
The [claim register](evidence.csv) distinguishes direct examples from local
checks. Each [independent review](reviews.csv) binds the file and its claims.
The reviewers used the listed file snapshots with dependencies from
`6a5961db331d247d243e3af48503faf94cc73aa3` or the listed companion snapshots.

## Negative controls

- `mqtt-101` rejected `SimTime(100, SIMTIME_MS) → SimTime(99, SIMTIME_MS)`.
