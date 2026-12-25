# MIoT

MIoT is a library of Internet of Things simulation models for **INET 4.8.0** and
**OMNeT++ 6.5.0**. It builds against a separate, unmodified INET installation.
One simulation can load all the models.

| Model | Start with |
| --- | --- |
| [MQTT](examples/mqtt) | Publish and subscribe over TCP, change QoS and reconnect a persistent client. |
| [MQTT-SN](examples/mqttsn) | Forward sensor traffic through a gateway to an MQTT broker, including loss and sleeping clients. |
| [CoAP](examples/coap) | Read a resource, observe changes and transfer blocks. |
| [CoAP over DTLS](examples/coapdtls) | Exchange CoAP messages over a modeled DTLS association with a pre-shared key or a certificate. |
| [DTLS](examples/dtls) | Exercise DTLS 1.2 and 1.3, resumption, early data, migration, processing costs and path MTU discovery. |
| [6LoWPAN](examples/lowpan) | Compress and fragment IPv6 datagrams over an IEEE 802.15.4 link or route them across two PANs. |
| [Managed IEEE 802.15.4](examples/wireless/ieee802154managed) | Scan, associate, poll and exchange data using typed frames or serialized bytes. |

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

## Try a sensor network

```bash
cd examples/lowpan
miot -u Cmdenv -f telemetry.ini -c Gateway -r 0
```

Two IPv6 nodes share a native IEEE 802.15.4 link. Node 0 reads
`/sensors/temp` twice over CoAP. Its MQTT-SN client also publishes `23.5`
to `sensor/temperature`. Both exchanges cross the radio link using 6LoWPAN.
On node 1 the gateway forwards the publication to a local MQTT broker over
TCP loopback. A subscriber on that node receives it once.

Look for `requestCompleted:count = 2` on `node[0].app[0]` and
`deliveredMessages:count = 1` on `node[1].app[3]` in the scalar results.
The `General` configuration runs only the CoAP exchange.

Use the [CoAP over DTLS examples](examples/coapdtls) for protected exchanges.
DTLS represents protected content as an abstract chunk. The native radio
needs actual bytes to calculate the frame check sequence, so this combination
cannot carry those DTLS records. The [integration notes](INTEGRATION.md)
explain the two IEEE 802.15.4 interfaces, other compatibility limits and
the source branches.

## Verify the build

From the repository root, `make check` runs ten simulations and checks
delivery and association counters. For the sixteen DTLS scenarios, choose a
new output directory. To run individual OMNeT++ fixtures, build debug MIoT
and debug INET first.

```bash
python3 examples/dtls/verify.py --mode release --output out/dtls-report
make -j4 MODE=debug
make check MODE=debug
tests/run-test tests/protocol/mqtt/MqttConnect.test tests/unit/LowpanNativeFrame.test
```

Run the [33 selected integration fixtures](tests/integration-tests.txt)
from the repository root with `xargs -a tests/integration-tests.txt tests/run-test`.
They cover the protocol interfaces, native frames, registration, selective
recovery and path MTU changes. The repository also contains additional
fixtures from the original branches.

The fixture runner defaults to debug mode so that assertions execute. It
requires INET's test sources and GNU patch. It prepares the protocol test
library under `out/test-support` on first use and leaves INET untouched.
The [original evidence](doc/project/evidence) records results in the source
branches. Those results and historical paths predate this port.

## License

[GNU Lesser General Public License, version 3 or later](LICENSE.md).
See also [COPYING](COPYING) and the copyright notices in the source files.
