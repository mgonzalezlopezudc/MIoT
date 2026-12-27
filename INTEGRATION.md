# Choosing an interface for MIoT

Imagine measuring the time to deliver one IPv6 packet. In one network
the sender can queue it at startup. In another the sender must first find
a coordinator and join. A fair comparison begins by deciding whether
that wait belongs in the measurement.

For a first experiment with fragmentation, start with fixed neighbors.
Then enable the managed medium access control (MAC) service, keeping
the network membership fixed. Finally let the device discover and join
a personal area network (PAN). The last two steps separate the cost of
using the service from the cost of joining the network.

## Choosing a radio interface

Read across one row to find a module and a runnable starting point.
The first three rows use IEEE 802.15.4. The later rows introduce
scheduled links, compatibility with older experiments and radios that
can exchange data without IP on the device.

| Experiment | Interface | First configuration |
| --- | --- | --- |
| Compress and fragment a packet between known peers | `Ieee802154NativeLowpanInterface` | `General` in [the ping example](examples/lowpan/omnetpp.ini) |
| Send the fragments through a managed MAC | `Ieee802154StandardInterface` with `enableLowpan = true` | `Managed` for a configured PAN or `Associated` to join it |
| Study the association, a poll or a reservation directly | `Ieee802154StandardInterface` with `enableLowpan = false` | [ManagedPan](examples/wireless/ieee802154managed) |
| Schedule a radio on hopping channels | `Ieee802154StandardInterface` with `enableTsch`, `enableEnhancedFrames` and `enableLowpan` | [Pair](examples/wireless/tsch/) for prealigned clocks or [Bootstrap](examples/sixtisch/) to scan for a beacon |
| Reuse an older 6LoWPAN network with 48-bit aliases | `Ieee802154LowpanInterface` | Pair it with `LowpanLinkDomain` |
| Trace discovery or an attribute notification | `BleDevice` with `BleController` and `BleRadio` | [Active and LostAck](examples/ble/) |
| Time a Class A reply through two gateways | `LoRaDevice` with `ClassAMac` and `LoRaRadio` | [FirstWindow](examples/lorawan/) |

### What does the link need to know?

An IPv6 route gets a packet as far as a next-hop address. To transmit
one frame, the sender still needs the corresponding link address. The
first experiment supplies that mapping in advance, so no discovery
delay appears in the ping time.

For the first two rows, select `LowpanIpv6NetworkLayer` and provide a
`LowpanNativeLinkDomain`. Each peer has a 64-bit radio address. The link
domain maps an IPv6 next hop to its radio address. For example, on node 0
the next hop `fe80::a023:4567:89ab:cdef` uses `a223456789abcdef`.
Multicast uses the short broadcast address. Both native paths calculate
the space left for fragments and report completion through the same
queue interface.

The compact interface implements DATA and acknowledgements on a
preconfigured personal area network (PAN). For a managed MAC, start
with the overrides in [link.inc](examples/lowpan/link.inc).

```ini
*.node[*].wlan[0].typename = "Ieee802154StandardInterface"
*.node[*].wlan[0].enableLowpan = true
*.node[*].wlan[0].enableManagement = true
*.node[*].wlan[0].panId = 4660
```

Try the `Expired` configuration. Will a sender that hands 13
fragments to its interface produce 13 receptions? Each fragment
has a 3 ms lifetime. Follow one through the managed bridge. The bridge
keeps the original and submits a copy to the MAC. If the service is busy, the bridge can try again, but each
attempt must fit the time left, including propagation.
All 13 fragments expire here. The receiver gets none.

Unicast frames use acknowledgements. At the receiver the bridge checks
the PAN and the decoded addresses against the link domain.

### What changes when a device joins?

`Associated` starts with unassociated interfaces. The coordinator starts
the PAN and the device scans and joins it. The management application uses
`dataAdapterModule` to share the DATA service's request identifiers and
forward callbacks to 6LoWPAN. The coordinator assigns a short address,
but the static IPv6 neighbor mappings continue to use extended addresses.

These examples use direct, unsecured, legacy DATA frames on a stationary
link. To schedule beacons, poll for indirect data or request guaranteed
time slots, follow the [managed MAC example](examples/wireless/ieee802154managed).
INET's `Ieee802154NarrowbandInterface` retains its original behavior.

