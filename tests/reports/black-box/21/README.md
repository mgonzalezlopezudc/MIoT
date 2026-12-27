# MQTT-SN sleep supervision

A second sleep request retained the queued publication across the original deadline. The checks also cover duration changes, early return to active publishing and zero duration. Timing includes local policy.

## Evidence

Each native fixture passed in debug and release. Blank cells denote support files.
The [source hashes and results](affected.csv) identify the tested inputs.
The [claim register](evidence.csv) distinguishes direct examples from local
checks. Each [independent review](reviews.csv) binds the file and its claims.
The reviewers used the listed file snapshots with dependencies from
`d0a8b18a184ce96b417385a99a4ad96581eebffb` or the listed companion snapshots.

## Negative controls

- `mqtt-093` rejected `getPayload(0) == 'A' → getPayload(0) == 'B'`.
