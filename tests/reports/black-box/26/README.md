# Lifecycle and release checks

The MQTT publisher connected again after each restart. The session and registration fixtures previously skipped state changes or packet-index parsing in release. Those operations and the associated checks now execute in both modes. The registration probe varies priority at an inferred lifetime boundary. Timer execution remains unobserved.

## Evidence

Each native fixture passed in debug and release. Blank cells denote support files.
The [source hashes and results](affected.csv) identify the tested inputs.
The [claim register](evidence.csv) distinguishes direct examples from local
checks. Each [independent review](reviews.csv) binds the file and its claims.
The reviewers used the listed file snapshots with dependencies from
`6a5961db331d247d243e3af48503faf94cc73aa3` or the listed companion snapshots.

## Negative controls

- `mqtt-002` rejected `accepted != 15 → accepted != 7`.
