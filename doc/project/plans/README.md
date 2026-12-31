# MIoT implementation plans

The plans describe the target behavior and acceptance experiments for
[MIoT with OMNeT++ 6.5.0 and INET 4.8.0](../../../README.md). The linked
example guides describe the implemented profiles, measured runs and limits.
The milestone IDs identify design steps. Some acceptance cases remain
outside the checked examples.

The [field-study evidence](../evidence/field-studies.md) covers Thread TH6
through TH13, the companion radio and routing profiles, their executable
checks and the remaining implementation limits.

## Energy, SCHC and Thread

| Plan | Runnable profile | Next milestone |
| --- | --- | --- |
| [Energy consumption](energy.md) | E1 and E2 measure radio loads for TSCH, LoRaWAN and BLE. [E3](../../../examples/energy/README.md#whole-device-illustration-e3) adds optional CPU and sensor loads to the 6TiSCH comparison. [E4](../../../examples/energy/README.md#depletion-and-recharge-illustration-e4) measures shutdown and recharge on a Wi-Fi node. [E5](../../../examples/energy/calibration/README.md) compares a 16-byte reading with idle controls on four networks using hardware measurements and state-current models. | Use synchronized current and packet traces to explain the [empty-poll charge gap](../../../examples/energy/calibration/thread-poll.md) before estimating lifetime. |
| [SCHC over LoRaWAN](schc.md) | S1 and S2 compress IPv6/UDP, check frame budgets and deliver to an INET socket. [S3](../../../examples/schc/README.md#return-a-udp-sample-through-class-a) returns an echo through a Class A receive window. [S4](../../../examples/schc/README.md#recover-a-fragmented-uplink) repairs missing uplink tiles. [S5](../../../examples/schc/README.md#recover-a-fragmented-downlink) returns a fragmented echo through Class A windows and exercises lost acknowledgments and aborts. | Extend the [1280-byte exchange](../../../examples/schc/README.md#return-a-1280-byte-ipv6-packet) to competing downlinks and simultaneous queue expiry. |
| [Thread](thread.md) | TH1 and TH2 select a parent and maintain a child registration. [TH3](../../../examples/thread/README.md#find-a-child-across-three-routers) discovers the parent across three routers and forwards probes to the child. [TH4](../../../examples/thread/README.md#recover-after-a-parent-change) measures CoAP recovery after a parent change. [TH5](../../../examples/thread/README.md#deliver-to-a-sleepy-child) queues frames until a sleepy child polls. [Transaction checks](../../../examples/thread/README.md#follow-a-transaction-across-a-change-of-state) cover simultaneous polls, removal, late callbacks, reuse, reparenting and expiry. | Extend the [Matter continuity study](../../../examples/matter/continuity.md) to concurrent controllers and multiple parent changes. |

The [environmental reading showcase](../../../showcases/lorawan/environment/README.md)
combines the LoRaWAN power profile and SCHC. Each representation
delivers one reading. At DR0, the native and compressed frames require
the same number of symbol groups, while the full IPv6 packet takes more
than twice as long on air.

The [Thread readiness review](thread-review.md) records the gaps found
before implementation. The one-hop attachment examples use explicit
next hops. The recovery example uses scheduled link changes and handles
no-route errors for the probe sender. The [UDP examples](../../../examples/thread/README.md#use-ordinary-udp-applications)
use INET applications over the Thread routing and resolution services.
They exercise an always-listening endpoint, a sleepy child and an
unregistered destination on the configured line topology.

After building both modes, run the [ten initial cases](../../../tests/check-iot-profiles.py),
[23 extensions](../../../tests/check-iot-extensions.py) and the checks for
[device energy](../../../tests/check-device-energy.py),
[depletion and recharge](../../../tests/check-energy-lifecycle.py),
[energy calibration](../../../tests/check-energy-calibration.py),
[SCHC uplinks](../../../tests/check-schc-uplink.py),
[downlinks](../../../tests/check-schc-downlinks.py),
[fragmented downlinks](../../../tests/check-schc-fragmented-downlinks.py),
[large exchanges](../../../tests/check-schc-ipv6.py), and Thread
[routing](../../../tests/check-thread-routing.py),
[recovery](../../../tests/check-thread-recovery.py),
[sleepy children](../../../tests/check-thread-sleepy.py) and
[application services](../../../tests/check-thread-services.py), including
[continuity during reattachment](../../../tests/check-thread-continuity.py), from the repository root.
The full target also needs TShark for the proxy capture in the
[profile checks](../../../tests/check-profile-boundaries.py).
The [SCHC datagrams](../../../tests/unit/SchcDatagrams.test) and
[Thread MLE messages](../../../tests/unit/ThreadMleMessages.test)
also have fixed byte examples that exercise the codecs in isolation.
These are local regression checks. They use no external protocol peer.

```bash
source setenv
for mode in debug release; do
    make check-iot MODE="$mode" || exit 1
    MODE="$mode" tests/run-test tests/unit/SchcDatagrams.test tests/unit/ThreadMleMessages.test || exit 1
done
```

## Implemented profiles

| Plan | Runnable profile | Selected run 0 observation |
| --- | --- | --- |
| [LoRaWAN](lorawan.md) | [Class A timing, retries and activation](../../../examples/lorawan/README.md) | Two reports deliver one reading. The reply reaches RX1 at 2.102912 s or RX2 at 4.216768 s. With 2.2 s return delay it stays queued. |
| [Bluetooth LE](bluetooth-le.md) | [LE 1M discovery, connection events and attribute delivery](../../../examples/ble/README.md) | The scanner learns the name at 10.788 ms. LostAck delivers one sample after two transmissions. |
| [RPL](rpl.md) | [Collection, repair, both downward modes, compressed routes and leaf registration](../../../examples/rpl/README.md) | The diamond delivers 43 of 44 readings in the link failure run. The storing and non-storing chains complete four CoAP GETs each. |
| [TSCH and 6TiSCH](tsch-6tisch.md) | [Radio timing](../../../examples/wireless/tsch/README.md), [cell negotiation](../../../examples/sixtisch/README.md), [enrollment](../../../examples/sixtisch/join.md) and [interference](../../../examples/sixtisch/comparison.md) | The enrolled node delivers its first negotiated reading at 3.156 s. Security uses simulation markers. |
| [MQTT 5.0](mqtt-5.md) | [Session recovery, expiry, limits, aliases, sharing and request/response](../../../examples/mqtt5/README.md) | In FreshOnly the subscription survives the outage. Only the recovery reading remains in the queue. |
| [LwM2M](lwm2m.md) | [Management, reporting, Queue Mode, firmware and bootstrap](../../../examples/lwm2m/README.md) | In TimelyWake the second Read waits 60.002 s in the server queue. |

Run the selected cross-protocol checks from the repository root with
the matching MIoT and INET builds. The checks use explicit comparisons
of event logs and scalars. Each prints its output directory under
`out/`. The experiment guides give commands for additional configurations.

```bash
source setenv
python3 tests/check-protocols.py --mode debug
python3 tests/check-protocols.py --mode release
```

## How the profiles fit together

RPL uses transmission results from the MAC to estimate link cost. TSCH
reports attempts and final delivery status for that purpose. LwM2M uses the CoAP binding and has no MQTT 5.0 prerequisite.

| Integration point | Prerequisites |
| --- | --- |
| T5, IPv6 over scheduled links | T1–T4 and existing 6LoWPAN. Use a fixed route for this check. |
| T6, routed RFC 8180 baseline | R1–R4 allow an early collection experiment. For the baseline complete R6 (non-storing routing) and R7 (compressed routing headers) and expose the parent set and rank. |
| T8, adaptive scheduling | T6–T7 and RPL preferred-parent changes. Use preconfigured security state. |
| T9, enrollment | T8 and a separate OSCORE model. T9 adds the CoAP join proxy and extended token handling. |

## How to verify each implementation change

1. Capture the old example and relevant fixture outcomes with the same build,
   configuration and seeds. Use the [integration notes](../../../INTEGRATION.md)
   to identify which behavior belongs to MIoT and which comes from INET.
2. Check each standard against the cited edition, clause, role and conditions.
   Distinguish required behavior, recommendations and simulation choices.
   Define the observable failure before implementing the change.
3. Exercise independent peer bytes, timing and error paths before combining
   two new endpoints. Check receiver delivery and absence of unexpected
   traffic over a stated observation interval. Save raw runs under `out/`.
4. Follow [the review workflow](../../../tests/quality/README.md#review-a-change)
   for each changed test, helper or claim. Obtain independent review of the
   final snapshot before committing or pushing. Keep the sources, claims,
   reviews and regenerated status together.
5. Run each [affected native fixture](../../../tests/README.md#simulations)
   in debug, including those outside the integration list. Keep stimulus
   outside `ASSERT` and use explicit comparisons for release evidence.
   Release builds remove `ASSERT` expressions, so a release exit status
   alone cannot verify the same behavior. Run the checks below from the
   repository root after sourcing `setenv` with both INET builds available.

~~~bash
python3 tests/quality/report.py --write
make check-python
make check MODE=debug
make check MODE=release
make check-integration
# When a change affects the application gallery
python3 showcases/applications/run.py --check
~~~

Document the observed result, comparison baseline, remaining limitations
and exact configuration for each delivered milestone. Keep proposals
separate from completed [suite reviews](../../../tests/reports/README.md).
