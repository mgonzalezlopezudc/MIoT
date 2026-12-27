# A single compressed IPv6 UDP uplink

Static Context Header Compression (SCHC) lets the two endpoints agree on
header fields in advance. This example sends a serialized IPv6/UDP
datagram through a Class A device, two radio gateways and a network
server. The sensor compresses the packet. The sink checks the entire
reconstructed datagram, including its UDP checksum, against configured
bytes. The LoRaWAN port carries
the eight-bit rule identifier (RuleID) once per frame. Gateway reports are
copies of the same transmission, and the server delivers one copy to the sink.

| Configuration | Input | Expected result |
| --- | --- | --- |
| `Native` | 12-byte reading on port 10 | One native application delivery without IPv6 headers. |
| `Udp` | 12-byte reading, matching source port 61616 | Port 30 carries checksum `a4c8` and 12 bytes. The sink verifies one datagram. |
| `NoMatch` | 3-byte reading, source port 61618 | Port 22 carries the full 51-byte IPv6 packet. The sink verifies one datagram. |
| `ExactFit` | 49-byte reading | 51 payload bytes fit on port 30. The sink verifies one datagram. |
| `SchcTooLarge` | 50-byte reading | 52 payload bytes exceed the DR0 limit. The MAC rejects the request. |

From the repository root, build as in the [LoRaWAN example](../lorawan/README.md),
then run each configuration with a fresh result directory.

```bash
source setenv
make -j4 MODE=debug
out=$(mktemp -d "$MIOT_ROOT/out/schc-XXXXXXXX")
cd examples/schc
for cfg in Native Udp NoMatch ExactFit SchcTooLarge; do
    mkdir "$out/$cfg"
    miot --debug -u Cmdenv -f omnetpp.ini -c "$cfg" -r 0 \
        --result-dir="$out/$cfg" > "$out/$cfg/log" 2>&1 || exit 1
done
echo "$out"
```

Run 0 uses seed 0, DR0, at most one unconfirmed transmission, no server
reply, a 1 s start and a 6 s limit. Inspect the sensor's `SCHC input`,
both gateways' `Report` lines, and the sink's `Verified IPv6 UDP delivery` line and
`verifiedDatagrams` scalar. A server counter alone is not delivery evidence.
The native case uses the ordinary sink and its `Delivery` line instead.
The too-large case should have no sink delivery and should record the MAC
scalar `oversized = 1`.

The [codec](../../src/miot/linklayer/schc/Rule30.cc) uses one fixed uplink rule.
It accepts complete IPv6 packets with a direct UDP next header, consistent
lengths and a nonzero valid UDP checksum. Valid nonmatching packets use
port 22. Rule 30 matches the addresses, ports and fixed header fields in the
[plan](../../doc/project/plans/schc.md). Unknown ports, malformed packets and
bad checksums are rejected. There are no extension headers, downlinks,
fragmentation, CoAP, IPv6 stack integration, or dynamic MAC budget admission.
The existing MAC supplies the final size check. The simulation's LoRaWAN
integrity marker provides no cryptographic protection.
