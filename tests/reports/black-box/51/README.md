# Review 51 · Full suite and lower-priority findings

**All 805 native fixtures passed in debug and release.** After the
revisions, all 74 affected fixtures passed again in both builds.
The [native results](native.csv) identify each tested version.

This follow-up covers the **97 lower-priority findings** from
[qualification 47](../47/findings.csv). [Review 49](../49/README.md)
and [review 50](../50/README.md) addressed the 33 priority-one findings.
The [disposition table](findings.csv) connects each remaining finding
to its current evidence. Two had already been addressed in those earlier
reviews. One shared DTLS helper addresses two findings.

## What changed

The changes cover 70 native fixtures, two shared helpers and three Python
checkers. Another 19 files needed only claim corrections. Independent
reviewers checked the [137 claims](claims.csv) for these files and the
requirement register. Their [95 reviews](reviews.csv) include a limit for
each file. This is a targeted follow-up to the original independent audit.
The full execution covers a larger set of files than the fresh reviews.

| Question | What the revised test observes |
| --- | --- |
| Can a delayed DTLS heartbeat move a peer to a new port? | The server receives the delayed reply from port 5534 after higher-numbered application data. A server application packet still targets 4434. After the retry and path confirmation, another targets 5534. |
| Can a receiver report a complete connection ID update too early? | The receiver sees a later fragment with a gap. At the two-ID signal, the observed ranges must cover the whole message under one handshake sequence and length. |
| Does the repeated MQTT-SN release represent a timed retry? | With PUBCOMP withheld, gateway sends of PUBREL for message ID 1 must be 100 ms apart. A separate control verifies topic reuse when the gateway omits the invalid-topic response. |
| Could the wrong IEEE 802.15.4 acknowledgment start the timeout? | The GTS test anchors the four-beacon wait to the end of the first matching coordinator ACK reception. It checks the device request sequence number and ignores later duplicates. |
| Could aggregate CoAP statistics hide an unsegmented exchange? | The test checks Block1 and Block2 numbers 0 through 3 with 32-byte blocks and the final flag transition. It then verifies the complete cached body under the local GET's request ID. |
| Can an earlier run supply the gallery measurements? | The gallery runner requires a fresh directory per configuration. Checking the same output again fails before the first simulation. Choose a new output directory when repeating a run. |

Some findings called for narrower conclusions. For example, the early-data
tests establish the observed reconnect outcomes. They cannot identify
the selected ticket or prove that a ticket received by the client was
previously usable. Similarly, a second client's progress cannot show
whether an earlier processing job was canceled. The [claims](claims.csv)
record those limits. The [standards register](../../../STANDARDS.md)
retains direct examples for 581 of 606 decisions. Only 44 evidence
digests changed. These counts describe the selected decisions and cannot
measure compliance with an entire specification.

## Execution evidence

The full run covered 1,610 fixture and build combinations on the initial
inputs. The 148 reruns covered 70 edited fixtures and the four fixtures
that use the two changed headers. The remaining 731 fixtures retained
their initial hashes. The runner checks the selected simulation runs
within each fixture, so a single invocation can cover many scenarios.

The [scenario and control table](scenarios.csv) includes overlapping checks.
For example, the LoRaWAN cases ran once with each checker version. The
revised BLE and LoRaWAN checks passed in both builds, and all 38 release
gallery traces matched. The managed PAN scalar checks, four regenerated
captures, two Scapy vector comparisons and nine reference packet digests
also passed. The first loopback attempts could not find Mosquitto. With the
local broker and its libraries on the test process's search paths, both
builds passed exchanges with Mosquitto, Paho, aiocoap and OpenSSL. These
are codec comparisons using sockets owned by the Python test harness.

The [release control](../../../runner/check_probe.py) evaluated both
assertion expressions exactly once and rejected an intentional failure.
This corrects the release caveat in review 50. The runner includes
[ProbeAssertions.h](../../../runner/ProbeAssertions.h) for release probes,
so their comparisons remain active. That observation does not extend to
assertions in the production library. The release checks also detected
all seven altered application results, seven temporary probe faults and
seven faults in isolated production builds.

The starting point was the working tree based on
`141b9f851cdb8ce014e9ed25cdd9c9b5d4ad7a6c`, including the two earlier
follow-ups. Runs used OMNeT++ 6.5.0 and INET 4.8.0. The native table
records initial and final fixture hashes. Its four helper reruns have
unchanged fixture hashes because the changes reside in the included
headers. Review fingerprints also cover each file's complete claim set.
This local run has no clean qualification revision or hosted CI result.

## Reproduce the checks

From the repository root with both builds and their INET dependencies
available, run the following commands. The full selector uses tracked
fixtures. The `MODE` variable chooses the library and probe build.

```bash
set -o pipefail
source setenv || exit 1
make check-python || exit 1
for mode in debug release; do
    make MODE="$mode" || exit 1
    MODE="$mode" tests/build-protocol-lib || exit 1
    python3 tests/runner/check_selection.py --full |
        MODE="$mode" xargs -n1 tests/run-test || exit 1
    python3 examples/ble/check.py --mode "$mode" || exit 1
    python3 examples/lorawan/verify.py --mode "$mode" || exit 1
done
python3 showcases/applications/run.py --check || exit 1
python3 tests/runner/check_probe.py
```

The [verification workflow](../../../../.github/workflows/verification.yml)
lists the scenario and fault-control commands. The [peer instructions](../../../interop/README.md)
describe the loopback dependencies.
