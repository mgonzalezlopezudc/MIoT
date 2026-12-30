# Review 59 · Radio recovery and reconfiguration

Both RPL objective functions delivered 15 packets through the relay after
the change. The same radio configuration delivered zero in the earlier
build of `e85752d`. These results come from one deterministic run per
objective function and build. The [input hashes](inputs.sha256) and
[library hashes](libraries.sha256) identify the follow-up on Linux with
OMNeT++ 6.5.0 and INET 4.8.0.

## Why hearing a root was insufficient

After root 0 crashed, node 1 heard a lower advertised rank from root 4.
Raising root 4's receive threshold to −30 dBm left node 1 hearing its
advertisements even as outbound transmissions went unacknowledged. Those
advertisements kept the neighbor entry alive and prevented the previous
expiry rule from trying the route through node 2.

In the [release](rpl-release.txt) and [debug](rpl-debug.txt) traces, the
fourth missing acknowledgment occurs near 11.08 s. The next selection,
at 16.07 s, uses node 2 to reach root 3. The first reading arrives at
16.26 s. Four misses, a four-second grace period and periodic maintenance
are local policy choices. The MRHOF check also requires an acknowledgment
from the relay by the time the parent is installed. OF0 can select a
parent based on its advertisement.

## Which response ends the wait?

After BLE setup, the scanner requests reconfiguration with identifier 2.
In [release](ble-release.txt) and [debug](ble-debug.txt), silence and
a response for identifier 3 both give expiry at 1.04388 s. A matching
response at 0.07372 s increments the scanner's reconfiguration count.
No expiry follows through 5 s. The observed one-second interval starts at
setup reception. It cannot resolve the host's internal timer start.

Run each script from the repository root with a built library and the
environment active.

```bash
for mode in release debug; do
    python3 tests/check-rpl-asymmetric.py --mode "$mode"
    python3 tests/check-ble-reconfiguration.py --mode "$mode"
done
```

The [three independent reviews](reviews.csv) cover the two scripts and
the requirement register. The [four claims](claims.csv) delimit the
observations. Both entries retain partial coverage in the
[register](requirements.csv), leaving the [review 58](../58/README.md)
total unchanged at 583 of 610 entries with direct examples.