## When the device has no IP address

The two examples below end the radio protocol at a nearby peer.
Follow the bytes through that peer before looking for a UDP packet.
A Bluetooth reader can consume a value locally. A LoRaWAN gateway
can forward a report on a different network.

### Follow a Bluetooth LE transaction

Start with [BleNetwork](examples/ble/BleNetwork.ned). Each device has
one half-duplex LE 1M radio on INET's scalar medium. The controller handles
radio reservations and retries. The host owns the application, attribute
transactions and reassembly of Logical Link Control and Adaptation
Protocol (L2CAP) frames. Neither device needs IP.

To script a peer, connect to the controller's `hostIn` and `hostOut` gates
using [BleMessage](src/miot/linklayer/ble/BleInterface.h). Send a Generic Access Profile (GAP)
command such as `INITIATE` and wait for `CONNECTED` before using the local
handle. Use `SEND` with a logical link identifier of 2 for the start of
an L2CAP frame and 1 for a continuation, up to 27 bytes each. A successful
`COMPLETE` means the controller accepted the command. Observe `RECEIVE`
at the peer to check delivery. Discard partial data on `CLOSED`.

### Send a reading over LoRaWAN

Connect the sensor to the [Class A MAC](src/miot/linklayer/lorawan/ClassAMac.ned)
with `PortData` messages. The device has no IP stack. INET's packet radio
and scalar medium handle signal propagation, and MIoT supplies the LoRa
airtime and reception rules. Each [gateway](src/miot/applications/lorawan/LoRaNodes.ned)
forwards received bytes and metadata over a separate INET UDP/IPv4 path.
When changing the link rate or propagation time, update the server's
delay estimate as described in the [timing experiment](examples/lorawan/).

