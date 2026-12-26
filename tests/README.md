# Running MIoT checks

A fixture can print a success message in release even if it never
sent the packet. OMNeT++ removes the entire expression inside `ASSERT`,
including any call that starts the exchange. **Run native fixtures in
debug.** Run Python without `-O` so its assertions execute too.

To find out what a pass establishes, look up the fixture in the
[status report](STATUS.md). Before changing a test, read the
[review workflow](quality/README.md) and enable the
[pre-push hook](quality/README.md#before-pushing) once per clone.

With Git and Python 3.10 or newer, run `make check-python` from the
repository root. It validates the inventory, reviews and generated
report, then runs the regression tests for the checker. You can do
this without a simulator.

## Simulations

Follow the [Linux build instructions](../README.md#build-on-linux). Source
`setenv` and use the same build mode for OMNeT++, INET and MIoT.

| Command | Scope |
| --- | --- |
| `make check MODE=release` | Validate reviews, build MIoT and check the receiver scalars in 20 example simulations. |
| `make check MODE=debug` | Run those same checks with debug libraries. |
| `make check-integration` | Validate reviews, build debug MIoT and run the [selected fixtures](integration-tests.txt). |
| `tests/run-test tests/protocol/mqtt/MqttConnect.test` | Run one fixture using the existing debug build. Supply more paths to run them in order. |
| `python3 examples/dtls/verify.py --mode release --output "$(mktemp -d)/dtls"` | Check the 16 DTLS scenarios and keep their logs and measurements. |
| `python3 showcases/applications/run.py --check` | Compare the 20 release traces with the application gallery. |

[The runner](run-test) builds each probe in a temporary directory. It uses
the INET test sources and GNU patch to prepare the private protocol library
under `out/test-support`. Some fixtures also use ripgrep (`rg`) to select
diagnostics. After a debug build, this command runs each tracked native fixture
separately. `xargs` reports failure if any invocation fails.

```bash
git ls-files -z 'tests/*.test' | MODE=debug xargs -0 -n1 tests/run-test
```

## Continuous integration

[GitHub Actions](../.github/workflows/verification.yml) runs the review
checks first on pull requests, pushes to main, manual and weekly runs. The
simulation jobs build OMNeT++ 6.5.0 and INET 4.8.0, check examples in
debug and release and normally run the integration list in debug. Every
Monday at 03:37 UTC, the debug job runs every tracked native fixture.
Choose **Run workflow** and enable **Run every native fixture in debug**
to request the same coverage manually. The workflow builds the shared
protocol library before starting parallel probes.

The full debug job checks complete ACKs with [stock INET](unit/Ieee802154Capture_1.test)
and capture boundaries with [MIoT](unit/MiotPcapReader.test). The
[capture follow-up](reports/black-box/06/README.md) includes a separate
command to reproduce the original INET 4.8.0 failure.
The [DTLS and CoAP follow-up](reports/black-box/04/README.md) records
the reruns of the three protocol fixtures that also failed in review 03.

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
