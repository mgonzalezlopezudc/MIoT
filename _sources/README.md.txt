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
or launch `showcases/applications/replay/index.html` locally to play all ten
animated comparisons offline.
Watch a stadium change colour, follow a drone across a farm or race a
radio message against a moving conveyor. Select **Key moment** to pause
both runs where the outcomes begin to differ. The
[experiment guide](showcases/applications/index.rst) explains how to reproduce
all 20 runs.

## Explore the models

In the [user guide](users-guide/ch-iot-overview.rst),
a controller asks a sensor for the current value using **CoAP**. A
recorder subscribes to a stream of readings using **MQTT**. A sensor
that speaks **MQTT-SN** can reach the same broker through a gateway.
On the radio, **IEEE 802.15.4** decides when a device may transmit.
**6LoWPAN** compresses IPv6 headers and splits large packets across
frames. To measure the cost of protecting a CoAP exchange, enable
modeled **DTLS**.

Each directory below contains a network description and runnable
configurations.

| What would you like to measure? | Example |
| --- | --- |
| How long does a read take if the sensor acknowledges it before answering? | [CoAP requests, observations and blocks](https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/coap) |
| What does the first read spend on setup? | [CoAP over modeled DTLS](https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/coapdtls) |
| How large a sample fits after a change of path? | [DTLS 1.2 and 1.3](https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/dtls) |
| Which publications reach a returning subscriber? | [MQTT over TCP](https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/mqtt) |
| Who keeps a command for a sleeping sensor? | [MQTT-SN and the gateway](https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/mqttsn) |
| How many frames carry one IPv6 datagram? | [6LoWPAN on one or two radio networks](https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/lowpan) |
| When can a coordinator reply to a device? | [IEEE 802.15.4 polling and reserved slots](https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/wireless/ieee802154managed) |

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

From the repository root, `make check` runs 20 simulations and checks
delivery and association counters. For the sixteen DTLS scenarios, choose a
new output directory. To run individual OMNeT++ fixtures, build debug MIoT
and debug INET first.

```bash
out=$(mktemp -d)
python3 examples/dtls/verify.py --mode release --output "$out/dtls-report"
make -j4 MODE=debug
make check MODE=debug
tests/run-test tests/protocol/mqtt/MqttConnect.test tests/unit/LowpanNativeFrame.test
```

Run the [36 selected integration fixtures](https://github.com/mgonzalezlopezudc/MIoT/blob/main/tests/integration-tests.txt)
from the repository root with `xargs -a tests/integration-tests.txt tests/run-test`.
They cover the protocol interfaces, native frames, registration, selective
recovery and path MTU changes. The repository also contains additional
fixtures from the original branches.

The fixture runner defaults to debug mode so that assertions execute. It
requires INET's test sources and GNU patch. It prepares the protocol test
library under `out/test-support` on first use and leaves INET untouched.
The [original evidence](https://github.com/mgonzalezlopezudc/MIoT/tree/main/doc/project/evidence) records results in the source
branches. Those results and historical paths predate this port.

## License

[GNU Lesser General Public License, version 3 or later](https://github.com/mgonzalezlopezudc/MIoT/blob/main/LICENSE.md).
See also [COPYING](https://github.com/mgonzalezlopezudc/MIoT/blob/main/COPYING) and the copyright notices in the source files.
