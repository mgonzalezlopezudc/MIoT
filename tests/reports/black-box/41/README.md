# Review 41 · Six unit test boundaries

All [six fixtures](native.csv) passed in debug and release. This resolves
six more priority-four [findings](dispositions.csv) from [review 36](../36/README.md).
The [claims](claims.csv) and [reviews](reviews.csv) distinguish direct API
checks from live exchanges.

* A DTLS 1.2 lookup now checks the wrong role. The early-data test
  presents the same attempt and random at time 9 and at expiry time 10.
  Changing the random would introduce a second reason for rejection.
* The ticket decoder must return every ticket, nonce and extension byte
  in the selected vector.
* The MAC decoder receives a 127-octet frame and a 128-octet counterpart,
  each with a matching checksum. The [register](requirements.csv) still
  links the original IEEE 802.15.4 ACK example.
* The descriptor test compares the saved bytes and direction mask after
  overflow. A separate store test inserts the larger token first with
  a later expiry, distinguishing insertion order from either sort order.

The comparison revision is `5c920a4`. After building both modes, source
`setenv` and run each listed file with `MODE=debug tests/run-test path`
and `MODE=release tests/run-test path`. Run `make check-python` to check
the review records and register.
