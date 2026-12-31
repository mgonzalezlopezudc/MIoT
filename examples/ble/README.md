# Discover a Bluetooth LE sensor and follow one reading

In `Active` the scanner learns an address at **10.152 ms** and the name
`MI` at **10.788 ms**. In a separate connection, `LostAck` transmits the
same reading twice. The subscriber receives **one** application sample.
Use the first experiment to study where the time goes and the second to
see which layer removes the duplicate.

From the MIoT root with OMNeT++ 6.5.0 and INET 4.8.0 built in the matching mode, run

```bash
source setenv
make MODE=debug -j4
cd examples/ble
out=$(mktemp -d "$MIOT_ROOT/out/ble-active.XXXXXX")
miot --debug -u Cmdenv -f omnetpp.ini -c Active -r 0 --result-dir="$out" \
    --cmdenv-express-mode=false --cmdenv-event-banners=false \
    '--cmdenv-log-prefix=[%l] time=%t module=%M ' > "$out/log" 2>&1
grep ' BLE ' "$out/log"
```

For the connected trace repeat with a fresh directory and `-c LostAck`.
The module names stay fixed. In connection experiments `scanner[0]`
initiates the connection and becomes the Central. It hosts the sensor.
The advertiser becomes the Peripheral and runs the subscriber.

## What fits in 788 µs?

The [radio](../../src/miot/physicallayer/wireless/ble/) records complete
LE 1M bytes before whitening. Bit zero of each displayed byte goes first.
The packet includes a preamble, four-byte Access Address, two-byte header,
payload and three-byte CRC. The [codec](../../src/miot/linklayer/ble/BlePacket.cc)
packs the CRC in transmission order. Whitening would change the bit pattern
without changing the airtime, so this packet model omits the transformation.

| Channel 37, seed 0 | Start (ms) | End (ms) | Bytes including overhead |
| --- | ---: | ---: | --- |
| ADV_IND | 10.000 | 10.152 | `aa d6be898e 2009 019078563412 020106 9d7ded` |
| SCAN_REQ | 10.302 | 10.478 | `aa d6be898e 030c 029078563412 019078563412 e8a4f8` |
| SCAN_RSP | 10.628 | 10.788 | `aa d6be898e 040a 019078563412 03094d49 367323` |

Each octet costs 8 µs. The two 150 µs gaps start at the preceding
packet's end. The first advertisement carries Flags. The name occupies
the final two bytes of the response data, after the length and type.
`Passive` reports just the address. `OtherChannel` starts on 38 and
misses the transmission. In `WrongAddress` the advertiser receives a
CRC-valid request at 10.478 ms addressed to a different device and stays
silent through 20 ms. `Filter` restricts the scanner to a different peer.

`Vector` supplies a complete independent advertisement. `ShortAddress`,
`BadAccess` and `BadCrc` isolate the address length, Access Address and
checksum checks. In `Late` the radio starts listening 1 µs after the first
bit. There is no decoded packet to pass up. Compare this with the explicit
CRC failure in `BadCrc`.

## How much listening buys earlier discovery?

Both runs use 40 ms scan intervals rotating through 37, 38 and 39.
Each advertiser starts uniformly within the first 100 ms and draws a new
0–10 ms delay once per subsequent 100 ms interval. It transmits at offsets
0, 2 and 4 ms even after answering a request. `Three` checks this schedule
without a scanner and `ThreeActive` includes the response.

The [checker](check.py) compared every offered advertisement time and
channel within each of 100 seed pairs (0–99). The horizon was 5 s with
no warmup. Name times are measured from simulation start among successes.
Receiver time includes the whole run for all 100 scanners in each group.

| Window | Names | Address only | Mean first name (ms) | Median (ms) | Mean receiver time (s) |
| --- | ---: | ---: | ---: | ---: | ---: |
| 5 ms | 99/100 | 1 | 942.625 | 722.734 | 0.624638 |
| 20 ms | 100/100 | 0 | 102.655 | 93.524 | 2.499634 |

