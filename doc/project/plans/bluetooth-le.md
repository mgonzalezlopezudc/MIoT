# Implement Bluetooth Low Energy in MIoT

Start with two devices on the LE 1M physical layer. Measure how long a
scanner takes to discover an advertiser and learn its name. In a separate
connected run, put the sensor on the Central and the subscriber on the
Peripheral. Lose a link-layer acknowledgment. The subscriber should
receive one sample even when the radio transmits the same data twice.

Target [Bluetooth Core Specification 5.4, amended](https://www.bluetooth.com/specifications/specs/core-specification-amended-5-4/).
Pin the applicable specification updates listed there with each fixture.
The initial profile covers legacy undirected advertising, passive and
active scanning, initiation and one unencrypted LE connection carrying
attribute traffic. Use fixed public device addresses and a static service
database. See the [runnable examples and measurements](../../../examples/ble/README.md)
for the implemented subset and its limits.

## Measure a discovery exchange at BLE2

Configure a connectable advertiser with a 100 ms advertising interval
and only primary advertising channel 37 enabled for the timing run.
Select a first event at 10 ms. Use a scanner with a 20 ms window every
40 ms, beginning at 0 ms on channel 37, then cycling through 38 and 39.
Use ideal clocks, zero propagation delay, no other traffic and a radio
able to switch direction in time. Stop at 20 ms, before a second event.
These choices make one exchange easy to inspect.

```mermaid
sequenceDiagram
    participant A as Advertiser
    participant S as Active scanner
    A->>S: ADV_IND with address and Flags
    Note over A,S: Wait 150 microseconds
    S->>A: SCAN_REQ with scanner and advertiser addresses
    Note over A,S: Wait 150 microseconds
    A->>S: SCAN_RSP with address and local name
    Note over S: Report the name
```

At 1 Mbit/s each octet takes 8 µs. Count one preamble octet, four
for the Access Address, two for the advertising header and three for
the cyclic redundancy check (CRC) in addition to the payload. The
150 µs inter-frame space starts at the **end** of the previous packet.
Use [Core Vol 6, Part B §§2.1, 2.3 and 4.1.1](https://www.bluetooth.com/wp-content/uploads/Files/Specification/HTML/Core-54/out/en/low-energy-controller/link-layer-specification.html)
for packet layout and timing.

| Packet | Payload in this run | Air bytes | Start to end relative to first bit |
| --- | --- | ---: | --- |
| `ADV_IND` | 6-byte address and 3-byte Flags field | 19 | 0–152 µs |
| `SCAN_REQ` | Two 6-byte addresses | 22 | 302–478 µs |
| `SCAN_RSP` | 6-byte address and 4-byte Complete Local Name field for `MI` | 20 | 628–788 µs |

For the first active scan use an empty duplicate history, an accepting
filter and the initial backoff state from the example in Vol 6, Part B
§4.4.3.2. Check both radio timestamps and the scanner's report to its
host. Timestamp the first advertisement and receipt of the name
separately. A host may learn the address before it learns the name.

| Configuration | Only change from Active | Expected through 20 ms |
| --- | --- | --- |
| `Active` | Baseline | Three packets in the order above. The final bit arrives at 10.788 ms. The host learns the name from this advertiser. |
| `Passive` | Passive scanner | One received advertisement, zero scanner transmissions and no name. |
| `OtherChannel` | Start the scan cycle on 38 | The advertiser transmits once. The receiver listens on 38, reports no advertisement and sends no request. |
| `WrongAddress` | Change only the advertiser address in the scanner's request and recompute its CRC. | Require arrival on channel 37 at the expected time with a valid CRC, an address mismatch at the advertiser and no response. |

Run this command from the repository root with the debug build.

```sh
source setenv
cd examples/ble
miot --debug -u Cmdenv -f omnetpp.ini -c Active -r 0 --result-dir=../../out/ble/Active
```

## Split the controller from the host

```mermaid
flowchart TD
    App[Sensor or subscriber] <--> GATT[Services and characteristics]
    GATT <--> ATT[Attribute transactions]
    ATT <--> L2[Basic L2CAP channel]
    L2 <-->|Connection handle and bytes| LL[Link Layer controller]
    GAP[Discovery and connection policy] <-->|Commands and events| LL
    LL <--> Radio[LE 1M packet radio]
    Radio <--> Medium[INET radio medium]
```

Use a typed local host-controller interface with commands, completion
events and bounded data queues. It should let a scripted peer drive
either side. Keep connection handles local to each controller. A
capture identifies a connection by its on-air Access Address and event
context. A host handle never appears in the transmitted packet.

| Location | Responsibility |
| --- | --- |
| `src/miot/physicallayer/wireless/ble/` | Implement an LE packet radio on INET 4.8.0's radio and medium interfaces. Track frequency, tuning delay, listen interval, interference, preamble acquisition and CRC outcome. |
| `src/miot/linklayer/ble/` | Own Link Layer packets, device filters, radio scheduling, connection state and reliable delivery. Put the Logical Link Control and Adaptation Protocol (L2CAP) above the controller boundary. |
| `src/miot/applications/ble/` | Implement Generic Access Profile (GAP) policy, Attribute Protocol (ATT), Generic Attribute Profile (GATT), a sensor service and a subscriber. Bind each transaction to a connection and bearer. |
| `examples/ble/` | Use NED package `miot.examples.ble` for the two-device runs and a competing scanner. Record channel use, state transitions, discovery reports and application deliveries. |

Give the controller a single calendar for radio reservations. Include
time to retune and switch direction. Reject overlapping operations or
report which lower-priority opportunity was missed. A controller serving
one connection can initially stop scanning and advertising on connection.
Keep this capacity limit explicit. No changes to INET or an IPv6 stack
are required for the attribute service.

## Implementation sequence

### BLE1. Account for the whole radio packet

Map all 40 channel indices to their center frequencies using Vol 6,
Part B §1. Check advertising indices 37, 38 and 39 at 2402, 2426 and
2480 MHz and the intervening data channels. Encode the advertising
header, address type bits, addresses, length and payload. Represent the
preamble, Access Address and CRC exactly once in the airtime budget.
Specify whether each capture is before or after whitening, the reversible
radio bit transformation. Check independent byte vectors at that boundary.

Use a listening receiver with a scripted packet source. Start with a
valid advertisement, then vary one field or reception condition per
run. Include a truncated advertiser address with a consistent length
and CRC, a wrong Access Address, a bad CRC and a missed preamble.
Check the reason for each rejection at the receiver or controller.
In BLE2 repeat with the scanner and require a discovery report only
for the valid advertisement. Pass the controller enough information to
distinguish a received packet with a CRC error from a missed packet.
This matters during connection setup. Use an explicit packet-level
sensitivity and overlap rule for the first examples. Keep calibration,
adjacent-channel rejection and cross-technology interference outside
the initial timing claims.

### BLE2. Discover the advertiser

Implement the advertising and scanning states in Vol 6, Part B §4.4.
Schedule each subsequent undirected advertising event at the configured
interval plus a new pseudo-random delay in the range 0–10 ms. Draw it
once per event. Use separate random streams for the advertiser, scanner
backoff and channel errors. Implement the scan filter, duplicate policy,
backoff and response matching. Record an unsuccessful attempt when the
response is lost. The specification gives an example backoff algorithm.
Document its selection as a model choice.

After the four timing runs, enable all three primary advertising channels.
For the comparison, send on 37, 38 and 39 in order at offsets of 0, 2
and 4 ms within each event. This local schedule allows the 788 µs
exchange and retuning before the next transmission. Keep it even after
a successful scan response. Vol 6, Part B §4.4.2 also permits closing
the event early. Verify the actual channel and start time for each
transmission, including events with no scanner present.

Use active scanning with 5 ms and 20 ms windows at the same 40 ms
interval. For each of 100 paired seeds, reuse the event delays and the
first event offset drawn uniformly over one 100 ms advertising interval.
Run each case for 5 s. Count hosts receiving the name out of 100, report
time to first name among successes and measure total receiver-on time
over the full run. Report address-only discoveries separately.

For the collision run use two active scanners with synchronized 20 ms
windows every 40 ms, rotating through 37, 38 and 39. Use a scripted
advertiser on channel 37 only, with a 115 ms interval and two 5 ms
delay draws. Send at 10, 130 and 250 ms. Each falls inside a
channel-37 window for both scanners. Use distinct scanner addresses
and no capture. Check two colliding requests at each of the first two
events and no response. With the example algorithm (§4.4.3.2) each
upper limit rises from 1 to 2. Choose reproducible next counts of 1
and 2. At 250 ms require both to hear the advertisement, only the first
to transmit and that scanner to receive the name.

### BLE3. Establish and schedule a connection

In a fresh run, put the observing device in the Initiating state. After
an eligible `ADV_IND` send `CONNECT_IND` in the reply opportunity.
Do not place a scan request in that same opportunity. The initiator
becomes the Central and the advertiser the Peripheral. For this legacy
exchange use algorithm #2 when both `ADV_IND` and `CONNECT_IND` set
`ChSel` to one. Otherwise use #1 (Vol 6, Part B §4.5). Verify each
algorithm against independently calculated channel sequences (§4.5.8),
including a sparse map with just two enabled data channels.

For algorithm #1 choose a hop increment of 5 and enable only data
channels 1 and 2. Starting from zero, the first three unmapped indices
are 5, 10 and 15. Their remainders modulo two index the ordered list
`[1, 2]`, selecting channels 2, 1 and 2. Compute each next index from
the previous **unmapped** index. Using channel 2 as the starting point
for the second event would give 7 and select 2 again. Check both radio
settings before dropping the second transmission. Still require channel
2 for the third event.

For `Connect` choose a 30 ms connection interval, zero Peripheral
latency, subrate factor 1 and a 500 ms supervision timeout. Set transmit
window offset to zero and size to 2.5 ms. By §4.5.3 the first Central
packet can start 1.25–3.75 ms after the end of `CONNECT_IND`. Choose
2.5 ms and anchor subsequent events to that first transmission. Check
the selected data channel, Access Address, CRC initialization and event
counter at both ends.

Track connection creation and establishment separately **at each end**
(§§4.5–4.5.5). Use the following three controls.

| Stimulus | Expected result |
| --- | --- |
| Lose `CONNECT_IND` at the advertiser. | Only the Central enters Connection state. With no peer packets, declare establishment failure after six connection events. Use the permitted policy of waiting for all six events. |
| Drop the first Central transmission entirely, then restore reception. | The Peripheral continues searching at the appropriate later event. Check synchronization on the subsequent exchange against the original schedule. |
| Deliver the first Central data packet with matching Access Address and bad CRC. | The Peripheral establishes the connection and acquires the anchor. Its supervision timer and next expected sequence number stay unchanged. No payload reaches the host. Repeat with a valid packet and check these effects again. |

### BLE4. Recover lost data and close dead links

Implement sequence number (SN), next expected sequence number (NESN),
More Data, empty responses and retransmissions under §4.5.9. Count
new data at the receiving host independently of radio attempts.
Advance the event counter across missed events and wraparound. Apply
channel map changes at their specified event instant. Test with used
and remapped channels on either side of the change.

Use independent clocks, window widening and supervision timers. Check
the interval, latency and timeout relationship in §4.5.2 at initialization
and on updates. With subrate factor 1 and zero latency, a 50 ms interval
and 100 ms timeout fail the strict greater-than test. A 110 ms timeout
passes. Return to the 30 ms interval and 500 ms timeout. Suppress traffic
in both directions after establishment. Declare loss outside an event at timeout
or at event close if the timer expires during the event. Compare each
loss time to that side's last valid reception. In separate runs restore
one packet in the last event before expiry, first with a CRC failure
and then with a valid CRC. Only the valid packet restarts supervision
at the receiving peer. Exercise explicit termination
separately. Free partial packets, timers and queued host work on closure.

### BLE5. Carry attributes over the connection

Implement [Basic L2CAP](https://www.bluetooth.com/wp-content/uploads/Files/Specification/HTML/Core-54/out/en/host/logical-link-control-and-adaptation-protocol-specification.html)
and the fixed ATT channel `0x0004`. Start with an ATT maximum transmission
unit (MTU) of 23 bytes per [Vol 3, Part G §5.2](https://www.bluetooth.com/wp-content/uploads/Files/Specification/HTML/Core-54/out/en/host/generic-attribute-profile--gatt-.html).
Support exchange of MTUs, discovery, reads, writes with responses and
error replies. Bound reassembly by the declared length and negotiated
limits. Test an unexpected continuation, a truncated transfer and a
disconnect halfway through a transfer. In the fixed bearer, limit each
client to one outstanding request and each server to one outstanding
indication. Keep the link alive while withholding an ATT response for
30 s. Require a transaction failure and stop new ATT traffic on that
bearer under [Vol 3, Part F §3.3.3](https://www.bluetooth.com/wp-content/uploads/Files/Specification/HTML/Core-54/out/en/host/attribute-protocol--att-.html).

Use a scripted, subscribed client for these size checks. Keep the Link
Layer data payload limit at 27 bytes in both runs. A 20-byte notification
value, one opcode byte, a two-byte handle and the four-byte L2CAP header
fill one packet. With an ATT MTU of 23 send a 21-byte value. Expect only
the first 20 bytes in a single notification under
[Vol 3, Part F §3.4.7.1](https://www.bluetooth.com/wp-content/uploads/Files/Specification/HTML/Core-54/out/en/host/attribute-protocol--att-.html).
In a fresh connection exchange MTUs once, with both peers advertising
64 bytes. Repeat with the same 21-byte value used to test truncation.
Now all 28 bytes including L2CAP must cross in at least two Link Layer
packets. Require a single intact value at the receiver.

### BLE6. Subscribe and verify one application delivery

Create a custom service with a readable sensor value supporting
notifications and indications. Include a Client
Characteristic Configuration descriptor (Vol 3, Part G §3.3.3.3).
Discover handles over the air. For this run let the Central host the
sensor service and the Peripheral act as the GATT client. Either link
role can host the service. Before subscribing, issue a Read Request
for an absent handle and a Write Request to the read-only sensor value.
Require ATT errors Invalid Handle (`0x01`) and Write Not Permitted
(`0x03`) respectively, with no change to the value or subscription.

In `LostAck`, write `0x0001` to the descriptor, complete the write and
drain other traffic. Leave receive buffers available. Send one numbered
sample from the Central in a single packet with More Data clear.

1. Let the original sequence bit be `s`. Observe the Peripheral accept
   the sample and send an empty reply with NESN equal to `1 − s`.
   Drop that reply only at the Central.
2. Require the Central to open the next event with the same SN, logical
   link identifier and payload. Verify that the Peripheral receives
   this repeat with a valid CRC. Its reply must still carry NESN
   `1 − s`. Deliver that reply to the Central.
3. Check for two valid receptions at the Peripheral's Link Layer and
   one sample at both the host boundary and the application. Observe
   ten further events without another copy. Repeat without losing the
   first reply and require only one transmission of the sample.

In a separate flow-control case (§4.5.9.1), withhold acceptance of a
new packet for one event because the receive queue is full. For this
model keep NESN at `s` and deliver nothing until the retry can be
accepted. This distinguishes a refused packet from a lost reply.

On a subscribed connection, write zero to disable notifications and
update the value again. Read back the changed value and check ten
events without a notification.
Re-enable notifications, verify the descriptor is nonzero and disconnect
while still subscribed. On a non-bonded reconnect read back zero before
any write and repeat the silent update check. For indications enable
only `0x0002`. Hold back the ATT confirmation while acknowledging the
packet at the Link Layer. Queue a second indication, wait two events,
then send the confirmation. Require the second indication only after
the first is confirmed and before the observation ends ten events later.

## Completion criteria

Run the [shared checks](README.md#how-to-verify-each-implementation-change).
Publish the discovery timeline, paired-seed statistics, reference channel
sequences and per-connection trace through notification delivery. Keep
the precise filters, backoff choice, simulated clock error and radio
assumptions with the results. Recheck all roles against the amended
edition before assigning a standards claim.

Leave extended and periodic advertising, LE 2M and Coded PHYs, privacy,
pairing, encryption, multiple concurrent connections, isochronous
traffic, Bluetooth Mesh and IPv6 transport to later profiles. This
scope supports discovery and data-transfer experiments without a claim
of Bluetooth qualification.