To study [header compression over LoRaWAN](https://mgonzalezlopezudc.github.io/MIoT/users-guide/lab-schc.html),
start from [the SCHC network configuration](examples/schc/omnetpp.ini).
It replaces the sensor and sink with `SchcSensor` and `SchcSink`.
They exchange bytes from a configured IPv6/UDP datagram. The sink
compares the reconstruction with independent expected bytes. Use this
pair for packet budgets. A live IPv6 application would need an interface
to the compressor on each endpoint.

## Add routing or scheduled access

Suppose a distant sensor needs two relays to reach a collector.
Each relay must choose **where** to forward a packet. Two neighbors
that sleep also need to agree on **when** and on **which channel**
to exchange it.

The IPv6 Routing Protocol for Low-Power and Lossy Networks (RPL)
organizes paths toward a root, such as the collector. A node selects
a preferred parent as its next hop toward that root. Time Slotted
Channel Hopping (TSCH) divides time into slots and assigns channel
offsets. A scheduled opportunity for a pair of radios is called a
**cell**. Consecutive uses of the same cell can fall on different
frequencies. A route can exist while its next hop still lacks a
suitable transmission opportunity.

For [RPL](examples/rpl/), set `ipv6.enableRpl = true` on participating
nodes with `LowpanIpv6NetworkLayer`. Select one root, enable forwarding
on routers and use a common routing mode. Disable automatic static routes
in the network configurator to observe the routes learned by RPL.
[The diamond](examples/rpl/omnetpp.ini) uses the native interface.
[The scheduled mesh](examples/sixtisch/routed.ini) reports TSCH
transmission outcomes to the same routing module.

For TSCH, use the [radio settings](examples/sixtisch/radio.inc) and
declare the radios in the native link domain. Keep legacy management and
superframe operation disabled. Choose matching slotframes and channels
before adding scheduling negotiations. The [enrollment example](examples/sixtisch/join.md)
starts with provisional synchronization. The model represents link
protection and Object Security for Constrained RESTful Environments (OSCORE). A joining node waits until
it validates the join response before sending ordinary traffic.

To add a power measurement, follow [the radio energy lab](https://mgonzalezlopezudc.github.io/MIoT/users-guide/lab-energy.html).
The [energy configuration](examples/energy/energy.ini) adds a supply and
a consumer to each measured node. Check traffic against the original
schedule before attributing an energy difference to the new settings.

### Discover a Thread parent

Start with [Discovery](examples/thread/omnetpp.ini). Both nodes use the
managed 6LoWPAN pair on channel 15. Choose `ThreadDiscovery` as the
application, with one child and one Leader. The domain lists the radios
without preloading neighbor mappings. The Leader learns a return
mapping from the request. A [candidate response](https://mgonzalezlopezudc.github.io/MIoT/users-guide/lab-thread.html)
ends this experiment. To study subsequent forwarding over an established
route, use the separate RPL network above.

## Port an existing model

The original MAC and 6LoWPAN branches used one C++ address name
for two different interfaces.
The managed MAC retains `Ieee802154Address`. The adaptation layer uses
`LowpanAddress`, `LowpanAddressReq` and `LowpanAddressInd` for its wire
addresses and tags. Include MIoT headers under `miot/` and use the `miot.*`
NED packages. The original C++ namespaces under `inet` are retained.

### Behavior with INET 4.8.0

MIoT builds as a shared library. It does not patch the installed framework.
Three changes apply as soon as the library loads, even on nodes where
you have kept the original INET interface.

* Network interface configuration precedes link layer initialization so both
  native stacks can look up their interfaces.
* The IEEE 802.15.4 dissector handles native typed frames and raw frames. It
  delegates typed legacy headers to INET's dissector.
* The ICMPv6 and Neighbor Discovery serializers also handle native addresses,
  unknown option codes, duplicate address registration messages and RPL
  control messages (ICMPv6 type 155). The
  adapter calls two standard option functions exported by the Linux INET
  library. These functions are absent from INET's public headers. A different
  version or symbol visibility may require changes.

Both registry adapters check the original implementation before replacement.
Avoid combining MIoT with another extension that replaces the same entries.

### Which changes require a module selection?

Selecting `LowpanIpv6NetworkLayer` keeps decoded IPv6 fragment headers
alive during local delivery, checks address lifetimes, budgets space for the
IPv6 header in ICMPv6 errors and honors a local request to prohibit source
fragmentation. Select it on every endpoint that can receive duplicate
address registration messages, including wired peers. It drops unhandled
requests and confirmations that would raise an error in the stock Neighbor
Discovery module. Router advertisement timers convert between the millisecond
wire fields and INET simulation time. Stock IPv6 nodes retain their own
fragmentation and ICMPv6 behavior. The DTLS path MTU demonstration uses IPv4.

The CoAP binding uses established DTLS associations. It discards incoming
early data and keeps the association identity when the path changes. It
does not add CoAP policies for deferred authentication or changing datagram
budgets. The [DTLS scenarios](examples/dtls) exercise those transport
features directly.

## Read truncated PCAP records with INET 4.8.0

Use [`inet::MiotPcapReader`](src/miot/common/packet/recorder/MiotPcapReader.h)
when a capture may contain only part of a frame. For example, a recording
limit of three bytes cuts the last two bytes from a five-byte ACK. The
adapter returns the three recorded bytes and marks the chunk incomplete.
Stock INET 4.8.0 returns five bytes with two trailing zeros in this case.

```cpp
#include <memory>
#include "miot/common/packet/recorder/MiotPcapReader.h"

inet::MiotPcapReader reader;
reader.openPcap("frames.pcap", nullptr);
while (reader.isOpen()) {
    auto [time, rawPacket] = reader.readPacket();
    std::unique_ptr<inet::Packet> packet(rawPacket);
    if (!packet)
        break;
    auto bytes = packet->peekDataAsBytes(inet::Chunk::PF_ALLOW_INCOMPLETE);
    // Inspect time.sec, time.usec, bytes->getBytes() and bytes->isComplete().
}
reader.closePcap();
```

The reader accepts classic microsecond PCAP in either byte order with
up to 65,536 captured bytes per record. It rejects empty records, partial
record headers, short file reads and inconsistent lengths. For radiotap
and loopback records, it removes the link header from the captured bytes.
A frame check sequence (FCS) indication describes the original frame.
Check completeness before trying to verify a trailer.

Loading MIoT leaves INET's own reader and `PcapFilePacketProducer`
unchanged. Select the adapter explicitly in C++.
See the [capture checks](tests/reports/black-box/06/README.md) for
the tested cases and the original failure reproducer.

## DTLS on byte-oriented links

If the radio computes a frame check sequence, it needs the bytes of
the entire frame, including any simulated DTLS record.

The default DTLS model retains the original chunks inside INET's
`EncryptedChunk`. For computed checksums and frame check sequences, set
`dtls.serializeRecords = true` at **both** endpoints. The
[CoAP example](examples/lowpan/secure.ini) does this for DTLS 1.2 and 1.3.
The payload must itself be serializable.

The simulation format keeps the modeled record length. It carries visible
content, including the inner type when present. The 16-byte tag contains
`MIoT-DTLS-1` followed by a zero byte and a big-endian CRC-32/ISO-HDLC over
the content. The explicit DTLS 1.2 nonce precedes the content and is checked
separately. A receiver can recover the record from reassembled bytes and
reject damaged content or a mismatched marker. The CRC provides no
authentication. Captures contain plaintext and cannot be used with a real
DTLS peer.

## Imported revisions

There are two revisions to identify when reproducing an older result.
The table tells you where the models came from. The installed framework
determines which underlying services they use today.

The source is [mgonzalezlopezudc/inet](https://github.com/mgonzalezlopezudc/inet).
These are the remote branch tips used for extraction. The runtime dependency
is separately pinned to [stock INET v4.8.0](https://github.com/inet-framework/inet/commit/d32fbda99f64004f9797f40da6626b1b390cf033).

| Branch | INET commit | Selection |
| --- | --- | --- |
| `feat/mqtt` | [b7283eea6a](https://github.com/mgonzalezlopezudc/inet/commit/b7283eea6a807646198d23df9a8a0fcbcbf18096) | Ancestor of MQTT-SN |
| `feat/mqtt-sn` | [72f4aa21cf](https://github.com/mgonzalezlopezudc/inet/commit/72f4aa21cf2fb80e88aca92f6875b5575ed194f8) | MQTT and MQTT-SN |
| `review/dtls-18-examples-and-acceptance` | [708ffad7a9](https://github.com/mgonzalezlopezudc/inet/commit/708ffad7a9da963f59573756835d37c6623890dd) | DTLS core and extensions |
| `feat/coap` | [28b28191be](https://github.com/mgonzalezlopezudc/inet/commit/28b28191beae489de939368e8a9fd3395b5592be) | CoAP |
| `feat/coap-dtls` | [63e7167fa5](https://github.com/mgonzalezlopezudc/inet/commit/63e7167fa527663cb57ac5a43f334d3473dda2f0) | Binding after `f6cf8efd45` |
| `review/ieee802154-01-foundation` | [1c999e8609](https://github.com/mgonzalezlopezudc/inet/commit/1c999e8609b85db704cc701fa42bd0d48f4b31e8) | Updated foundation |
| `review/ieee802154-12-enhanced-superframe` | [28aa65083a](https://github.com/mgonzalezlopezudc/inet/commit/28aa65083a01a7b2ebee8fe82077166333dc2f75) | Remaining series after `f8f8559c68` |
| `review/6lowpan-01-ipv6-prerequisites` | [389c04f4ea](https://github.com/mgonzalezlopezudc/inet/commit/389c04f4eae3c3bbbfa0943457be833155a870db) | Updated prerequisites |
| `review/6lowpan-17-selective-recovery` | [b8dbce5fbc](https://github.com/mgonzalezlopezudc/inet/commit/b8dbce5fbcb9fe1b14cc8cc5c7c66e6a7b97855a) | Remaining series after `b6f7199521` |

The first 160 commits replay protocol-specific files, examples, tests and
documentation in series order. The common starting point was `3139b4b2de`.
Shared dependencies appear once. For the two series whose first branches
were updated after their final branches, the updated first branch precedes
the remaining changes. INET's framework history, unrelated edits and
project infrastructure are excluded.

The filter moved `src/inet` to `src/miot` and separated the 6LoWPAN wire
types. It retained authors, dates and commit messages with an added
`INET-Commit` trailer. To find the MIoT change corresponding to a source
commit, run `git log --oneline --grep='^INET-Commit: 63e7167fa5'`.
Subsequent MIoT commits adapt the models and fixtures to the released API.
Historical reports under `doc/` may refer to plans, feature switches and
commands from the original checkout.
