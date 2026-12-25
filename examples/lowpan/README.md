# 6LoWPAN examples

After building MIoT in debug mode, run these configurations from this directory.

```
miot --debug -u Cmdenv -f omnetpp.ini -c General -r 0
miot --debug -u Cmdenv -f omnetpp.ini -c Uncompressed -r 0
```

Two IPv6 hosts exchange a 1280-octet echo datagram using native IEEE 802.15.4
extended addresses, FCS, acknowledgments and RFC 4944 fragmentation. `General`
uses stateless IPHC. `Uncompressed` uses the 0x41 dispatch. The IPv6 MTU stays
1280 regardless of the destination-dependent MAC payload capacity.

The domain supplies static IPv6 next-hop bindings. Native interfaces suppress
ordinary Neighbor Discovery and require stationary radios on a dedicated
medium. The default MAC uses unsecured, same-PAN frames at 250 kbit/s with
extended unicast addresses and short broadcast. Compressed UDP headers carry
the checksum.

## Managed MAC and modeled DTLS

```sh
miot --debug -u Cmdenv -f omnetpp.ini -c Managed -r 1
miot --debug -u Cmdenv -f secure.ini -c Associated -r 1
miot --debug -u Cmdenv -f secure.ini -c AssociatedLegacy -r 1
miot --debug -u Cmdenv -f secure.ini -c AssociatedGateway -r 1
```

`Managed` sends the ping through the IEEE 802.15.4 MAC service on a configured
PAN. Each direction takes 13 fragments. In `Expired` the sender has only 3 ms
to deliver each fragment. All 13 fail and the peer receives none.

`Associated` starts with unassociated MACs. Node 1 starts PAN 4660, node 0
scans and joins, then the client reads `/sensors/temp` twice over DTLS 1.3.
`AssociatedLegacy` selects DTLS 1.2. Both versions use the same managed MAC
and keep the configured extended addresses for IPv6. Run 0 uses typed
radio frames and run 1 serializes them. Each endpoint should establish
one DTLS association with zero dropped records.

`AssociatedGateway` adds the MQTT-SN and MQTT workload described below.
The CoAP endpoints opt into the [DTLS simulation byte format](../../INTEGRATION.md#dtls-on-byte-oriented-links).
Its payload is visible in captures. For the compact MAC, run `secure.ini`
with `General` or `Legacy` and `-r 0`.

## Compatibility

The legacy compatibility interface remains available as
`Ieee802154LowpanInterface`, with `LowpanLinkDomain` and explicit collision-checked
48-bit aliases. It is not a native wire format. Native capture decoding and a
pinned ns-3 exchange of fragmented global-address UDP vectors pass independently.
The peer reconstructs fully elided EUI addresses differently; broader interoperability
remains outside that exchange's evidence. See the
[peer evidence](../../doc/project/evidence/protocol/6lowpan/checks/peer/README.md).

## Telemetry

The same link can carry two CoAP requests and a concurrent MQTT-SN publication.
In `Gateway` the broker, gateway and subscriber share node 1. The sensor on
node 0 publishes the reading `23.5` and reads the CoAP resource twice. The
MQTT connection uses TCP loopback on node 1.

```sh
miot --debug -u Cmdenv -f telemetry.ini -c General -r 0
miot --debug -u Cmdenv -f telemetry.ini -c Gateway -r 0
```

## Route over two PANs

The route-over example uses explicit IPv6 addresses and routes in
`route.xml` and distinct native neighbor tables on each PAN.

```
miot --debug -u Cmdenv -f route.ini -c General -r 0
```

Its UDP sink receives one 1232-byte application payload (1280 bytes including
IPv6 and UDP headers). The router reassembles before forwarding with a decreased
Hop Limit, then compresses and fragments for its other interface.

Keep transport and ICMPv6 checksum modes set to `computed` when validating wire
bytes. INET's declared checksum mode is simulation metadata and does not produce
a checksum suitable for an external decoder or peer.
