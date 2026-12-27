# DTLS lifecycle and selection

Each restarted client offered the external identity. A reopen without a restart offered the fourth ticket and reported resumption. The crash interval rejects any client handoff, even one the decoder cannot parse. The two selection tests exercise helpers directly.

## Evidence

Each native fixture passed in debug and release. Blank cells denote support files.
The [source hashes and results](affected.csv) identify the tested inputs.
The [claim register](evidence.csv) distinguishes direct examples from local
checks. Each [independent review](reviews.csv) binds the file and its claims.
The reviewers used the listed file snapshots with dependencies from
`6a5961db331d247d243e3af48503faf94cc73aa3` or the listed companion snapshots.

## Negative controls

- `dtls-364` rejected `CERTIFICATE && selection.retryKeyShare → CERTIFICATE && !selection.retryKeyShare`.
