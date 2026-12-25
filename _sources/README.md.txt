# MIoT – Internet of Things Simulator

How long does a sensor take to answer its first request? What happens to a
reading while the subscriber is offline? Follow both exchanges in the
[CoAP response](showcases/coap/doc/index.rst)
and [MQTT reconnect](showcases/mqtt/doc/index.rst)
showcases.

Read the [MIoT documentation](index.rst)
or [build it locally](https://github.com/mgonzalezlopezudc/MIoT/blob/main/doc/README.md).

MIoT is a library of Internet of Things simulation models for **INET 4.8.0** and
**OMNeT++ 6.5.0**. It builds against a separate, unmodified INET installation.
One simulation can load all the models.

| Model | Start with |
| --- | --- |
| [MQTT](https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/mqtt) | Publish and subscribe over TCP, change QoS and reconnect a persistent client. |
| [MQTT-SN](https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/mqttsn) | Forward sensor traffic through a gateway to an MQTT broker, including loss and sleeping clients. |
| [CoAP](https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/coap) | Read a resource, observe changes and transfer blocks. |
| [CoAP over DTLS](https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/coapdtls) | Exchange CoAP messages over a modeled DTLS association with a pre-shared key or a certificate. |
| [DTLS](https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/dtls) | Exercise DTLS 1.2 and 1.3, resumption, early data, migration, processing costs and path MTU discovery. |
| [6LoWPAN](https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/lowpan) | Compress and fragment IPv6 datagrams over an IEEE 802.15.4 link or route them across two PANs. |
| [Managed IEEE 802.15.4](https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/wireless/ieee802154managed) | Scan, associate, poll and exchange data using typed frames or serialized bytes. |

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
miot -u Cmdenv -f secure.ini -c AssociatedGateway -r 1
```

Node 1 starts an IEEE 802.15.4 personal area network (PAN). Node 0 scans
for it and joins. The two nodes then exchange IPv6 traffic using 6LoWPAN
over the managed MAC and serialized radio frames.

* Node 0 reads `/sensors/temp` twice over CoAP and modeled DTLS 1.3.
* Its MQTT-SN client publishes `23.5` to `sensor/temperature`. On node 1 the
  gateway forwards that publication over TCP loopback to an MQTT broker.
  The local subscriber receives it once. DTLS applies to the CoAP exchange only.

Check for one association on `management[0]`, two completed requests on
`node[0].app[0].coap` and one delivered message on `node[1].app[3]`.
The [6LoWPAN examples](https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/lowpan) include DTLS 1.2, preconfigured
peers and the original `telemetry.ini` scenarios.

**Simulation only.** The DTLS byte format exposes the payload and supplies
no encryption or authentication. See the [integration notes](INTEGRATION.md)
for the record format, radio interfaces and source branches.

## Verify the build

From the repository root, `make check` runs 20 simulations and checks
delivery and association counters. For the sixteen DTLS scenarios, choose a
new output directory. To run individual OMNeT++ fixtures, build debug MIoT
and debug INET first.

```bash
python3 examples/dtls/verify.py --mode release --output out/dtls-report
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
