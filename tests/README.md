# Running MIoT checks

Use `tests/run-test` in debug and release. Run Python without `-O`.
The runner defaults to debug. In release it keeps `NDEBUG` and the
optimized libraries, and enables `ASSERT` and `ASSERT2` in temporary C++
probes through [ProbeAssertions.h](runner/ProbeAssertions.h). This includes
headers parsed after the override. It does not enable C `assert` or change
prebuilt libraries. Keep state changes outside assertions so the same
source works with other runners too.

To find out what a pass establishes, look up the fixture in the
[status report](STATUS.md). Before changing a test, read the
[review workflow](quality/README.md) and enable the
[pre-push hook](quality/README.md#before-pushing) once per clone.

With Git and Python 3.10 or newer, run `make check-python` from the
repository root. It validates the inventory, reviews and generated
reports, checks the [standards links](STANDARDS.md) and runs the checker tests. You can do
this without a simulator.

## Simulations

Follow the [Linux build instructions](../README.md#build-on-linux). Source
`setenv` and use the same build mode for OMNeT++, INET and MIoT.

| Command | Scope |
| --- | --- |
| `make check MODE=release` | Validate reviews, build MIoT and check the receiver scalars in 20 example simulations. |
| `make check MODE=debug` | Run those same checks with debug libraries. |
| `make check-iot-smoke MODE=release` | Build MIoT and check device shutdown and recharge, fragmented SCHC uplinks, Thread recovery and sleepy children. |
| `make check-iot MODE=debug` | Run 28 scripts including smoke, protocol boundaries, MQTT routing, TSCH cell timing, BLE timers, RPL failover and reporting, [large SCHC echoes](../examples/schc/README.md#return-a-1280-byte-ipv6-packet) and [Matter over Thread](../examples/matter/continuity.md). Requires TShark with CoAP Request-Tag support. Both targets accept either mode. |
| `python3 tests/check-coap-aiocoap.py --mode release` | [Replay six PUTs](../examples/coap/roundtrip.md) with aiocoap 0.4.18 and decode its replies with MIoT. Requires TShark and a matching build. |
| `python3 tests/check-coap-peer.py --mode release` | Replay captured PUTs against a loopback libcoap server. This optional [peer check](../examples/coap/) requires TShark and the libcoap tools. |
| `make check-integration` | Validate reviews, build debug MIoT and run the [selected fixtures](integration-tests.txt). |
| `tests/run-test tests/protocol/mqtt/MqttConnect.test` | Run one fixture using the existing debug build. Supply more paths to run them in order. |
| `python3 examples/dtls/verify.py --mode release --output "$(mktemp -d)/dtls"` | Check the 16 DTLS scenarios and keep their logs and measurements. |
| `python3 showcases/applications/run.py --check` | Compare the 38 release traces with the application gallery. |

[The runner](run-test) builds each probe in a temporary directory. It uses
the INET test sources and GNU patch to prepare the private protocol library
under `out/test-support`. Some fixtures also use ripgrep (`rg`) to select
diagnostics. After building the selected mode, run each tracked native fixture
separately. `xargs` reports failure if any invocation fails.

```bash
export MODE=release  # or debug
tests/build-protocol-lib
python3 tests/runner/check_selection.py --full | JOBS=1 xargs -0 -n1 -P4 tests/run-test
```

When selected, [the MQTT exhaustion fixture](protocol/mqtt/MqttIdentifierExhaustion.test)
heads the queue so that other workers can run shorter tests while it
fills and retransmits all 65,535 identifiers. The selector lists the
remaining paths in lexical order. Passing paths directly to `tests/run-test`
preserves the order you supply. See [compiler cache settings](../README.md#reusing-compiled-objects-across-checkouts)
for repeated probe builds.

## Continuous integration

[GitHub Actions](../.github/workflows/verification.yml) checks reviews
before building OMNeT++ 6.5.0, INET 4.8.0 and MIoT. If a push or pull request changes only files under `doc/` and both revisions
are available, the workflow stops after the review checks. Each simulation
job runs the examples, the [integration list](integration-tests.txt) and
`check-iot-smoke`. Scheduled and full manual jobs expand the scenario
checks to `check-iot` and install TShark in both modes. They also run
the aiocoap replay separately, with the package installed in a temporary
directory. To reproduce that step after sourcing `setenv` and building
both modes, run the following in the repository root.

```bash
peer=$(mktemp -d "$PWD/out/peer.XXXXXXXX")
python3 -m pip install --target "$peer" aiocoap==0.4.18
for mode in release debug; do
    PYTHONPATH="$peer${PYTHONPATH:+:$PYTHONPATH}" python3 tests/check-coap-aiocoap.py --mode "$mode" || exit 1
done
```

On pull requests
and pushes to main the workflow adds new and changed native fixtures, including
claim-only edits. A change to a recognized shared input, including a
C++ helper, NED network or the runner, selects all native fixtures in
both builds. The same applies to changes under `src/` or `bin/`, the
root Makefile, `setenv`, `.nedfolders`, and NED, INI or XML files in
examples and showcases. An invalid comparison revision selects the full suite.
A manual run without a comparison uses the integration list by default.

Every Monday at 03:37 UTC both builds run every tracked fixture.
Select **Run workflow** and enable **Run every native fixture in debug
and release** to repeat this manually. The release job also checks that
a deliberately false assertion fails, verifies the application gallery
and runs the DTLS demonstrations. Full jobs add serialized DTLS records
and challenge seven application measurements. Full release jobs also
alter probe expectations and rebuild seven production faults in a
temporary copy. To run both sets of controls locally after sourcing
`setenv` and building release, use

```bash
python3 tests/runner/check_mutations.py
JOBS=4 python3 tests/runner/check_model_mutations.py
```

The production check first builds an unmodified library and runs every
selected fixture. Each iteration edits one source, rebuilds and checks
for a specific diagnostic before restoring the file. A passing mutant
indicates a possible blind spot. A build failure or unrelated test
error leaves the result inconclusive. The full log and the job summary
identify the fault to investigate.

To inspect the local selection for a proposed change, compare the
committed tree against the relevant base revision.

```bash
python3 tests/runner/check_selection.py --base HEAD^ | tr '\0' '\n'
```

The full debug job checks complete ACKs with [stock INET](unit/Ieee802154Capture_1.test)
and capture boundaries with [MIoT](unit/MiotPcapReader.test). The
[capture follow-up](reports/black-box/06/README.md) includes a separate
command to reproduce the original INET 4.8.0 failure.
The [DTLS and CoAP follow-up](reports/black-box/04/README.md) records
the reruns of the three protocol fixtures that also failed in review 03.

### Diagnosing a framework cache miss

Compare the six `Framework input` digests in the **Identify framework
build inputs** step of two jobs in the same mode. A different `runner`
digest can reflect the workspace, image, architecture or mode. The other
digests cover the two framework revisions, the four setup commands,
selected build flags, compiler and linker version output, and installed
package versions. A changed package digest can explain a miss even when
both runners use the same image. The digests identify which group changed
without listing every installed package.

The [workflow](../.github/workflows/verification.yml) shares the install,
build, pack and unpack commands with the [key helper](runner/framework_cache.py)
through YAML aliases. Keep framework options in those commands so the key
changes with the build. Editing unrelated test steps leaves it unchanged.
The original commands with no tracked flags reuse the exact v1 key from
`a699c471`. A changed recipe or a tracked flag selects v2. Both versions
require an exact cache hit, and only a push to main can publish a build.
The jobs still install packages, build MIoT and run the selected checks.

## Multi-run fixtures

Declare a numeric range such as `%extraargs: -r 0..2` when a fixture should
exercise three runs. OMNeT++ matches output across the whole file. For
example, a single success line in run 0 can satisfy a file-wide check
even if run 1 has no verdict. After `opp_test` succeeds, the
[transcript checker](runner/check_runs.py) requires each selected run
to start in order. It also checks protocol tests without a range as run 0.

- Declare one exact `PROTOCOLTEST …: PASS` line or a probe completion line
  under `%contains: stdout`. A probe can declare a distinct line per run
  in run order. The checker rejects missing and extra completion lines.
  NativeGate prints twice per run, once per endpoint. The queued route
  probe's additional queue trace remains a file-wide substring check.
- For an expected initialization failure, use `%exitcode: 1` with one
  diagnostic under `%contains: stderr` and disable stop-on-error in the
  configuration. See the [ACK configuration fixture](module/Ieee802154EnhancedAckHeaderConfig_1.test).
  The checker requires as many matching error lines as run starts.
  Stdout and stderr are separate, so it cannot attribute an error to a run.
- A fixture with neither a range nor a declared protocol verdict relies
  on `opp_test`. An unsupported selection in `%extraargs` fails validation.

## Managed PAN scalar check

The [managed exchange checker](validation/ieee802154/check_managed_example.py)
expects only the three named application metrics from each endpoint.
After sourcing `setenv` and building release, run from the repository root.

```bash
out=$(mktemp -d)
(cd examples/wireless/ieee802154managed && miot --release -u Cmdenv \
    -f omnetpp.ini -c General -r 0..1 --result-dir="$out" --cmdenv-express-mode=true)
opp_scavetool x -F CSV-R -o "$out/managed.csv" \
    -f 'type =~ scalar AND module =~ ManagedPan.*.app AND (name =~ completedCycles OR name =~ receivedMsdus OR name =~ confirmedMsdus)' "$out"/*.sca
python3 tests/validation/ieee802154/check_managed_example.py "$out/managed.csv"
```

## LoRaWAN uplinks across a counter rollover

After sourcing `setenv` and building the selected mode, run the
[Class A checker](validation/lorawan/check_uplinks.py) from the repository root.

```bash
python3 tests/validation/lorawan/check_uplinks.py --mode debug
python3 tests/validation/lorawan/check_uplinks.py --mode release
```

Each command runs three simulations and prints the output directory under
`out/lorawan/`. Compare the low 16 bits forwarded by the gateway with the
full frame counters accepted by the server, from 65,535 through 65,537.
Two runs distinguish the ACK bit after confirmed and unconfirmed downlinks.
The third starts with 63 unanswered uplinks and checks when the device
requests a response and when it clears that request.
