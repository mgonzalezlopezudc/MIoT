# Sending IPv6 packets over a short radio link

Node 0 hands 13 fragments to the link. Has node 1 received a ping?
In one run the answer is yes. In another, all 13 submissions expire.

The radio can carry only 127 bytes per frame. To send a 1,280-byte
ping, the sender compresses the IPv6 header when it can and divides
the packet into fragments. Check reassembly at the receiver to see
whether it had all the pieces it needed to pass the packet to IPv6.

After [building and activating MIoT](../../README.md#build-on-linux),
run the following commands in `examples/lowpan`.

```sh
out=$(mktemp -d)
for c in General Uncompressed Managed Associated Expired; do
    miot --release -u Cmdenv -c "$c" -r 0 --result-dir="$out"
done
opp_scavetool query -l -T s \
    -f 'name =~ "fragmentSent:count" OR name =~ "reassemblyCompleted:count"
        OR name =~ "nativeFrameTransmissionFailed:count"' "$out"/*.sca
```

## Count one direction at a time

[LowpanNetwork](LowpanNetwork.ned) connects two stationary nodes. The
request starts at node 0. Its 1,232 data bytes, eight ICMPv6 bytes and
40 IPv6 bytes fill the IPv6 maximum transmission unit (MTU). The reply
makes a second trip in the opposite direction.

| Configuration | Fragments from node 0 | Reassemblies on node 1 | Why? |
| --- | ---: | ---: | --- |
| `General` | 13 | 1 | Stateless header compression uses the link addresses. |
| `Uncompressed` | 14 | 1 | The dispatch byte `0x41` precedes a full IPv6 header. |
| `Managed` | 13 | 1 | A configured IEEE 802.15.4 MAC handles each request. |
| `Associated` | 13 | 1 | The device scans and joins the PAN before the ping at 200 ms. |
| `Expired` | 13 | 0 | All 13 submissions fail at the link with a 3 ms lifetime. |

The [shared link settings](link.inc) map IPv6 neighbors to extended
addresses. Native links use a dedicated medium and static neighbors in
place of ordinary Neighbor Discovery. The compact MAC sends unsecured
frames at 250 kbit/s within one personal area network (PAN). It uses
extended unicast addresses and a short broadcast address. The frame
budget depends on the destination. The IPv6 MTU stays at 1,280 bytes.

## Carry two applications

```sh
miot --release -u Cmdenv -f telemetry.ini -c General -r 0
miot --release -u Cmdenv -f telemetry.ini -c Gateway -r 0
miot --release -u Cmdenv -f secure.ini -c Associated -r 1
miot --release -u Cmdenv -f secure.ini -c AssociatedLegacy -r 1
miot --release -u Cmdenv -f secure.ini -c AssociatedGateway -r 1
```

![CoAP crosses the link twice per read. The broker and subscriber use loopback on node 1.](../../doc/src/users-guide/figures/two-paths.svg)

[telemetry.ini](telemetry.ini) reads `/sensors/temp` twice. `Gateway`
adds an MQTT-SN publication of `23.5`. Node 1 hosts the gateway, broker
and subscriber. The two MQTT connections use TCP loopback.

[secure.ini](secure.ini) adds modeled DTLS to CoAP. `Associated` uses
DTLS 1.3 and `AssociatedLegacy` uses 1.2. Node 1 starts PAN 4660.
After joining, node 0 keeps the extended address bindings for IPv6.
Check for one establishment and zero dropped records per endpoint.
`AssociatedGateway` adds the publication. Managed runs 0 and 1 use
typed and serialized radio frames respectively. For the compact MAC,
choose `General` or `Legacy` with run 0.

## Cross a second PAN

```sh
miot --release -u Cmdenv -f route.ini -c General -r 0
```

![The middle node reassembles fourteen fragments before routing and sending fourteen new ones.](../../doc/src/users-guide/figures/lowpan-route.svg)

[route.xml](route.xml) assigns the addresses and routes. Each PAN has
its own neighbor table. Node 1 reassembles the datagram, decrements
the IPv6 Hop Limit and fragments the packet for its other interface.
The sink on node 2 receives one 1,232-byte UDP payload.

## Inspect the bytes

Keep transport and ICMPv6 checksums set to `computed`. Compressed UDP
headers carry the checksum. Declared checksums are simulation metadata.
The [DTLS record format](../../INTEGRATION.md#dtls-on-byte-oriented-links)
preserves lengths and exposes plaintext.

For a network built around 48-bit aliases, pair `Ieee802154LowpanInterface`
with `LowpanLinkDomain` and supply collision-free aliases. This is a
compatibility mapping. The [original peer experiment](../../doc/project/evidence/protocol/6lowpan/checks/peer/README.md)
checked native fragmented UDP with global addresses against a pinned ns-3
peer. That peer reconstructed fully omitted EUI addresses differently.
The result applies only to the tested exchange.
