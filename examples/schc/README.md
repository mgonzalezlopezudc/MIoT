# Carry IPv6 and UDP over LoRaWAN with SCHC

Static Context Header Compression (SCHC) lets the two endpoints agree on
header fields in advance. Start with one uplink, then try
[live UDP sockets](#live-ipv6-endpoints) and a
[Class A echo](#return-a-udp-sample-through-class-a).

## Send one compressed uplink

The first example sends a serialized IPv6/UDP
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
The single-uplink cases use the uplink rule. The live echo cases use both
directions. Supply the same context at each end with the `rules` string
parameter. Each line is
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
reverse local path unless the asynchronous downlink is enabled. Both UDP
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

The single-frame live configurations have no extension headers or CoAP.
The opt-in uplink fragmentation cases are described below.
The source requests MAC results with an ID, a budget and
a size-rejection flag. Completion records the end of attempts and
receive windows. Check the destination socket separately for delivery.
In `LiveNoMatch` the UDP payload arrives by 6 s, but the second window
would close after the run ends. A stalled join or exhausted frame
counter may also leave a request unresolved.

## Return a UDP sample through Class A

In `LiveEcho` the destination UDP socket echoes the sample. The server
can still reserve a transmission after the uplink has reached the
application. In the first receive window (RX1), the source gets its
original 12 bytes back. A 1 s processing delay moves the reply to the
second window (RX2).

The [SCHC adapter](../../src/miot/linklayer/schc/SchcLive.cc) learns the
device address and session generation from an uplink and looks them up
by the IPv6 destination of the reply. Each device needs a distinct IPv6
source address. The [network server](../../src/miot/applications/lorawan/NetworkServer.cc)
keeps a bounded queue per device. It can reserve at most one downlink
per uplink. Native acknowledgements, MAC commands and configured replies
take priority. These examples disable configured replies. These echo cases do not use fragmentation control.

| Configuration | Observation |
| --- | --- |
| `LiveEcho`, `LiveEchoRx2` | Gateway A transmits the echo in RX1 or RX2 according to application delay. |
| `LiveEchoMiss` | Both windows close before the reply is ready. The queued reply expires. |
| `LiveEchoDeferred` | A later uplink opens a new opportunity before the queued reply expires. |
| `LiveEchoTwoDevices` | Both devices receive echoes while sharing UDP ports and starting counters. |
| `LiveEchoSessionReplacement` | A new over-the-air session replaces a preconfigured session at the same device address. The server discards the old queue and opportunities. |

### How late can a reply arrive?

The four boundary cases disable gateway B's downlink budget. For this
DR0 run the 12-byte echo occupies 15 bytes after compression and 28
bytes in the complete radio frame. The 83-byte backhaul packet takes
6.64 µs to serialize at 100 Mbit/s. Add 9.99448 ms of propagation and
10 ms of gateway preparation. Subtracting the total of 20.00112 ms
from each target transmit time gives the last feasible server decision.

| Window | Gateway A target | Server deadline | At the deadline | 1 ps later |
| --- | ---: | ---: | --- | --- |
| RX1 | 3.64659736 s | 3.62659624 s | `LiveEchoRx1Deadline` uses RX1 | `LiveEchoRx1Late` uses RX2 |
| RX2 | 4.64659736 s | 4.62659624 s | `LiveEchoRx2Deadline` uses RX2 | `LiveEchoRx2Late` has no reservation through 10 s |

Changing the reply length or link delays changes the deadlines.
Run the [ten checks](../../tests/check-schc-downlinks.py) from the
repository root after building release. The checker prints the directory
containing the logs and results.

```bash
source setenv
python3 tests/check-schc-downlinks.py --mode release
```

## Recover a fragmented uplink

`LiveFragment` sends a 50-byte reading through the same IPv6 sockets. The
53-byte SCHC packet consists of rule 30, the UDP checksum and the reading.
The device fragments it on port 20. A regular fragment contains five
10-byte tiles, and an All-1 fragment contains the remaining three bytes
and a CRC-32 reassembly check sequence (RCS). The gateway checks that
sequence before delivering the datagram. The first regular frame takes
2.793472 s on air. At 1% band duty the two transmissions begin at
1.0000084 s and 280.3472084 s. The extra 8.4 µs before the first
transmission is serialization on the local link to the device. Both
gateways forward each uplink, and the server deduplicates their copies
before reassembly.

The sender first requests transmission without fragmentation. If the
MAC rejects it for size, the reported current budget determines the
fragment sizes. This rejection consumes no airtime or frame counter.
Each later fragment is checked against the current MAC budget again. The
regular fragments can be split when that budget shrinks. If an All-1
or a single tile cannot fit, this example stops the transfer. The sender permits one
fragmented uplink at a time. It discards another datagram while
that transfer is active. Reassembly is keyed by device address and
session generation.

| Configuration | What to look for |
| --- | --- |
| `LiveFragment` | A 300 s run with the 1% band duty limit and one verified UDP delivery. |
| `LiveFragmentRepair` | The second regular fragment is discarded after gateway deduplication. The bitmap identifies five missing tiles. The sender retransmits them and sends an empty ACK request. |
| `LiveFragmentWindow`, `LiveFragmentWindowRepair` | A 700-byte reading spans two windows. Both endpoints enable feedback after each full window. The latter also repairs the missing tiles before continuing. |
| `LiveFragmentWindowEnd`, `LiveFragmentWindowEndRepair` | The same two-window reading requests feedback at the end of the datagram, with and without a lost fragment. |
| `LiveFragmentLostAck`, `LiveFragmentAbort` | Drop one or eight positive acknowledgments. The receiver delivers once. After eight attempts without feedback the sender sends Sender-Abort. |
| `LiveFragmentTimerInsideWindow` | A 200 ms retransmission timer expires during the Class A exchange. The sender waits for the receive windows, and an acknowledgment can cancel the retry. |
| `LiveFragmentBadRcs`, `LiveFragmentExpiry` | A failed RCS check with all tiles present triggers Sender-Abort (ff). Inactivity triggers Receiver-Abort (ffff). Neither run delivers a verified UDP datagram. |
| `LiveFragmentReuse`, `LiveFragmentAbortReuse`, `LiveFragmentExpiryReuse` | A later reading uses the same rule after successful completion, sender abort, or receiver expiry. |

The default retransmission and inactivity timers are 12 hours.
`LiveFragmentFast` and its descendants relax the band duty limit and
use a 6 s retransmission timer and a 300 s inactivity timer unless
overridden. The expiry cases reduce inactivity to 1 s. The reuse case
restores 300 s for the next transfer.

The retransmission timer starts at MAC transmission. If it expires
during the exchange, the sender waits for the receive windows to finish.
An acknowledgment can still cancel the retry. SCHC control and application
replies share a first-in, first-out downlink queue behind native server
traffic. LoRaWAN confirmations remain separate.

This profile supports four windows of 63 tiles with no datagram tag.
It places the last tile only in All-1. A data-bearing All-0 carries ten
bytes after the header. An empty acknowledgment request has the same
header and no tile bytes.

Run the fixed-seed checks after building. Each configuration has its own
result directory, and the checker reports that directory.

```bash
source setenv
python3 tests/check-schc-uplink.py --mode debug
```
