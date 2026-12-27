# Review 40 · Regression checks across events and restarts

This follow-up addresses 20 priority-four findings from
[qualification 36](../36/README.md). It leaves 98 findings in that
group. The results apply to the scenarios below. All [17 native
fixtures](native.csv) passed in both builds. The [dispositions](dispositions.csv)
compare each finding with the revised observations. See the [complete
claims](claims.csv) and [independent reviews](reviews.csv) for the limits.

## What can now fail

* The MAC service checks request identities and callbacks around reset.
  A stale result cannot supply a missing assessment for a new request.
  The DTLS queue rejects execution of an operation refused at capacity.
* First-fragment observations distinguish packets sent before a crash
  from packets sent after restart. Each working period needs its own
  uncompressed echo reply. These checks cannot identify how a tag was
  allocated.
* With 10 ms backoff and a 20 ms delivery lifetime, the compatibility
  path must deliver at 1 ms propagation and reject both requests at
  10 ms propagation. A separate idle control transmits a broadcast when
  the simulated clear-channel assessment receives no busy pulse.
* The IPv6 probes distinguish each malformed input from recovery. The
  registration checks separate usable sources from absent addresses.
  Binding lookups follow rejected changes and the expiry checkpoint.
  Retry tests distinguish the original payload from the later broadcast.
* The runner requires the post-routing queue trace in each route-over
  run. The temporary transcript controls reject a repeated trace in
  one run when the other has none.
* MQTT session state and message delivery share a single ordered
  comparison. LoRaWAN compares uplinks and downlinks in order and
  checks the join request, restart and session installation sequence.
  Log order cannot identify the internal instant a device cleared its
  pending answers.

## Reproduction

The comparison revision is `792334d`. After building debug and release
and sourcing `setenv`, run the native files in the table with
`MODE=debug tests/run-test path` and repeat in release. Run the Python
checks from the project root.

```bash
make check-python
for mode in debug release
do
    python3 tests/check-protocols.py --mode "$mode"
    python3 examples/lorawan/verify.py --mode "$mode"
done
```

All five protocol groups and all 55 LoRaWAN cases passed in each build.
