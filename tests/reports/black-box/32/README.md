# Full debug and release qualification

**All 768 native fixtures passed in each build.** The
[fixture results](native.csv) give the SHA-256 of every tested source
and its two outcomes. Each of the 1,536 invocations returned success,
reported one passing fixture and reported zero failures, errors,
expected failures or skips.

| Native suite | Debug | Release |
| --- | ---: | ---: |
| Module | 131 | 131 |
| Protocol | 573 | 573 |
| Serializer | 2 | 2 |
| Unit | 62 | 62 |

## How to interpret a pass

The run used OMNeT++ 6.5.0 (build `261029-ccd51e11a4`) and INET 4.8.0
(`d32fbda99f`, OSG enabled). The model sources match `f5efebb` and the
runner matches `0d3d566`. The final inventory is `c144ca5`. The main
batch covered 760 fixtures and a second batch covered the eight additions
from [review 29](../29/README.md). Each result was matched to the final
fixture hash. The local wrapper retained diagnostics and the exit status
of the [native runner](../../../run-test).

An invocation can exercise multiple simulations. In each build the
[transcript checker](../../../runner/check_runs.py) checked 2,373 starts
across 129 multi-run fixtures. It also checked the one single-run range
and 462 protocol fixtures with a declared verdict and no range.
The other 176 fixtures rely on `opp_test` expectations. Some intentionally
exercise initialization errors.

The initial release attempt exposed missing operations inside assertions.
[Review 26](../26/README.md) records two fixture repairs. The
[release control](../30/README.md) then confirmed that both assertion
expressions ran exactly once in a temporary probe and that a deliberately
false condition failed with the expected diagnostic. The optimized
libraries retained their release flags.

## Applications and protocols

| Check | Local result |
| --- | --- |
| [Example runner](../../../check-examples.py) | 20 examples passed in each build. |
| [Protocol checks](../../../check-protocols.py) | MQTT, TSCH, 6TiSCH, RPL and LwM2M passed in each build. |
| [DTLS demonstrations](../../../../examples/dtls/verify.py) | 16 configurations passed with each of two record representations in both builds, for 64 runs. |
| [Application gallery](../../../../showcases/applications/run.py) | All 26 release traces matched the saved replay. |
| [LoRaWAN examples](../../../../examples/lorawan/verify.py) and [showcases](../../../../showcases/lorawan/verify.py) | 55 example checks and the water meter, refrigerator and bin survey scenarios passed in each build. |
| [Bluetooth LE](../../../../examples/ble/check.py) | Discovery, connections, attributes and delivery passed in both builds. Both scan windows used the same 100 seeds in each build. |
| [Managed PAN](../../../validation/ieee802154/check_managed_example.py) | The two runs in each build produced all 12 expected scalar values. |

Seven [application controls](../../../runner/check_controls.py) rejected
altered copies of successful measurements. These included a repeated
half-image and two cases where both callback logs named the same endpoint.
[Reviews 21–27](../../README.md) and [review 29](../29/README.md) also
record the deliberately incorrect native expectations and the observations
that detected them.

## Counting frames in a packet capture

Scapy 2.8.0 verified the two complete ACK captures, four nonempty
unslotted DATA captures and six slotted sender captures per build.
Separate [vector checks](../31/README.md) covered the M1 inputs.

Use the transmitting child's `host[1]` capture for
[slotted retry counts](../../../validation/ieee802154/check_slotted_capture.py).
In [the fixture](../../../protocol/ieee802154/Ieee802154SlottedRetry.test)
runs 0–1 sent DATA once, runs 2–3 twice and runs 4–5 three times.
All attempts used sequence number 117. ACKs appeared at the child in
runs 0–3 only.

The first check on the coordinator capture rejected a count of one in
run 0. The file contained two DATA observations at 28.012 and 28.812 ms.
A debug rerun with express mode disabled showed the radio and the MAC
each reporting the incoming frame. INET's `NetworkInterface.ned` fixes
the recorder subscription at the parent interface. The requested MAC
filter in the fixture does not narrow it. The same effect produces two
ACK observations at the child for one received acknowledgment. Use
ACK presence and sequence here. Counting incoming records as distinct
over-the-air transmissions would overstate retries.

## Checking future changes

Reviews 21–31 used 99 distinct reviewer contexts across 95 files.
Four files changed again and received a second review. All 99 source
hashes and combined claim fingerprints matched their archived snapshots
at the commits that introduced each report. The live register covers
877 files, including 503 with individual reviews and 374 still matching
the initial batch audit. Its 1,047 claims have no weak or unresolved
verdicts. The [review index](../../README.md) preserves the earlier
findings.

The [review gate](../../../quality/README.md) accepted the committed tree.
In five separate temporary Git trees, appending one byte to the shared
6LoWPAN configuration, an M1 capture, the verification workflow, the
DTLS Observe fixture or the selection script required a fresh review.
The selector returned 36 fixtures without a base and 768 for both the
full option and the comparison of `c144ca5` with its parent.

These are local results. The [GitHub run for the workflow change](https://github.com/mgonzalezlopezudc/MIoT/actions/runs/52126109772)
also passed its review job. The [standards table](../../../STANDARDS.md)
separates the 207 entries with direct examples from the 300 remaining
entries. Passing this suite establishes the reviewed behaviors under the
tested conditions. It does not certify complete protocol conformance.
