# Review 72 · SCHC multicast reception and session renewal

**The device delivered nine multicast IPv6 packets without sending
feedback. A separate live exchange returned a UDP echo before and after
the device changed its IPv6 address.** Both checks passed in
[debug and release](checks.csv). The [register](requirements.csv)
gained three topics with direct examples, bringing the total to 614
of 638. The session change adds regression evidence to the existing
[interface identifier example](../70/README.md).

## What the device received

[RFC 9011 §5.6.3](../../../../doc/project/evidence/standard/rfc/rfc9011/catalog.md#rfc9011-multicast-1)
requires device support for multicast No-ACK reception and leaves
gateway transmission optional. The [fixture](../../../module/SchcMulticast.test)
starts where the link service hands an accepted payload to SCHC. Each of
two inputs represents a provisioned group. The receiver allows one
fragmented transfer at a time on port 21. A final fragment on the other
group could not complete the pending packet.

The probe compared every delivered IPv6 byte and the delivery time.
Of 30 inputs, the first was a unicast control. It produced the only
two replies in 11 s, payloads `20` at 100 ms and `ffff` at 1100 ms.
This confirms that the probe could observe feedback on the shared output.
The remaining 29 inputs exercised multicast.

With a one-second [inactivity timer](../../../../doc/project/evidence/standard/rfc/rfc8724/catalog.md#rfc8724-noack-inactivity),
a final fragment succeeded after 999 ms and failed after 1001 ms. Two
successive 750 ms gaps succeeded because the intervening fragment
refreshed the timer. Changing one bit of the reassembly check sequence
prevented delivery. A separate input with nonzero padding and a matching
check sequence also failed. The [claims](claims.csv) distinguish the
local padding and Sender-Abort policies from the required behavior.
No radio scheduling, group admission or gateway multicast was exercised.

## Which session carried the echo

The [paired check](../../../check-schc-renewal.py) ran
[`LiveEchoRenewal`](../../../../examples/schc/README.md#change-the-address-after-activation)
with seed 0 for 30 s. The first echo returned at 5.293 s. After a join
request at 7 s, the device installed the new session at 14.638 s. An
uplink without a port confirmed the session to the server at 15.828 s.
The second echo returned at 25.293 s. The [exchange records](exchanges.csv)
show both identifiers and the control with `rejoinAt = -1s`. In the
control both echoes used the original identifier.

The checker compared both reconstructed packets, their UDP checksums,
the port 30 frame contents through the payload and delivery to both
sockets. It excludes the model's integrity markers. This example uses a
single device and one provisioned replacement key derived by flipping
the final bit of the public Figure 6 input. It leaves key distribution
and repeated renewal open.

## Reproduction

The [three independent reviews](reviews.csv) cover the fixture, the
paired checker and the register. The builds used OMNeT++ 6.5.0 and INET
4.8.0 with an isolated export of `212e6413`, the [review 70 build
changes](../70/README.md#reproduction-and-build-checks) and the SCHC
and LoRaWAN changes identified by the [input hashes](inputs.sha256).
The hashes also identify the reviewed register. From a configured
checkout, build each mode and run the following commands at the root.

```bash
for mode in debug release; do
    MODE=$mode tests/run-test tests/module/SchcMulticast.test
    python3 tests/check-schc-renewal.py --mode "$mode"
    python3 tests/validation/lorawan/check_uplinks.py --mode "$mode"
done
```