Seed 80 explains the short-window miss. The first valid packet ended at
1.964753 s, leaving about 247 µs before listening stopped. The controller
reserves 853 µs after an advertisement for both gaps, a request, a maximum
legacy response and a 1 µs guard. All three receptions came too late in
their windows. A successful scanner keeps scanning but suppresses duplicate
reports and further requests for the same advertiser. It spends 366 µs
outside receive mode for the request gap, transmission and turnaround.

The accepting filter admits any public peer. Duplicate history starts
empty and distinguishes advertisement and response by peer. The controller
uses the example backoff in [Vol 6 B §4.4.3.2](https://www.bluetooth.com/wp-content/uploads/Files/Specification/HTML/Core-54/out/en/low-energy-controller/link-layer-specification.html).
Count and upper limit start at one. Two consecutive failures double the
limit up to 256 and two consecutive successes halve it down to one.
The next count is uniform from one through that limit. The advertiser
uses RNG 0, the scanner uses 1 for backoff and 2 for optional packet errors.
`Collision` maps scanner zero's backoff to 3 and scanner one's error stream
to 4. A 115 ms advertising interval and fixed 5 ms delays put all three
advertisements in channel-37 windows. Requests collide at 10.302 and
130.302 ms. With counts 1 and 2, only scanner zero requests at 250.302 ms
and receives the name at 250.788 ms.

## How do the radios meet again?

In `Connect` the initiator sends CONNECT_IND from 10.302 to 10.654 ms.
Both ends create a connection. The first Central packet starts 2.5 ms
later at 13.154 ms. The interval is 30 ms, latency zero, subrate one and
supervision timeout 500 ms. The Access Address is `0x9a328370` and CRC
initialization is `0x123456`. Use the Access Address, time and event
counter to correlate packets. The local handles 3 and 2 stay inside their
respective devices.

| Run | Channel selection | Channels from event zero |
| --- | --- | --- |
| Connect | Algorithm 2, all enabled | 4 23 21 29 30 30 17 35 27 9 11 5 |
| Sparse2 | Algorithm 2, only 1 and 2 | 1 2 1 2 1 2 1 2 1 2 1 2 |
| Sparse | Advertiser clears ChSel, algorithm 1 | 2 1 2 for unmapped 5 10 15, with event 1 dropped |
| InitiatorCsa1 | Initiator clears ChSel | 5 10 15 |
| Map | Change from {4,35} to {9,27} at event 8 | 4 35 4 35 4 35 4 35 **27 9 9 27** |

The [native fixture](../../tests/unit/BlePacket.test) also supplies counters
across wraparound. It checks the selector directly. For a live wrap check
run `Connect` in release with `--sim-time-limit=491.544s`,
`'--*.scanner[0].controller.intervalUnits=6'` and
`'--*.advertiser.controller.dropEvent=65535'`. At this 7.5 ms interval
both radios selected 2, 5, 4 and 23 for counters 65534, 65535, 0 and 1.
The Peripheral missed event 65535 and received the retry in event 0.

In `MissingConnect`
only the Central creates a connection and gives up after six events.
`MissingFirst` acquires timing at event 1. In `CorruptFirst` the Peripheral
recognizes the Access Address at event 0 and establishes timing despite a bad
CRC. It keeps its expected sequence bit and supervision deadline. The ATT
read first reaches the host at 43.290 ms on retry. `FirstData` delivers
it at 13.290 ms.

`Supervision` drops both directions after event 0. The Peripheral loses
the link at 513.234 ms and the Central at 513.464 ms, each 500 ms after
its last valid reception. `CorruptRestore` leaves those times unchanged.
In `Restore` a valid packet at event 16 moves only the Peripheral's loss
to 993.234 ms. `InEvent` uses 120 ms and defers loss to the local event
close. `Terminate` exchanges an explicit termination and acknowledgment.
`Invalid` deliberately fails at startup because 100 ms equals twice the
50 ms interval. `Valid` accepts 110 ms. `InvalidUpdate` rejects the same
boundary on a live link and `Update` applies the valid change at event 8.

## Why does the application see one reading?

The [controller](../../src/miot/linklayer/ble/) owns sequence bits, retries,
channel selection and the one-radio calendar. The [host](../../src/miot/applications/ble/)
uses local typed commands and completion events, Basic L2CAP on fixed
channel 4, the Attribute Protocol (ATT) and a static Generic Attribute
Profile (GATT) database. The controller queues up to eight outgoing
fragments plus the pending transmission. A host receives only accepted
new fragments. The subscriber discovers handles over the link.

| LostAck event | Peripheral observation | Time (ms) |
| --- | --- | ---: |
| 2 | Primary service spans handles 1–4 | 73.442 |
| 4 | Characteristic declaration points to value 3 | 133.450 |
| 6 | Client Characteristic Configuration descriptor at 4 | 193.314 |
| 8 | Reading absent handle 65535 returns Invalid Handle | 253.306 |
| 10 | Writing value 3 returns Write Not Permitted | 313.306 |
| 12 | The sensor still reads zero | 373.282 |
| 14 | Write of `0x0001` to descriptor 4 completes | 433.274 |
| 16 | Notification `1b 0300 01` reaches host and subscriber | 493.298 |
| 17 | Same data received again, discarded as a duplicate | 523.298 |

```mermaid
sequenceDiagram
    participant C as Central sensor
    participant P as Peripheral controller
    participant H as Subscriber
    C->>P: Event 16, channel 21, SN 0, MD 0, sample 01
    P->>H: Accept sample 01
    P--xC: Empty reply, NESN 1, dropped at Central
    C->>P: Event 17, channel 10, same SN and bytes
    P-->>C: Empty reply, NESN 1
```

SN identifies the pending packet and NESN tells the sender which sequence
number the receiver expects next. MD means More Data. With MD clear, the
Central opens the next event with the unacknowledged packet. Both copies
are `aa7083329a0208040004001b0300015b6cec`. Ten further events carry
empty traffic. `Notify` needs one transmission. In `Full` the Peripheral
models an occupied receive buffer for event 16, replies with NESN 0 and
delivers nothing until event 17. Here the Central receives the first reply
so its own NESN changes on retry.

## Where do packet and transaction limits apply?

* `Twenty`, `Mtu23` and `Mtu64` use a scripted subscriber with known
  handles. At ATT MTU 23 the three notification header bytes leave room
  for 20 value bytes. A 21-byte value loses the last byte in the
  notification. After both sides exchange MTU 64 the same value fills
  28 bytes including four L2CAP bytes. A 27-byte start and a one-byte
  continuation deliver one intact sample.
* `Reassembly` sends an unexpected continuation, replaces a partial
  transfer, overruns a declared length, exceeds the MTU and disconnects
  partway through another transfer. No complete ATT message reaches the peer.
* `Timeout` withholds the discovery response while link packets continue.
  The request fails at 30.013234 s and the client refuses a new read at
  30.044401 s. A new connection creates a fresh bearer.
* `Reconnect` disables notifications, reads back sample 2, observes ten
  quiet events and enables notifications again. After non-bonded reconnect
  the client reads zero from the descriptor before any write, then reads
  sample 3 and observes another ten quiet events. The sensor takes the
  two independent measurements at the close of event 18 on the first
  connection and event 8 on the second.
* `Indicate` selects `0x0002`. Link acknowledgments continue while the
  first ATT confirmation waits two events. The server holds a second
  indication until confirmation and the client receives samples at 493.298
  and 613.298 ms.

## Reproduce the comparisons

From the repository root, build both modes and run the explicit checks.
The script prints the fresh output directory with each configuration's
log and scalars. `--paired` adds the 200 runs and writes `paired.csv`.

```bash
source setenv
for mode in debug release; do
    make MODE="$mode" -j4
    MODE="$mode" tests/run-test tests/unit/BlePacket.test
    python3 examples/ble/check.py --mode "$mode" --paired
done
```

These are model regressions for the [BLE1–BLE6 plan](../../doc/project/plans/bluetooth-le.md).
The reference is [Core 5.4 amended June 2024](https://www.bluetooth.com/specifications/specs/core-specification-amended-5-4/),
including updates 18552, 27096, 27195, 28108, 28936, 29015 and 29774.
They concern CIS parameters, encryption, RF requirements, HCI commands,
isochronous SDUs and subrating dependencies outside the exercised profile.
The [link rules](https://www.bluetooth.com/wp-content/uploads/Files/Specification/HTML/Core-54/out/en/low-energy-controller/link-layer-specification.html)
are in Vol 6 B §§1–4. The host uses Vol 3 A §3.1
[Basic L2CAP](https://www.bluetooth.com/wp-content/uploads/Files/Specification/HTML/Core-54/out/en/host/logical-link-control-and-adaptation-protocol-specification.html),
Vol 3 F §§3.3–3.4 [ATT](https://www.bluetooth.com/wp-content/uploads/Files/Specification/HTML/Core-54/out/en/host/attribute-protocol--att-.html)
and Vol 3 G §§3.3.3.3 and 5.2 [GATT](https://www.bluetooth.com/wp-content/uploads/Files/Specification/HTML/Core-54/out/en/host/generic-attribute-profile--gatt-.html).

The [network](BleNetwork.ned) uses co-located stationary devices, zero
propagation time, 1 mW transmit power, −90 dBm sensitivity, −110 dBm noise,
a 6 dB minimum signal-to-noise-and-interference ratio and no capture on
co-channel overlap. Retuning and direction changes each budget 40 µs.
The radios use INET's scalar medium without modulation-specific error
curves. Clocks are ideal except in `Drift`, which uses +400 ppm Central and
−350 ppm Peripheral. The Peripheral widens its listen window for a 500 ppm
peer clock, its own configured error and 32 µs total timing allowance.

The model serves one unencrypted connection, normally one packet pair per
event, with a final acknowledgment when the Peripheral terminates. The
fixed database supports the discovery requests used here and one request
and one indication at a time. The experiments exclude calibration, adjacent
channels, other radio technologies, extended advertising, privacy, bonding,
encryption, other PHYs, full mesh and IP stacks. They do not establish Bluetooth
qualification or predict discovery rates in a specific deployment.

## Credit-based channel and an IPv6 compression vector

`CreditChannel` establishes one dynamic LE L2CAP channel using example SPSM
`0x0080`, CID `0x0040`, MTU 1280 and MPS 23. The initiating host sends a
32-byte SDU in two K-frames. The first K-frame includes the two-octet SDU
length; the receiver returns one credit after consuming each K-frame. Look for
`credit-open`, `credit-tx`, `credit-grant` and `credit-sdu` in the log. This
is a small scripted endpoint: it does not discover the example SPSM through
GATT, provide general error recovery or expose a socket API. The controller's eight-fragment queue remains unchanged.
The frame and signaling formats follow Core 5.4 Vol 3 A §§3.4 and 4.22–4.24.

`Ipv6Compressed` builds an IPv6/UDP datagram and transmits it over SPSM
`0x0023` (IPSP). `udpSourcePort`, `udpDestinationPort` and the hexadecimal
`udpPayload` configure the datagram. The sender derives both link-local IPv6
addresses from the configured Bluetooth addresses, computes the mandatory UDP
checksum and encodes the IPv6 header using LOWPAN_IPHC. The receiver derives
the addresses independently, validates the UDP length and checksum, and logs
the reconstructed IPv6 packet and UDP payload. `Ipv6Segmented` uses a 32-byte
payload to exercise multiple K-frames. The supported encoding elides
the link-local addresses, traffic class and flow label, uses hop limit 64, and
uses LOWPAN_NHC to elide the UDP length while carrying the ports and checksum. The example's addresses are
`fe80::1234:56ff:fe78:9002` and `fe80::1234:56ff:fe78:9001`. See
[RFC 6282 §3.1](https://www.rfc-editor.org/rfc/rfc6282.html#section-3.1)
and [RFC 7668 §§3.2.2, 3.2.4](https://www.rfc-editor.org/rfc/rfc7668.html#section-3.2.2).
The receiver supports only this IPHC form; the example has no IPSS service
discovery, neighbor discovery, UDP socket API, general IP interface or full
IPSP/IPv6 stack. The configured peer address must match the peer controller.

## Modeled Mesh advertising and flooding

`ManagedFlood` sends a modeled Network PDU from node 1 across a three-node
line. The Network PDU contains IVI/NID, CTL/TTL, sequence, source and
destination fields, a configurable lower-transport PDU, and a four-byte
simulated security marker. It is placed in a Mesh Message AD structure. Each
node schedules three advertisements at 20 ms intervals, including the first;
`transmitCount` and `retransmitInterval` change these settings. The model
accounts for the LE 1M airtime of a legacy advertisement and each explicit
link adds 1 ms. Node 2 relays the first accepted copy, node 3 delivers it,
and subsequent copies are suppressed. A unicast destination never relays a
packet addressed to itself.

`FloodLocalDestination` addresses node 2, which delivers the message without
relaying it to node 3. `FloodGroup` addresses group `0xc001`, to which node 3
subscribes; group delivery does not prevent relaying. `FloodTtlZero` limits
propagation to one hop. `FloodTtlOne` shows that an originating node suppresses
TTL 1, which is reserved for a relayed PDU at the advertising output. Run any
configuration with the same command as above, changing `-c` to its name. The
packet layout and bearer choice follow the [Mesh Protocol 1.1 specification](https://www.bluetooth.com/wp-content/uploads/Files/Specification/HTML/MshPRT_v1.1/out/en/index-en.html),
sections 3.4 and 3.3.

This is a bounded simulation model, not an interoperable Bluetooth Mesh stack.
The Network PDU is plaintext and its four-byte `MIOT` marker is neither a
cryptographic NetMIC nor authentication; there is no encryption, privacy
obfuscation, key management, provisioning or access model. The bounded segmentation illustration is described below. The
lower-transport PDU is opaque and must be 1–16 bytes. The deterministic
retransmission interval does not model advertising randomization, channel
rotation or collisions; ideal explicit links stand in for the radio medium.
Replay state keeps only the greatest sequence number per source and does not
model IV indexes or persistence. These experiments therefore cannot establish
interoperability, realistic radio performance or Bluetooth qualification.


`CreditMultiple` opens two concurrent channels, each with its own local and
remote CID, credits, SDU reassembly and transmit offset. After each received
SDU the receiver sends an L2CAP Disconnection Request and both endpoints
release the corresponding channel after the exchange. The example sends the
same configured SDU on each channel. It permits one through four outgoing
channels, and still omits signaling timeouts and general recovery from
malformed frames. `creditSduReceived` counts completed SDUs per host.

### Negotiate several channels in one exchange

`EnhancedChannels` uses a single Enhanced Credit Based Flow Control
connection request. The scanner asks for five channels using identifiers
64 through 68. The advertiser returns identifiers 80 through 84 in the
corresponding positions. Keeping the two ranges separate makes direction
visible in the log. The scanner then requests a change in its receive
maximum PDU payload size (MPS) from 64 to 96 octets. The request names
the scanner's local channel identifiers 64 through 68. The advertiser
maps these to the corresponding channels at its end. Its own receive
MPS remains 64. The sender in this example puts 62 bytes of the 80-byte
SDU in the first frame and 18 in the second. This conservative split
leaves room for the two-byte SDU length within 64 octets. The receiver
excludes that field when checking the information payload against MPS.

| Configuration | Observation in debug and release run 0 |
| --- | --- |
| `EnhancedChannels` | Five channels open, both peers report one successful reconfiguration and all five 80-byte SDUs arrive intact. |
| `EnhancedLimited` | Only two slots are available. The final three destination IDs are zero and two SDUs arrive. |
| `EnhancedReduction` | The request reduces the receive MPS from 96 to 64 on all five channels. The response carries result 2. Both peers record one failed reconfiguration and five SDUs arrive. |
| `EnhancedQueue` | A one-fragment controller queue causes 25 deferred submissions at the scanner. All five SDUs still arrive. |

The host retains an unaccepted Link Layer fragment until a later
connection event. This matters when an L2CAP frame spans several radio
packets. Losing a continuation would otherwise leave a partially
assembled frame when the next channel starts. The
[signaling formats](https://www.bluetooth.com/wp-content/uploads/Files/Specification/HTML/Core-54/out/en/host/logical-link-control-and-adaptation-protocol-specification.html)
are in Core 5.4 Vol 3 Part A §§4.25–4.28. This scripted service allows
one setup and one reconfiguration at a time. It omits security negotiation
and simultaneous procedures from both peers. The receive limit is 1280 octets.

In `EnhancedTimeout`, the advertiser ignores enhanced signaling. The scanner
waits one second for a response before closing its requested channels without
a signaling retry. Its enhanced timeout counter increases independently of
ATT transactions. A Pending result on setup switches the scanner to a
60-second extended wait. Repeated Pending responses cannot restart that wait.
These durations use the lower bounds from Core 5.4 Vol 3 Part A §6.2.
In `EnhancedPending`, the advertiser sends Pending and waits 1.5 s to
decide. The extended wait lets all five channels open and deliver their
SDUs. In `EnhancedPendingExpiry`, the advertiser waits 61 s. The scanner
expires its request after 60 s and ignores the late final response. The
advertiser can still allocate local channels because the profile omits
a peer teardown exchange.

To isolate the reconfiguration timer, run
`python3 tests/check-ble-reconfiguration.py --mode release` from the
repository root. A scripted advertiser accepts setup for five channels.
When the scanner requests a new maximum PDU size with identifier 2,
silence and a response for identifier 3 both leave the request pending.
The scanner accepts setup at 0.043880 s and starts transmitting the
request at 0.073154 s. The response timer (RTX) then expires at
1.073154 s. A matching reply at 0.073720 s cancels the timer. With a
longer interval between connection events the reply at 2.263544 s
still arrives in time, even though setup completed at 0.763880 s.
The check infers each transmission start from the peer's reception
time and LE 1M airtime for colocated radios.

Two controls separate the controller queue from the response wait.
When capacity is one, the scanner ignores a premature setup success
and first transmits the request at 2.263154 s. The timeout occurs at
3.263154 s. In the other control, a second copy of the request arrives
before expiry and the original deadline remains in effect.

To see which channels change, compare the three targeted runs. One listed
channel uses scanner identifier `0x0050`. Another channel, `0x0051`,
opens after the request. When RTX expires, only the later channel
delivers its one-byte probe. After a successful reply, both deliver
64 bytes, and only the listed channel delivers 65. The
[Bluetooth Core 5.4 L2CAP specification](https://www.bluetooth.com/wp-content/uploads/Files/Specification/HTML/Core-54/out/en/host/logical-link-control-and-adaptation-protocol-specification.html)
describes the information payload in §3.4.3, the requester's identifiers
in §4.27 and the scope of the change in §7.11. The probes check local
delivery, leaving the peer's disconnection exchange unverified.

An ordinary LE credit channel can share this link. In the mixed run
the scanner opens it at `0x0045` while the five enhanced channels are
pending. The reconfiguration lists only `0x0040` through `0x0044`, so
its timeout leaves the ordinary channel able to deliver byte `c2`.

`MeshRadio` carries the same modeled Mesh advertisements over the INET scalar
radio medium. The source and receiver use channel 37 and the receiver logs
`Mesh deliver`; the third node can relay, subject to half-duplex operation and
co-channel overlap. Packets have LE 1M airtime, and the radio rejects overlapping
co-channel receptions. Each node listens continuously when it is not transmitting.
This profile deliberately uses one advertising channel, fixed retransmission
timing and no scan windows or radio switching delay, so it is not a complete
Mesh advertising bearer or a deployment performance prediction. The plaintext
network PDU and simulated security marker have the limitations above.

`MeshSegmented` sends a 32-byte modeled lower-transport payload as three
segments, each with a separate Network SEQ and a shared 13-bit SeqZero; the
receiver logs `Mesh deliver-segmented` after assembling all three. The model
uses the segmented access header layout in Mesh Protocol 1.1 section 3.5.2.2,
but carries plaintext data without a transport MIC.

`MeshRadioSegments` enables separate segment acknowledgments over channel
37. The receiver reports a cumulative bit mask after each segment.
`MeshRadioRecovery` omits segment 1 of 0, 1 and 2 at the source. When
the retry timer fires, the sender assigns a fresh network sequence number
to the missing segment while preserving SeqZero. `MeshRadioIncomplete`
removes the retry budget so an incomplete assembly can expire. The 80 ms
retry and 500 ms expiry are illustrative. This profile supports one
outstanding unicast transfer per sender, with a preconfigured peer and
no overlapping SeqZero reuse, delayed acknowledgment policy or transport
authentication.

`InetIpv6` is an experimental INET integration profile. Its `StandardHost`
nodes contain a registered point-to-point `BleNetworkInterface` and an INET
IPv6 stack. The adapter passes IPv6 packets through a credit-based channel,
sets the interface indication and dispatch tags on reception, and exposes
carrier state from channel establishment. It buffers up to 32 packets before
the channel opens; the host has a separate 32-SDU limit after it opens. The
modeled interface carries one peer and has an IPv6 MTU of 1280 bytes.

The adapter uses the shared LOWPAN_IPHC and next-header codecs. It
derives the link-local interface identifier by inserting FF:FE in the
configured Bluetooth address and preserving the universal/local bit.
The two adapters must be configured with matching peer addresses. INET
provides ordinary IPv6 Neighbor Discovery. Bluetooth-specific registration,
context distribution, privacy address rotation and full IPSP service
discovery are outside the profile.

In a release run with seed 0, the INET stacks sent duplicate-address-detection
Neighbor Solicitations across the channel and both completed DAD. The ping
application sent five requests and received five replies before the 12 s
horizon. Both adapters reported nine compressed packets sent and nine
decoded with zero rejections. The profile uses computed ICMPv6 checksums because serialization
cannot preserve INET's declared-correct checksum marker as a valid checksum.

`MeshRadioCollision` starts two sources together on channel 37, with their
three advertising copies at the same times. The co-located third radio sees
overlapping signals and the receiver rejects both; `MeshRadio` provides a
single-source comparison. The modeled receiver deliberately has no capture
for co-channel overlap, and this result is not an estimate of collision rates
in a deployed network.

`MeshFriendPoll` illustrates a prearranged Friend and Low Power node over the
radio medium. Node 2 stores a unicast packet for node 3 in a bounded queue;
node 3 normally keeps its receiver off, transmits one modeled poll at 35 ms,
and listens for a response during a 5 ms window. With just one poll,
the Friend retains the delivered entry because it has yet to receive an
acknowledgment.

`MeshFriendRepeatedPoll` extends this example to three polls. The Low Power
node changes a one-bit sequence value when it receives a unicast from the
configured Friend within the receive window. The advertising address
identifies the immediate sender while the network source identifies the
originator. The Friend keeps the queue head until a poll carries the changed
bit. A repeated bit requests the same entry again.

In `MeshFriendResponseLoss`, the Friend omits its first response before
radio submission. The second poll requests a retransmission and the third
acknowledges it. Compare `friendRetransmissions`, `friendAcknowledged`
and `friendQueued` at the Friend with `delivered` at the Low Power node.

The private poll format omits Friend credentials, establishment, subscription
lists, receive-delay negotiation, empty Friend Updates and poll timeout.
The injected omission illustrates recovery without estimating a loss rate.

`MeshProvision` illustrates an admission gate: node 2 ignores ordinary Mesh
traffic until it receives node 1's modeled invite, then sends a modeled
completion message. The exchange uses a preassigned address and carries no
keys, authentication, public-key exchange, bearer link procedure or actual
Bluetooth Mesh provisioning PDUs. It is an abstract admission example and must
not be used to study provisioning interoperability or security.
