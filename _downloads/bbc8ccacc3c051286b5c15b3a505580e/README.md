# A single compressed IPv6 UDP uplink

Static Context Header Compression (SCHC) lets the two endpoints agree on
header fields in advance. This example sends a serialized IPv6/UDP
datagram through a Class A device, two radio gateways and a network
server. The sensor compresses the packet. The sink checks the entire
reconstructed datagram, including its UDP checksum, against configured
bytes. The LoRaWAN port carries the eight-bit rule identifier (RuleID) once per frame. Gateway reports are
copies of the same transmission, and the server delivers one copy to the sink.

| Configuration | Input | Expected result |
| --- | --- | --- |
| `Native` | 12-byte reading on port 10 | One native application delivery without IPv6 headers. |
| `Udp` | 12-byte reading, matching source port 61616 | Port 30 carries checksum `a4c8` and 12 bytes. The sink verifies one datagram. |
| `NoMatch` | 3-byte reading, source port 61618 | Port 22 carries the full 51-byte IPv6 packet. The sink verifies one datagram. |
| `ExactFit` | 49-byte reading | 51 payload bytes fit on port 30. The sink verifies one datagram. |
| `SchcTooLarge` | 50-byte reading | 52 payload bytes exceed the DR0 limit. The MAC rejects the request. |
| `TwoOptionBytes` | 12-byte reading followed by 49-byte reading | A downlink requests a two-byte MAC answer. The 51-byte residue no longer fits the 49-byte budget. |

From the repository root, build as in the [LoRaWAN example](../lorawan/README.md),
then run each configuration with a fresh result directory.

```bash
source setenv
make -j4 MODE=debug
out=$(mktemp -d "$MIOT_ROOT/out/schc-XXXXXXXX")
cd examples/schc
for cfg in Native Udp NoMatch ExactFit SchcTooLarge TwoOptionBytes; do
    mkdir "$out/$cfg"
    miot --debug -u Cmdenv -f omnetpp.ini -c "$cfg" -r 0 \
        --result-dir="$out/$cfg" > "$out/$cfg/log" 2>&1 || exit 1
done
echo "$out"
```

The first five cases use seed 0, DR0, at most one unconfirmed transmission,
no server reply, a 1 s start and a 6 s limit. Inspect the sensor's `SCHC input`,
both gateways' `Report` lines, and the sink's `Verified IPv6 UDP delivery` line and
`verifiedDatagrams` scalar. A server counter alone is not delivery evidence.
The native case uses the ordinary sink and its `Delivery` line instead.
The too-large case should have no sink delivery and should record the MAC
scalar `oversized = 1`. `TwoOptionBytes` runs to 15 s, delivers its first
reading and rejects the second with the same scalar. Its configured
downlink and relaxed duty limit let the sensor submit a second packet
at 9 s. Look for MAC results with request IDs 0 and 1 and budgets 51
and 49. The second rejection consumes no uplink counter.

The [codec](../../src/miot/linklayer/schc/Rule30.cc) supports configured
field descriptors for IPv6/UDP, including direction, field occurrence,
length, target, matching operator and action. The default rule is 30. Its
uplink matches the addresses, ports and fixed fields in the
[plan](../../doc/project/plans/schc.md). Its downlink swaps the wire
positions of the device and application and transmits the Hop Limit.
The example modules currently use the uplink direction. A context can be
provided to both modules with their `rules` string parameter. Each line is
`port field length occurrence direction target match action`, with direction
`up` or `down`, target as left-aligned hexadecimal or `-`, match `equal` or
`ignore`, and action `not-sent`, `value-sent` or `compute-length`. All
IPv6/UDP fields must be described once per direction. The checksum must be
sent. Lengths may be computed. When several rules match, the lowest port
wins. Ports 10, 20, 21 and 22 are reserved. Empty `rules` selects the built-in
context. Both endpoints must use the same context.

The codec accepts complete IPv6 packets with a direct UDP next header,
consistent lengths and a nonzero valid UDP checksum. Valid nonmatching
packets use port 22. Unknown ports, malformed packets, nonzero padding and
bad checksums are rejected. The MAC logs its rate, option length and current
application budget at each new transmission, including when a request is
rejected. The simulation's LoRaWAN integrity marker provides no cryptographic protection.

## Live IPv6 endpoints

`LiveUdp` sends the 12-byte reading from an INET UDP socket through an
IPv6 host, the Class A MAC, both gateways and the network server to a second
IPv6 host and UDP socket. The adapter strips the host's local PPP framing
before compression and reconstructs it for the receiver. The radio carries only the LoRaWAN frame. Configured addresses and point-to-point routes provide
the virtual link. The adapter drops unrelated IPv6 control packets and the
reverse local path. Both UDP
endpoints compute and check their checksums. Inspect `Live IPv6 input`,
`Live IPv6 output`, both gateway reports and `Verified live UDP delivery`.
The input and output datagrams should match, including checksum `a4c8`.

`LiveNoMatch` changes the source port and sends three bytes, so the complete
51-byte IPv6 packet fits on port 22 at DR0. For a comparison using the same
12-byte reading, `LiveComparableCompressed` and `LiveUncompressed` both use
DR3. The latter sends the complete 60-byte datagram on port 22.
The compressed variant sends 14 bytes on port 30. A [three-way comparison](../../showcases/lorawan/environment/README.md)
also measures radio energy at DR0 for a shorter reading.

Run the live cases from the repository root after building debug.

```bash
source setenv
out=$(mktemp -d "$MIOT_ROOT/out/live-schc-XXXXXXXX")
cd examples/schc
for cfg in LiveUdp LiveNoMatch LiveComparableCompressed LiveUncompressed; do
    mkdir "$out/$cfg"
    miot --debug -u Cmdenv -f omnetpp.ini -c "$cfg" -r 0 \
        --result-dir="$out/$cfg" > "$out/$cfg/log" 2>&1 || exit 1
done
grep -E 'Live IPv6|Verified live|SCHC MAC result' "$out"/*/log
```

The live path has no extension headers, fragmentation, CoAP or reverse UDP
delivery. The source requests MAC results with an ID, a budget and
a size-rejection flag. Completion records the end of attempts and
receive windows. Check the destination socket separately for delivery.
In `LiveNoMatch` the UDP payload arrives by 6 s, but the second window
would close after the run ends. A stalled join or exhausted frame
counter may also leave a request unresolved.
