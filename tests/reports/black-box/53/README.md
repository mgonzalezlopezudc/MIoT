# Review 53 · Protocol evidence and two sleepy Thread children

This follow-up addresses the 16 priority-one findings from
[qualification 52](../52/findings.csv) and one additional finding in the
same GTS fixture. It starts from `5feb2ad` and identifies the revised
[fixtures](native.csv), [claims](claims.csv), [per-file reviews](reviews.csv)
and [Thread configuration](inputs.csv) by their recorded inputs. The
original qualification remains the latest full-suite measurement.

The 16 targeted native fixtures passed in debug and release with OMNeT++
6.5.0 and INET 4.8.0 (`d32fbda`). One of those fixtures, the dispatch
and IID test, needed additional references only. The [register](requirements.csv)
retains the same 606 decisions and 581 direct-example mappings. Its 62
changed evidence digests reflect the new file and claim fingerprints.
The 24 decisions for which every example drew a challenge in qualification
52 all had their disputed priority-one evidence revisited. The remaining
43 lower-priority findings were outside this follow-up.

## What distinguishes a passing result

| Finding in qualification 52 | Observation or correction |
| --- | --- |
| `coap-option-reserved` | Even EF and FE have room for two extended fields and 269 value octets, so truncation alone cannot explain rejection by a decoder treating both nibbles as 14. |
| `radio-057`, `radio-061` | Rejected non-confirmable messages can elicit their matching four-byte Reset. Confirmable exchanges still require the expected replies, including the Empty ACK for 5503 and Reset for 5502. |
| `radio-071`, `radio-073` | Both Observe values fit three bytes. Six notifications require byte-exact Empty ACKs, independently of which payloads reach the callback. |
| `mqtt-035`, `mqtt-076` | The broker first receives a retained QoS 1 publication. The late subscriber must receive the fresh control within the count window. Each connectionless MQTT-SN datagram must arrive addressed to the gateway. |
| `gk-J-distributor`, `gk-J-pages` | The two advertisements carry distinct context IDs and prefixes. The page classification now cites both original assignments for dispatch 80 hex. |
| `lowpan-003`, `lowpan-009`, `lowpan-017` | The cutoff probe compares the reconstructed IPv6 bytes. Both Routing datagram sizes require an inline Next Header at the offset indicated by the IPHC fields. Fragment tags advance from the first observed tag. |
| `lr-mesh-6p-add`, `lr-mesh-6p-concurrent-reset` | LIST and RELOCATE follow whichever free offer ADD selected. The selected slot must be absent before acknowledgment. Two overlapping requests use the same initial sequence, and the responder's links must stay unchanged after the second request and each send callback. |
| `gk-I-slot-limit`, `radio-041`, `radio-019` | The device radio and MAC must both stay free of oversized DATA. The scan counts decoded Beacons regardless of packet name. Denial and later success must match the two address-reuse request IDs. |

## Thread queue isolation

The [48 scenario results](scenarios.csv) cover 12 configurations, structured
packets and serialized bytes, and both build modes. Each uses seed 0.
In the new pair, the parent submits three UDP probes at one instant.
Both receivers are off and the parent admits one frame per locator. The
one-second poller retrieves its frame before the 1.5-second poller.

Reducing persistence from 128 to 80 units moves the common deadline
between the two polls. The faster child's delivery still succeeds, while
the slower transaction expires exactly 1.2288 s after admission. The
checker tracks completions by transaction ID and echoes by endpoint.
It does not establish why the third submission failed to enter the queue,
or how simultaneous polls or delayed callbacks after retirement behave.

For both release representations, the final checker rejected five changes
to separate copies of the logs. These assigned both admissions to one
child, duplicated a completion ID, changed the receiving endpoint, changed
expiry to success or delayed the expiry record by one picosecond. These
controls test the checker against altered observations. They leave the
simulation model unchanged.

To repeat the targeted runs from the repository root with both builds
available, use the same runner as the suite.

```bash
source setenv
mapfile -t fixtures < <(tail -n +2 tests/reports/black-box/53/native.csv | cut -d, -f1)
for mode in debug release; do
    MODE="$mode" tests/run-test "${fixtures[@]}" || exit 1
    python3 tests/check-thread-sleepy.py --mode "$mode" || exit 1
done
make check-python
```
