# Application delivery and endpoint identity

The DTLS demonstrations require callbacks from both endpoints. The gallery checks alarm names, per-subscriber samples, connection transitions, completed image bytes and temperatures as delivered. These are fixed-seed comparisons.

## Evidence

All 16 DTLS configurations ran in debug and release. The gallery ran in release and matched all 26 saved traces. Configuration and helper results refer to the consuming runs.
The [source hashes and results](affected.csv) identify the tested inputs.
The [claim register](evidence.csv) distinguishes direct examples from local
checks. Each [independent review](reviews.csv) binds the file and its claims.
The reviewers used the listed file snapshots with dependencies from
`6a5961db331d247d243e3af48503faf94cc73aa3`, `f5efebb521208d8c6320edd755bc03815468dfda` or the listed companion snapshots.

## Negative controls

- `app-004` rejected `server event context → client in both Reconnect and Migration`.
- `app-008` rejected `second sample → first sample`.
- `app-009` rejected `alarm 11 → 12`.
- `app-011` rejected `second half → first half`.
- `app-012` rejected `second reading → first reading`.
- `app-014` rejected `spike arrival → 5 s`.
