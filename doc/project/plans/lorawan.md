# Implement LoRaWAN in MIoT

See the [runnable EU863–870 profile](../../../examples/lorawan/README.md)
for measured LW1–LW6 results, modeling choices and limitations.

Build a Class A sensor that can hear a command only during receive
windows following its own transmission. Let two gateways hear the same
reading. The first experiment asks whether the network can deliver that
reading once and still schedule a reply in time as backhaul delay grows.

Target [LoRaWAN L2 TS001-1.0.4](https://resources.lora-alliance.org/getting-started-with-lorawan/ts001-1-0-4-lorawan-l2-1-0-4-specification)
with the EU863–870 profile of [Regional Parameters RP002-1.0.4](https://resources.lora-alliance.org/technical-specifications/rp002-1-0-4-regional-parameters).
Implement the LoRa modulation modes DR0–DR5 first. LoRa determines
time on air and reception. LoRaWAN controls the frame, session, channel
choices and receive windows. Keep these decisions in separate modules
so the same traffic can later exercise a different reception model.

## Follow one reading at LW4

Start with activation by personalization (ABP), meaning the device and
server already hold matching session state. Send one unconfirmed
12-byte application reading on port 10 with no MAC options and one
transmission allowed. Configure a 1-byte unconfirmed reply on port 11
at the network server before the uplink. Start both counters at zero.
Use one device, two idle gateways with equal reception quality,
synchronized ideal clocks, zero propagation delay and no competing
transmissions. Give both gateways sufficient transmit budget.
Choose a reproducible channel draw of 868.1 MHz at DR5 for this run.

```mermaid
sequenceDiagram
    participant D as Class A device
    participant A as Gateway A
    participant B as Gateway B
    participant N as Network server
    participant S as Application server
    Note over D,B: One uplink heard by both gateways
    A->>N: Copy A with metadata
    B->>N: Copy B with metadata
    N->>S: One reading
    alt RX1 selected
        N->>A: Reserve RX1
        A-->>D: Reply at +1 s
        Note over D: Skip RX2
    else Only RX2 feasible
        N->>A: Reserve RX2
        Note over D: Empty RX1
        A-->>D: Reply at +2 s
    else Neither feasible
        Note over N: Keep reply queued
        Note over D: Both windows empty
    end
```

Check the time origin independently. The LoRa physical payload is
25 bytes, comprising 1 byte of MAC header, 7 of frame header, 1 of
port, 12 of application data and 4 of message integrity code (MIC).
At spreading factor 7 and 125 kHz bandwidth, one symbol lasts
`2^7 / 125000 = 1.024 ms`. With explicit header, payload CRC enabled,
coding rate 4/5, low data rate optimization off and eight preamble
symbols, the calculation is

- Payload symbols = `8 + 5 × ceil((8 × 25 − 4 × 7 + 28 + 16) / (4 × 7)) = 48`.
- Time on air = `(8 + 4.25 + 48) × 1.024 ms = 61.696 ms`.

Compare against the [Semtech SX1276 airtime calculation](https://github.com/Lora-net/LoRaMac-node/blob/master/src/radio/sx1276/sx1276.c)
before its final rounding to whole milliseconds. Retain the fractional
symbol in simulation time. A transmission starting at 1 s ends at 1.061696 s.
The nominal downlink starts are **2.061696 s** and **3.061696 s**.
These are expected times for the proposed run, with the recommended
delays from RP002 §2.3. Apply §2.4.7 with RX1 offset zero. RX1 uses
868.1 MHz at DR5 and RX2 uses 869.525 MHz at DR0.

For the 14-byte reply use the same frame layout with a 1-byte value.
Apply RP002 §4.1.1 with the radio payload CRC off on downlink. At DR5
the reply occupies 40.25 symbols or 41.216 ms. At DR0 use spreading
factor 12, 125 kHz and low data rate optimization. The reply occupies
35.25 symbols or 1155.072 ms. Check reception through **4.216768 s**
in the RX2 case, even though preamble detection ends much earlier.

Use 10 ms from each gateway to the server, a 20 ms collection interval
from the first copy and 5 ms for the server decision. Require 10 ms of
gateway preparation before transmission. Choose A on equal quality.
Use total one-way backhaul delays including serialization. The server
knows the return delay in this experiment. Vary only that delay,
equally for both gateways. The earliest feasible start is the uplink
end plus 45 ms plus return delay. With preparation allowed to finish
exactly at transmission time, the return delay limits are 955 ms for
RX1 and 1955 ms for RX2. These budgets and the tie break are MIoT
choices. Observe through 6 s.

| Proposed configuration | Return delay | Expected observation |
| --- | ---: | --- |
| `FirstWindow` | 10 ms | A transmits in RX1. The device accepts one reply and never opens RX2. |
| `SecondWindow` | 1.2 s | Neither gateway can meet RX1. A transmits in RX2 and the device receives the reply there. |
| `TooLate` | 2.2 s | Neither slot is feasible. Keep the reply queued through 6 s. Record two empty windows and zero downlink transmissions. |

In every run require one uplink transmission, two successful gateway
receptions, two reports at the network server and exactly one reading
with the correct bytes at the application server. A single application
delivery alone could also mean that one gateway missed the packet.
Check the counter carried over the air separately from the sender's next
counter. The first uplink uses `FCntUp = 0`. In each successful run expect
one downlink across both gateways with `FCntDown = 0`, one port-11
delivery of the expected byte and a next downlink counter of 1. In
`TooLate` the next counter stays at 0. No transmission was scheduled.

Plan the following command from the repository root after LW4 is built.

```sh
source setenv
cd examples/lorawan
miot --debug -u Cmdenv -f omnetpp.ini -c FirstWindow -r 0 --result-dir=../../out/lorawan/FirstWindow
```

## Components and ownership

```mermaid
flowchart TD
    Sensor[Sensor] <--> Device[Class A MAC and LoRa radio]
    Device <-->|Radio medium| GW[Gateway radio bank]
    GW <--> Forwarder[Packet forwarder]
    Forwarder <-->|UDP backhaul| Server[Network server]
    Server <--> Join[Join service]
    Server <--> App[Application server]
    Region[Regional parameters] -.-> Device
    Region -.-> Server
    Region -.-> GW
```

Keep all additions in MIoT, built against stock INET 4.8.0. Compose a
non-IP end device with application gates. Equip each gateway with a
radio facing the devices and a separate IP interface facing the server.

| Proposed location | Responsibility |
| --- | --- |
| `src/miot/physicallayer/wireless/lora/` | Use INET's packet-level `Radio` and `RadioMedium` interfaces for signals, mobility and propagation. Supply LoRa transmission duration, listening parameters, preamble lock and reception decisions. |
| `src/miot/linklayer/lorawan/` | Own frame codecs, regional tables, channel eligibility, device session, uplink queue, receive timers and MAC commands. Expose a port and byte payload service. |
| `src/miot/applications/lorawan/` | Provide the sensor, gateway forwarder, network server, join service and application sink. The server owns session validation, copy collection, gateway selection and the downlink queue. |
| `examples/lorawan/` | Supply topology, channel and power settings, backhaul links, seeds and a timeline for each configuration. Use the same device traffic for all three delay runs. |

Carry gateway ID, local receive-end timestamp, frequency, data rate,
received power and signal-to-noise ratio alongside the original bytes
in a documented simulation backhaul envelope. Charge its bytes and delay
on the IP link. Keep simulator trace IDs out of protocol decisions.
The gateway has no access to the device's live session or future timers.

## Implementation sequence

### LW1. Establish airtime and radio reception

Implement a table of regional data rates, default channels, allowed
payload lengths and RX1 mappings from RP002 §§2.4.1–2.4.7. Use the
non-repeater MACPayload limit. Subtract the frame header including
options and the port byte to obtain the application budget. At DR0,
Table 13 allows 59 MACPayload bytes. With no options, 51 application
bytes fit. A valid two-byte option sequence reduces that to 49. Test
both limits and one byte over each. Reject oversized requests before
transmission. Account for the preamble, header mode,
direction-specific CRC, coding rate and low data rate optimization.
Reject unsupported modes at configuration time.
Check the 25-byte example above, a payload just across a symbol-count
step, DR0, a downlink and an overlength frame.

Start with a documented sensitivity threshold per rate and a deterministic
collision rule for overlapping same-channel, same-rate signals. Use
an isolated channel for the timing experiment. Add a finite gateway
demodulator pool and configurable half-duplex blocking.

Use one gateway receive chain per monitored channel and share the pool
across chains. [INET's radio](https://github.com/inet-framework/inet/blob/v4.8.0/src/inet/physicallayer/wireless/common/radio/packetlevel/Radio.ned)
disables concurrent reception by default. For concurrent signals
on one chain, enable `allowConcurrentReceptions` and implement LoRa
admission in place of [ReceiverBase](https://github.com/inet-framework/inet/blob/v4.8.0/src/inet/physicallayer/wireless/common/base/packetlevel/ReceiverBase.cc)'s
single-reception decision. Allocate capacity once at actual acquisition,
never during a prediction of future interference. Release it exactly
once on completion, abort or loss of lock.

With two free demodulators, overlap three above-threshold packets on
868.1, 868.3 and 868.5 MHz. Stagger the starts so the third preamble arrives while
both are busy. Require two successful receptions and one capacity
rejection. Repeat with three demodulators and require three receptions.
After LW4 also check the corresponding gateway reports. In half-duplex mode
start a gateway downlink during an uplink and verify that it blocks
reception on every chain. Separate weak signal, overlap, exhausted
capacity and transmit blocking in the results. Require measured or
published calibration before using capture or cross-rate interference
to predict deployment performance.

### LW2. Encode frames and maintain an ABP session

Follow TS001 §§4 and 6.3. Serialize header flags, device address,
options, the low 16 bits of the frame counter, optional port, payload
and MIC. Keep full 32-bit uplink and downlink counters per session.
Accept a valid first counter of zero. Exercise the transition from
65535 to 65536, stale frames, a restart with persisted counters and
exhaustion without wraparound. Reject bad integrity before changing
counter or application state.

Model the network and application key contexts and MIC outcome, including
the wire overhead. Use independent frame vectors to check lengths, byte
order, direction-dependent flags and MAC commands in options or on port
zero. Send the device a downlink carrying commands in both locations,
with correct lengths and modeled integrity. Require silent discard
under §4.3.1.6. In separate runs send the same commands in either
permitted location and verify decoding. At LW5 check that only the valid
frames change the requested settings. Keep control-only data out of the
application sink. Treat encrypted fields as modeled content and document
which bytes can be compared to captures.

### LW3. Drive Class A windows from the radio

On each uplink end indication schedule local RX1 and RX2 opportunities
according to TS001 §3.3. Include switching time, clock uncertainty and
the receiver's preamble detection requirement. Keep listening through
the end of a detected packet. A successfully demodulated RX1 frame for
this device passing address and MIC checks suppresses RX2. An empty
window or an early, short frame for another device leaves RX2 available.

Use an independent downlink source. Declare the receiver's required
number of preamble symbols and derive the latest detectable start from
the configured listening deadline. Vary arrival by one simulation tick
on either side, with the radio already tuned. Check that the earlier
preamble locks and the later one misses. A locked receiver must stay
on through the end of the frame even after the initial search deadline.
Separately inject a short DR5 frame with a bad MIC in RX1 and send a
valid RX2 reply. Check receiver mode, start and end of reception
and accepted bytes. Block the next uplink until the applicable receive
procedure and transmission restrictions allow it.

### LW4. Collect copies and schedule one gateway

Group copies of one radio attempt using frame bytes, channel, data rate
and bounded differences in receive timestamps on a common time base.
Convert gateway clocks before comparing times or reserving slots. Keep
the acceptable skew below the minimum spacing between attempts. Retain
each gateway's reception metadata. Suppress duplicate application delivery
by session, direction and full frame counter. Send two consecutive
readings with identical application bytes and different counters. Both
must reach the sink once, even when each has multiple gateway reports.
Bound collection memory and expire stale reservations.

For each window in order, exclude gateways that cannot receive the
command in time, are busy or lack transmit budget. Reserve one feasible
gateway and timestamp the transmission in its clock. A gateway receiving
a late command rejects it. A missed RX1 reply does not automatically
cause a second transmission in RX2. Test each delay limit and one tick
above it. Also test unexpected lateness after scheduling by delaying
the command in transit. Distinguish a gateway refusal from a server
decision to leave a reply queued. Reverse report order, delay one copy
beyond collection and verify that it cannot trigger a second scheduling
decision. Reserve A's transmitter for another use during RX1 to force
selection of B. Correlate each decision with actual radio use.

### LW5. Exercise confirmed traffic and rate control

Use TS001 §§4.3.1, 5 and 7. Implement acknowledgment matching, the
`NbTrans` transmission limit, channel changes, retransmission delay and
backoff. Treat `NbTrans` as the total number of transmissions including
the first. TS001 §4.3.1.2 recommends that the network acknowledge a
confirmed uplink. Configure the server to do so on each eligible
attempt. With `NbTrans = 2` and the adaptive data rate (ADR) bit set,
send a confirmed uplink through two gateways. Lose its first
acknowledgment at the device and deliver the second. Require two radio
attempts with the same uplink counter, two distinct downlink counters
and one application delivery. Do not suppress the second acknowledgment
as a duplicate gateway report. Require four gateway reports for the
two transmissions and no third device attempt. Then use a scripted
source to inject a third transmission of the same frame through both
gateways. Verify arrival at the server and silent discard under
§4.3.1.3, with no new delivery or ACK in either receive window.

After an unanswered confirmed attempt, allow no new uplink before the
previous uplink end plus `RECEIVE_DELAY2` plus `RETRANSMIT_TIMEOUT`.
Use RP002 §2.3's randomized 1–3 s timeout. Respect later channel access
or backoff deadlines. An early corresponding ACK stops confirmed
retries. Separately script a valid RX1 downlink with the ACK bit clear.
Check RX2 suppression without reporting acknowledgment success.
Use the remaining attempt after the timeout as the model's policy for
this case. For an unconfirmed uplink any valid Class A downlink stops
repetitions. For a confirmed downlink, check the device's ACK on
its next uplink. Never repeat a downlink with the same frame counter
at the server. Separately replay a previously accepted port-11 frame
from a scripted gateway in a later receive window. Verify radio reception
without another application delivery. Deliver the same application
bytes with a fresh valid counter as a positive control (§4.3.1.5).

Add `LinkADRReq/Ans`, `RXParamSetupReq/Ans`, `RXTimingSetupReq/Ans` and
`DutyCycleReq/Ans`. Check command status bits, rejected settings and
the first frame affected by an accepted change. Drop the first uplink
carrying `RXParamSetupAns` or `RXTimingSetupAns`. Check that the answer
persists in subsequent uplinks until a Class A downlink is received.
Separate device ADR backoff from a selectable server policy.
Compare fixed and adaptive rates under the same loss
schedule. Log permitted transmit time per sub-band and any aggregate
constraint separately. Document the chosen simulation limits and
their sources for each region.

### LW6. Add over-the-air activation

Implement Join Request, Join Accept and session installation under
TS001 §6.2. Start a fresh device's `DevNonce` at zero and persist its
advance on every Join Request, even when the accept is lost. For the
same device and JoinEUI ignore non-increasing values at the join service.
Never reuse a `JoinNonce` for that device. Apply the 5 s and 6 s join
delays from RP002 §2.3 relative to Join Request end, independently of
ordinary data delays. Respect §7 of TS001 on retries.

Keep the server's pending session separate from what the device has
installed. Lose a Join Accept, restart the device and retry with a new
nonce. Check that the device installs no new session on loss or failed
integrity. On acceptance reset channel and MAC settings to their defaults,
apply the received delay and rate parameters, then apply any channel
list. Require a first reading with counter zero under the new session.
After confirmation reject old-session data without advancing counters.

## Completion criteria

Run the [shared checks](README.md#how-to-verify-each-implementation-change)
and publish per-device attempts, unique readings, gateway copies, airtime,
receiver-on time, downlink deadlines and loss reasons. Keep generated
traces under `out/`. Check the errata listed with both pinned editions
before accepting each affected claim. Report parameter choices alongside
results, including path loss, demodulator count and clock error.

The initial scope excludes Classes B and C, LoRaWAN 1.1, roaming,
relay operation, other regions and standardized gateway backends.
The model cannot establish cryptographic interoperability, regulatory
compliance or hardware range.
