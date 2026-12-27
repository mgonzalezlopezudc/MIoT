# Review 42 · Probe assertions in both builds

All [28 fixtures](native.csv) passed in debug and release. Their
[claims](claims.csv) previously stated that assertions required debug.
[The runner](../../../run-test) includes
[ProbeAssertions.h](../../../runner/ProbeAssertions.h) when compiling
test probes for release. That override applies to the probe translation
unit. It says nothing about assertions inside separately compiled libraries.

This resolves 28 priority-four [findings](dispositions.csv) from
[review 36](../36/README.md). The [reviews](reviews.csv) record the
conditions and limits of each claim.

## What the boundary checks show

The tag exhaustion probe submits 65,541 requests. Checking the total
alone allowed both wraparound admissions to arrive a tick late. The
test now requires one at the deadline and one a tick later in each run.
The downstream queue discards the fragments, so this tests sender
admission only.

The restart probe observes expiry events and delivered datagrams. It
cannot distinguish cancelling a timer from a stale callback that does
nothing. The lifetime probes observe drops and radio starts, leaving the
exact time of channel assessment unmeasured.

The MQTT-SN gateway must now deliver A before shutdown, C after the first
restart and E after the second. Its lower-send silence checks exclude the
first 10 ms after each shutdown event. In the 6LoWPAN recovery tests,
case 28 checks overlap handling. Case 33 instead requires a byte-exact
1,400-byte local delivery from 18 fragments.

The comparison revision is `8046c78`. After building both modes and
sourcing `setenv`, run each listed file with `MODE=debug tests/run-test path`
and `MODE=release tests/run-test path`, then run `make check-python`.
