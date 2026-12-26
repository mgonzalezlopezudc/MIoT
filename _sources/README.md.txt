# MIoT – Internet of Things Simulator

At 1 s a controller asks for the temperature. The answer takes
83.904 ms. At 3 s it asks the same sensor again and gets the same
temperature in 7.904 ms. Where did the extra 76 ms go?

MIoT is a library of Internet of Things simulation models for **OMNeT++
6.5.0** and **INET 4.8.0**. Build it on Linux and run the example below
to trace both reads over the radio. On the same network, follow a
published reading from a sensor through a gateway to a subscriber.

## Play the application showcases

Open <a href="showcases/applications/replay/index.html">the interactive gallery</a>
or launch `showcases/applications/replay/index.html` locally to play all 13
animated comparisons offline.
Watch a stadium change colour, follow a drone across a farm or race a
radio message against a moving conveyor. Select **Key moment** to pause
both runs where the outcomes begin to differ. The
[experiment guide](showcases/applications/index.rst) explains how to reproduce
all 26 runs.

For **Bluetooth LE**, follow a <a href="showcases/applications/replay/index.html#cadence">bike computer</a>
through a sprint, <a href="showcases/applications/replay/index.html#espresso">stop an espresso shot by weight</a>
or <a href="showcases/applications/replay/index.html#baggage">identify bags on a moving belt</a>.

In [LoRaWAN in the field](showcases/lorawan/doc/index.rst), investigate a
possible leak, a refrigerator alarm and a morning waste collection route.
Open `showcases/lorawan/replay/index.html` to compare all three pairs offline.

## Explore the models

In the [user guide](users-guide/ch-iot-overview.rst),
a controller asks a sensor for the current value using **CoAP**. A
recorder subscribes to a stream of readings using **MQTT**. A sensor
that speaks **MQTT-SN** can reach the same broker through a gateway.
On the radio, **IEEE 802.15.4** decides when a device may transmit.
**6LoWPAN** compresses IPv6 headers and splits large packets across
frames. To measure the cost of protecting a CoAP exchange, enable
modeled **DTLS**.

Choose an example to see its network, configuration and measurements.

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

## Build on Linux

Use Bash and a built OMNeT++ 6.5.0 installation. Build INET from the
[v4.8.0 release](https://github.com/inet-framework/inet/tree/v4.8.0) with the
same toolchain and its usual protocol and wireless features enabled. A checkout
of one of the source feature branches would register duplicate models.

From the MIoT repository root, set the two paths to your installations.

```bash
export OMNETPP_ROOT="$HOME/omnetpp-6.5.0"
export INET_ROOT="$HOME/workspace/inet-4.8.0"
source setenv
make -j4 MODE=release
make check MODE=release
```

The build produces `src/libMIoT.so`. The `miot` launcher loads INET, MIoT
and their NED packages. Source `setenv` in each new shell. For debug builds,
build both projects with `MODE=debug` and use `miot --debug`.

## Run the first example

From the repository root, run the second variant of `AssociatedGateway`.
It sends serialized radio frames. Keep the results in a new directory so
you can identify the measurements from this run.

```bash
cd examples/lowpan
out=$(mktemp -d)
miot --release -u Cmdenv -f secure.ini -c AssociatedGateway -r 1 --result-dir="$out"
```

Node 1 starts an IEEE 802.15.4 personal area network (PAN). Node 0 scans
for it and joins. The two hosts can now exchange IPv6 packets over the
radio using 6LoWPAN. Follow the applications on node 0.

1. The CoAP client reads `/sensors/temp` twice. The server on node 1
   returns `21C`. The first read includes **62.880 ms** to set up
   a modeled DTLS 1.3 association. The second reuses it.
2. The MQTT-SN client publishes `23.5` under `sensor/temperature`. On
   node 1 the gateway translates the publication into MQTT. It reaches
   the broker and a subscriber over local TCP connections. The two
   readings come from separate inputs. Only the CoAP path uses DTLS.

**Simulation only.** MIoT models the DTLS messages and costs. Its byte
format exposes the contents and provides no encryption or authentication.

### Check the result

```bash
opp_scavetool query -l -T s \
    -f 'name =~ "associations" OR name =~ "requestCompleted:count"
        OR name =~ "deliveredMessages:count"' "$out"/*.sca
```

Look under `LowpanNetwork`. The device joins once (`management[0]`).
The CoAP client completes two reads (`node[0].app[0].coap`). The subscriber
gets one publication (`node[1].app[3]`). Other clients can have a delivery
count of zero. The [results walkthrough](users-guide/ch-reading-results.rst)
shows how to measure the remaining **13.120 ms** of the difference
after setup. The two read times alone can't tell you what caused it.

For a closer look at one protocol, try the [delayed reply](showcases/coap/doc/index.rst)
or the [offline display](showcases/mqtt/doc/index.rst).
The [integration guide](INTEGRATION.md) explains how to select an interface
and how the library works with a separate, unmodified INET installation.
You can also [build the full documentation locally](https://github.com/mgonzalezlopezudc/MIoT/blob/main/doc/README.md).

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
