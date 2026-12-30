# MIoT – Internet of Things Simulator

A greenhouse vent stays shut through a hot spell. Did the network lose
a packet, or did the controller never ask for the temperature while it
was high? The [book](index.rst) starts
with this puzzle and follows a reading from the probe to the device
that acts on it. Start with [the first chapter](users-guide/ch-iot-overview.rst)
if you're new to the Internet of Things (IoT).

MIoT lets you repeat these experiments and change the network. Three
pieces work together. **OMNeT++ 6.5.0** advances the simulation clock
from event to event. **INET 4.8.0** supplies hosts, network protocols
and radio models. **MIoT** adds the IoT devices and protocols. You can
also [play the recorded comparisons](showcases/applications/index.rst)
in a browser before installing anything.

For live CoAP servers, open the standalone [Qt CoAP Browser](https://github.com/mgonzalezlopezudc/MIoT/tree/main/tools/coap-browser/).

## Build on Linux

Start with Bash and a built OMNeT++ 6.5.0 installation. Use the same
toolchain to build INET from the
[v4.8.0 release](https://github.com/inet-framework/inet/tree/v4.8.0)
with the usual protocol and wireless features. MIoT loads alongside
that release. An INET feature branch containing the original IoT models
would register some types twice.

From the MIoT repository root, adjust the two paths to your installations.

```bash
export OMNETPP_ROOT="$HOME/omnetpp-6.5.0"
export INET_ROOT="$HOME/workspace/inet-4.8.0"
source setenv
make -j4 MODE=release
make check MODE=release
```

The build produces `src/libMIoT.so`. The `miot` launcher loads both
libraries and their network descriptions. These descriptions use the
OMNeT++ Network Description language (NED). Source `setenv` in each new
shell. For debug builds,
build both projects with `MODE=debug` and use `miot --debug`.

## Compatibility and distribution

| Component | Configuration used here |
| --- | --- |
| Host | Linux x86-64, Bash, GNU Make, Git and Python 3.14.4 |
| Simulator | OMNeT++ 6.5.0 with Cmdenv, Qtenv for interactive inspection |
| Framework | Stock INET 4.8.0 with matching compiler and build mode |
| Release | `libINET.so` and `libMIoT.so` |
| Debug | `libINET_dbg.so` and `libMIoT_dbg.so` |
| Optional peer experiments | TShark, aiocoap 0.4.18, Paho MQTT 2.1.0, Mosquitto and libcoap as described in the [peer guide](https://github.com/mgonzalezlopezudc/MIoT/blob/main/tests/interop/README.md) |

Use the [release downloads](https://github.com/mgonzalezlopezudc/MIoT/releases)
for the source archive, offline gallery and SHA-256 manifest. When all
three files are in one directory, run `sha256sum -c SHA256SUMS`. Extract
the gallery ZIP and open `index.html` in a browser. The videos and
campaign tables are included.

For an extracted source archive, run `git init -q` inside the extracted
directory before following the Linux build instructions above. The
quality checker uses Git to enumerate test inputs. A regular Git clone
is already initialized. The [integration notes](INTEGRATION.md) explain
how the simulator and framework fit together.

Maintainers can run `bin/miot-dist HEAD` from a checkout to recreate
the distribution in a fresh directory under `out/`. The command checks
the committed test inventory and packages files from the specified
revision. It excludes local edits and simulation output.

## Run the first example

Two hosts share a radio link. One host has a client that asks twice
for the same temperature. It also has a sensor that publishes a separate
reading. Before looking at the results, predict how many times the two
hosts will need to join the network and how many readings each
application will receive.

A **network** defines which modules exist and how they connect.
A **configuration** picks a network and supplies parameters. A **run**
selects one combination of those parameters and random seeds.
Start in the repository root and keep the output in a fresh directory.

```bash
cd examples/lowpan
out=$(mktemp -d)
miot --release -u Cmdenv -f secure.ini -c AssociatedGateway -r 1 --result-dir="$out"
```

Here `Cmdenv` runs the model in the terminal. Use `Qtenv` to watch
the events in the graphical interface. The file `secure.ini` supplies
the CoAP workload. The configuration `AssociatedGateway` adds a network
join and a second application. Run numbers start at zero. Run 1 sends
radio frames as a sequence of bytes, so the receiver must decode them.

Node 1 starts an IEEE 802.15.4 personal area network (PAN). Node 0
scans and joins once. Both applications can now use IPv6 over this
link. The 6LoWPAN adaptation layer compresses headers and splits
packets into frames when necessary.

* **Read a resource.** The CoAP client on node 0 requests
  `/sensors/temp` at 1 s and 3 s. The server on node 1 returns
  `21C` each time. The first request establishes a modeled DTLS 1.3
  association. The second can reuse it.
* **Publish a reading.** The MQTT-SN sensor on node 0 sends `23.5`
  to the gateway on node 1. The gateway translates this into an MQTT
  publication on `sensor/temperature`. Both the broker and the
  subscriber run on node 1, so only the first leg crosses the radio.

These are two independent inputs. Only the read uses DTLS. The model
simulates protocol messages and costs. Its byte format exposes the
contents and provides **no encryption or authentication**.

### Check the result

```bash
opp_scavetool query -l -T s \
    -f 'name =~ "associations" OR name =~ "requestCompleted:count"
        OR name =~ "deliveredMessages:count"' "$out"/*.sca
```

The `.sca` file holds summary values for this run. Read the module
path beside each counter. The same counter name can appear at several
places in the network.

| Where to look under `LowpanNetwork` | Expected observation |
| --- | --- |
| `management[0]` | One successful join |
| `node[0].app[0].coap` | Two completed reads |
| `node[0].app[1]` | Zero deliveries to the publishing sensor |
| `node[1].app[3]` | One delivery to the subscriber |

The first read takes **83.904 ms** and the second **7.904 ms**.
The [results walkthrough](users-guide/ch-reading-results.rst)
shows how to locate all 76 ms of difference in the traces. Keep the
terminal open to inspect the files in `$out`.

## Play the application showcases

Open <a href="showcases/applications/replay/index.html">the interactive gallery</a>
or launch `showcases/applications/replay/index.html` locally to play the
animated comparisons offline.
Watch a stadium change colour, follow a drone across a farm or race a
radio message against a moving conveyor. Select **Key moment** to pause
both runs where the outcomes begin to differ. The
[experiment guide](showcases/applications/index.rst) explains how to reproduce
both runs of each comparison.

Follow a wind report over <a href="showcases/applications/replay/index.html#alpine">a broken mountain link</a>,
<a href="showcases/applications/replay/index.html#ramen">split six ramen orders between two cooks</a>
or <a href="showcases/applications/replay/index.html#observatory">open an observatory for a meteor shower</a>.
Use **Timing** to see which message made the difference.

See when a late message still helps. Replay <a href="showcases/applications/replay/index.html#fireworks">a harbour fireworks show</a>,
<a href="showcases/applications/replay/index.html#manta">track a manta ray</a> or
<a href="showcases/applications/replay/index.html#finish">retrieve a photo finish</a>.

For **Bluetooth LE**, follow a <a href="showcases/applications/replay/index.html#cadence">bike computer</a>
through a sprint, <a href="showcases/applications/replay/index.html#espresso">stop an espresso shot by weight</a>
or <a href="showcases/applications/replay/index.html#baggage">identify bags on a moving belt</a>.

In [LoRaWAN in the field](showcases/lorawan/doc/index.rst), investigate a
possible leak, a refrigerator alarm and a morning waste collection route.
Open `showcases/lorawan/replay/index.html` to compare all three pairs offline.

## Compare five field studies

Open <a href="_static/field/index.html">the offline gallery</a> locally to compare
47 runs. Follow a wired controller discovering a Thread light, measure the
airtime of a compressed farm reading, compare four city access technologies,
or explore industrial deadlines across five seeds. The connected building
study follows readings through a broker and commands to sleeping devices.
Each study includes a Qtenv recording. The
[reproduction guide](https://github.com/mgonzalezlopezudc/MIoT/tree/main/showcases/field/) explains the measurements and
the [evidence table](https://github.com/mgonzalezlopezudc/MIoT/blob/main/doc/project/evidence/field-studies.md) lists the
protocol assumptions and remaining gaps.

## Reproduce the research campaigns

The [five research campaigns](https://github.com/mgonzalezlopezudc/MIoT/blob/main/showcases/field/campaign/README.md) extend
the gallery with 168 additional runs. Download the run tables from each
panel or repeat a study from its input settings. The
[LoRaWAN link budget](https://github.com/mgonzalezlopezudc/MIoT/blob/main/examples/energy/link-budget/README.md) compares
timing, received power and transmission energy with calculations across
27 settings. The [population sweep](https://github.com/mgonzalezlopezudc/MIoT/blob/main/examples/scalability/README.md)
measures events, wall time and memory for 10 to 1,000 devices.

## Choose your next experiment

The [protocol experiment guide](https://github.com/mgonzalezlopezudc/MIoT/blob/main/examples/README.md) lists the configurations,
observed outcomes and limits of the access, mesh, routing and CoAP examples.

For a guided experiment, start with the [CoAP laboratory](users-guide/lab-coap.rst)
or the [guide to repeating a run](users-guide/reproduce.rst).
The example directories below contain the networks, configurations and
instructions for additional runs.

| What would you like to measure? | Example |
| --- | --- |
| How long does a read take if the sensor acknowledges it before answering? | [CoAP requests, observations and blocks](https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/coap) |
| What does the first read spend on setup? | [CoAP over modeled DTLS](https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/coapdtls) |
| How large a sample fits after a change of path? | [DTLS 1.2 and 1.3](https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/dtls) |
| Which publications reach a returning subscriber? | [MQTT over TCP](https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/mqtt) |
| Can a reading expire while its subscription survives? | [MQTT 5.0 over TCP](https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/mqtt5/) |
| When can a server manage a sleeping device? | [LwM2M over CoAP](https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/lwm2m/) |
| Who keeps a command for a sleeping sensor? | [MQTT-SN and the gateway](https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/mqttsn) |
| How many frames carry one IPv6 datagram? | [6LoWPAN on one or two radio networks](https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/lowpan) |
| How can two radio transmissions deliver just one sample? | [Bluetooth LE discovery and subscription](https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/ble/) |
| Can a gateway reply before the sensor falls asleep? | [LoRaWAN Class A receive windows](https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/lorawan/) |
| When can a coordinator reply to a device? | [IEEE 802.15.4 polling and reserved slots](https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/wireless/ieee802154managed) |
| How long does a failed parent interrupt collection? | [RPL routing and repair](https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/rpl/) |
| Which channel carries the retry? | [Time Slotted Channel Hopping](https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/wireless/tsch/) |
| How does scheduling affect delivery deadlines? | [6TiSCH](https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/sixtisch/), [enrollment](https://github.com/mgonzalezlopezudc/MIoT/blob/main/examples/sixtisch/join.md) and [interference](https://github.com/mgonzalezlopezudc/MIoT/blob/main/examples/sixtisch/comparison.md) |
| How much IPv6 data fits in a LoRaWAN uplink? | [SCHC compression](https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/schc/) |
| Can a child recognize a reply to an old search? | [Thread parent discovery](https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/thread/) |
| Does a repeated Toggle switch a light twice? | [Matter over Thread](https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/matter/) |
| How long does a report wait for channel access? | [NB-IoT, LTE-M and Wi-Fi HaLow access models](https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/access/) |
| Which router becomes Leader after a partition merge? | [Thread formation and active dataset exchange](https://github.com/mgonzalezlopezudc/MIoT/blob/main/examples/thread/#form-a-partition-and-replace-a-missing-leader) |
| Can two routing instances share a relay? | [RPL roots, instances and multicast](https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/rpl/) |
| How do BLE credits and Mesh relays affect delivery? | [L2CAP, IPv6 and managed flooding](https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/ble/) |
| When does a write invalidate a cached reading? | [CoAP proxies, multicast and resource directories](https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/coap/) |
| How much radio energy buys a timely reading? | [Energy and 6TiSCH scheduling](https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/energy/) |

See the [implementation plans](https://github.com/mgonzalezlopezudc/MIoT/blob/main/doc/project/plans/README.md) for proposed
experiments and the design of existing profiles.

The [integration guide](INTEGRATION.md) explains how to select an
interface for your own experiment. You can also
[build the full documentation locally](https://github.com/mgonzalezlopezudc/MIoT/blob/main/doc/README.md).

## Verify the build

See [test status and open findings](https://github.com/mgonzalezlopezudc/MIoT/blob/main/tests/STATUS.md) for what the checks
establish. Every new or changed test needs an [independent black-box
review](https://github.com/mgonzalezlopezudc/MIoT/blob/main/tests/quality/README.md#review-a-change). [Enable the pre-push
hook](https://github.com/mgonzalezlopezudc/MIoT/blob/main/tests/quality/README.md#before-pushing) once per clone. Run
`make check-python` to validate the register without building the simulator.

From the repository root, `make check` validates the register, then runs 20
simulations and checks delivery and association counters.
Choose a new output directory for the sixteen DTLS scenarios. Build debug
MIoT and INET before running individual OMNeT++ fixtures.

```bash
out=$(mktemp -d)
python3 examples/dtls/verify.py --mode release --output "$out/dtls-report"
make -j4 MODE=debug
make check MODE=debug
tests/run-test tests/protocol/mqtt/MqttConnect.test tests/unit/LowpanNativeFrame.test
```

Run the [36 selected integration fixtures](https://github.com/mgonzalezlopezudc/MIoT/blob/main/tests/integration-tests.txt)
from the repository root with `make check-integration` (debug by default).
They cover the protocol interfaces, native frames, registration, selective
recovery and path MTU changes. The repository also contains additional
fixtures from the original branches.

The [fixture runner](https://github.com/mgonzalezlopezudc/MIoT/blob/main/tests/README.md) defaults to debug mode so that assertions
execute. It needs INET's test sources and GNU patch. On first use it
prepares the protocol test library under `out/test-support` and leaves
INET untouched.
The [original evidence](https://github.com/mgonzalezlopezudc/MIoT/tree/main/doc/project/evidence) records results in the source
branches. Those results and historical paths predate this port.

### Reusing compiled objects across checkouts

If OMNeT++ uses ccache with Clang or GCC, give each build the same
relative directory in its debug information. This lets ccache reuse
unchanged objects when a fresh export or a generated test probe has a
different absolute path. Use the option on both the first and later
builds, with the same compiler, build mode and INET installation.

```bash
flags='-fdebug-prefix-map=$(CURDIR)=.'
make -j4 MODE=release CFLAGS_EXTRA="$flags"
```

For a C++ fixture, build MIoT and INET in debug mode first. Pass the
same option to the fixture's own build each time you run it.

```bash
CFLAGS_EXTRA="$flags" tests/run-test tests/unit/DtlsRecordState_1.test
```

The single quotes let Make expand `$(CURDIR)` inside each build directory.
If you already pass extra flags, append this option to them. The first
compilation still does the work. Compare `ccache -s` before and after a
rerun to see the hits. Debuggers may need a source search path for these
objects. Omit the option if you need absolute paths in debug information.

## License

[GNU Lesser General Public License, version 3 or later](https://github.com/mgonzalezlopezudc/MIoT/blob/main/LICENSE.md).
See also [COPYING](https://github.com/mgonzalezlopezudc/MIoT/blob/main/COPYING) and the copyright notices in the source files.
