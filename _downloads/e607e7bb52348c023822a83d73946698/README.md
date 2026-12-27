# Can the gateway reply before the sensor falls asleep?

A Class A device gives the network two chances to reply after each
uplink. In this experiment **both gateways hear the reading and the
application receives it once**. Change only the time a command spends
on its way back to a gateway. A 10 ms return delivers the reply in
the first window (RX1). A 1.2 s return moves it to RX2. At 2.2 s the
server keeps the reply for a later uplink.

## Follow one reading

Build MIoT with OMNeT++ 6.5.0 and INET 4.8.0 as described in the
[build guide](../../README.md#build-on-linux). From the repository root run

```bash
source setenv
make -j4 MODE=debug
cd examples/lorawan
miot --debug -u Cmdenv -f omnetpp.ini -c FirstWindow -r 0 --result-dir=../../out/lorawan/FirstWindow
```

Choose `SecondWindow` or `TooLate` with a matching output directory for
the other runs. Follow the `LoRa TX`, `Report`, `Reserved` and `Delivery`
lines in Cmdenv. Run 0 uses seed set 0, picosecond resolution and a
6 s observation interval for the three comparisons.

```mermaid
sequenceDiagram
    participant D as Sensor and MAC
    participant A as Gateway A
    participant B as Gateway B
    participant N as Network server
    participant S as Application sink
    D->>A: One 25-byte transmission at 1 s
    D->>B: Same transmission ends at 1.061696 s
    A->>N: Report at 1.071696 s
    B->>N: Report at 1.071696 s
    N->>S: One reading at 1.096696 s
    alt FirstWindow
        N->>A: Reserve RX1
        A->>D: 2.061696 to 2.102912 s
        Note over D: Skip RX2
    else SecondWindow
        N->>A: Reserve RX2
        A->>D: 3.061696 to 4.216768 s
    else TooLate
        Note over N: Keep one reply queued
    end
```

The device and server start with matching sessions, a setup called
activation by personalization (ABP). The sensor sends bytes
`00 01 02 03 04 05 06 07 08 09 0a 0b` on port 10. Headers, port and a
four-byte integrity marker add 13 bytes. At data rate DR5 the 25 bytes
take 61.696 ms. Both copies contain uplink counter zero. Each gateway
reports one successful reception. The server forwards the reading once
and has byte `a5` waiting on port 11.

**Which time matters?** Add the receive delays to the end of the uplink.
The server spends 20 ms collecting copies and 5 ms deciding. It has
already used 35 ms since the radio stopped transmitting. The gateway
needs another 10 ms to prepare. That leaves 955 ms for the return path
in RX1 or 1955 ms in RX2. Finishing preparation at the scheduled instant
is allowed. These processing times and the tie break in favor of A are
experiment choices.

| Run | Last server decision time for the selected slot | Gateway airtime | Sensor receiver on | Empty windows | Next down counter |
| --- | ---: | ---: | ---: | ---: | ---: |
| FirstWindow | 2.041696 s | 41.216 ms | 42.216 ms | 0 | 1 |
| SecondWindow | 1.851696 s | 1155.072 ms | 1166.264 ms | 1 | 1 |
| TooLate | RX2 deadline passed at 0.851696 s | 0 | 274.336 ms | 2 | 0 |

In both successful runs one gateway transmits once with downlink counter
zero. RX1 uses 868.1 MHz and DR5. RX2 uses 869.525 MHz and DR0. The
slower modulation explains why the receiver stays on for more than a
second in RX2. The receiver-on scalar excludes switching time.

## Run the checks

From the repository root, with both builds available, run

```bash
source setenv
MODE=debug tests/run-test tests/unit/LoRaWan.test
MODE=release tests/run-test tests/unit/LoRaWan.test
python3 examples/lorawan/verify.py --mode debug
python3 examples/lorawan/verify.py --mode release
```

The [native fixture](../../tests/unit/LoRaWan.test) compares literal
frames, airtime and MAC settings with explicit failure checks in either
build. The [network runner](verify.py) creates a fresh directory under
`out/lorawan/` and prints its path. Each [configuration](omnetpp.ini)
gets a log and, for completed simulations, a scalar file. Among the 55
checks, `InvalidRate` expects initialization to reject DR6. DR6 is a
regional mode outside this model's supported set.

### Read the totals

The debug and release builds produced the same LoRaWAN scalar values
and decision deadlines in all 54 completed configurations. Here are selected totals.
Attempts count data transmissions by the device. Its airtime includes
join requests. Reports include every copy that reaches the server, even
when the server rejects the frame.

| Run | Attempts | Device airtime | Receiver on | Reports | Unique readings |
| --- | ---: | ---: | ---: | ---: | ---: |
| Retry | 2 | 123.392 ms | 316.552 ms | 4 | 1 |
| Excess | 2 | 123.392 ms | 316.552 ms | 6 | 1 |
| Settings | 3 | 318.720 ms | 267.304 ms | 6 | 3 |
| Sticky | 4 | 257.024 ms | 307.728 ms | 6 | 3 |
| Fixed | 2 | 226.304 ms | 365.960 ms | 2 | 1 |
| Adaptive | 2 | 179.968 ms | 368.008 ms | 2 | 1 |
| JoinLost | 0 | 61.696 ms | 274.336 ms | 2 | 0 |
| JoinRestart | 1 | 185.088 ms | 430.704 ms | 6 | 1 |

For example, the adaptive policy saved 46.336 ms of device airtime
but increased receiver-on time by 2.048 ms. The downlink carrying
the rate request took longer than the fixed-rate reply. Both runs
lost the second reading at the forwarders. This comparison alone
cannot predict battery life or delivery probability.

In a scalar file, read each device's `mac.attempts`, `mac.receiverOn`
and `radio.airtime` alongside the server's `reports` and
`uniqueReadings`. Each radio counts `weak`, `overlap`, `capacityLoss`,
`txBlocked` and `latePreamble` separately. The `deadline` in the
server log is the latest time to issue a command. The device's
`deadline` is the end of preamble search.

### Send a frame independently

To try a different arrival time, copy the `Independent` configuration
and change the first field of `peer[0].source.script`. Each group of
four fields gives absolute start time, frequency in Hz, rate index and
the complete physical payload in hexadecimal. The following peer sends
the same reply as the network would in FirstWindow.

```ini
[Config MyPeer]
extends = Independent
*.peer[0].source.script = "2.061696s 868100000 5 60ad1b01260000000ba509ea9c49"
```

Read that frame left to right. The header byte `60` selects an
unconfirmed downlink. The four address bytes `ad 1b 01 26` encode
`0x26011bad` in little-endian order. The control byte and two counter
bytes are zero. Port `0b` carries value `a5`. The last four bytes are
the simulation marker. Reuse the same bytes when changing only time,
frequency or rate. For a different payload, generate a fresh frame
with [Frame::encode](../../src/miot/linklayer/lorawan/LoRaWan.cc)
or copy the `wire` value from a matching gateway transmission.
Do not reuse a previously accepted counter unless testing replay.

### What changes in each experiment?

The following observations are for the selected seed and horizons.
Each row names the configurations that isolate a decision.

| Stage | Runs | Observation |
| --- | --- | --- |
| LW1 | PoolTwo, PoolThree, Reuse | Uplinks start at 1, 1.01 and 1.02 s on three channels. Two demodulators yield four reports and two readings. Three yield six and three. In Reuse the rejected device sends another reading after capacity returns. |
| LW1 | SameRate, CrossRate | Two packets share a channel. Each gateway loses both at the same rate. With different spreading factors it receives both. The third channel remains clear. |
| LW1 | Blocking, Duplex | A starts a downlink at 2.061696 s during three uplinks. Half duplex interrupts all three chains. By 3 s A has forwarded one report versus four with blocking disabled. |
| LW1–2 | TooLarge, InvalidRate | A 52-byte application value at DR0 consumes no counter or airtime. Unsupported DR6 fails during initialization. The native fixture also checks 51 bytes with no options and 49 with two option bytes, plus one byte over each. |
| LW2 | Identical, Restart, Exhaustion | Equal values with different counters arrive separately. A warm restart at 6 s preserves both next counters at 65536. The last usable counter is 4294967295. The next value marks exhaustion. |
| LW2–3 | BothLocations, Options, PortZero | An independent peer sends RXTimingSetupReq in both command locations or either alone. Only the single-location cases set the delay to 2 s. None delivers application data to the sensor. |
| LW3 | Independent, BeforeLock, AfterLock | With a five-symbol detection requirement and deadline 2.070888 s, the latest detectable start is 2.065768 s. One tick early delivers at 2.106983999999 s. One tick late misses. |
| LW3 | BadThenGood, ForeignThenGood, Queued | A bad integrity marker or another address in RX1 leaves RX2 open for the valid reply. With the band limit removed and no reply, the queued second reading starts at the RX2 search deadline of 3.32484 s. |
| LW4 | AtFirst, PastFirst, AtSecond, PastSecond | The 955 ms and 1955 ms return limits work at equality. One tick more moves the reply to RX2 or leaves it queued. |
| LW4 | Reordered, Straggler, Busy | A wins despite B reporting first and gateway clock offsets of +7 and −3 ms. A copy arriving after collection causes no second decision. Reserving A from 2 to 2.5 s sends the reply through B. |
| LW4 | NoBudget, Refused | Zero transmit budgets leave the reply queued. With an unexpected extra second in transit, A refuses the already reserved RX1 command. The server has consumed a counter and makes no second reservation. |
| LW5 | Confirmed, Retry, Excess | A timely acknowledgment (ACK) stops the device at one attempt. Fade the first ACK and two attempts yield four reports, one reading and ACK counters 0 and 1. A scripted third copy of the ADR-enabled uplink at 16 s adds two reports but no delivery or ACK through 21 s. |
| LW5 | Timeout, NoAck, Unconfirmed, DownAck | Timeout isolates the randomized delay by disabling the duty constraints for this isolated reading. The next start is 5.143963004609 s. An RX1 reply without ACK suppresses RX2. MIoT uses the remaining confirmed attempt, while the unconfirmed case stops. A confirmed downlink sets ACK on the following uplink. |
| LW5 | Replay, Fresh | Both runs receive two downlinks. Replaying counter zero delivers one value in total. Using counter one for the same value delivers two. |
| LW5 | Settings, Negative, Sticky | Accepted commands change the next uplink to DR4 at 14 dBm and defer the third until 26.104896 s. The negative control retains DR5. Dropping both reports of the first answers leaves the RX parameter and timing answers in the next uplink. They clear after a subsequent downlink. |
| LW5 | Fixed, Adaptive, Backoff | Both policies lose the second report from each gateway. The second uplink lasts 113.152 ms at fixed DR4 or 66.816 ms at DR5 including the LinkADR answer. Backoff separately starts with 128 unanswered frames and transmits at DR4. |
| LW6 | Join, JoinSecond | Over-the-air activation (OTAA) opens the join opportunities 5 and 6 s after the request ends. The accepts start at 6.061696 or 7.061696 s. The first reading uses counter zero. |
| LW6 | JoinLost, JoinBad, NonceLimit | A faded or damaged accept leaves a pending session at the server and no installed device session. Starting at the final DevNonce prevents reuse. |
| LW6 | JoinRestart, OldSession | After loss and a restart at 7.5 s the device advances DevNonce from 0 to 1. It installs JoinNonce 1, adds 867.1 MHz and uses RX1 offset 1 and a 2 s delay. OldSession first accepts ABP data, confirms the new session, then rejects old data and ignores a repeated DevNonce. |

## Model boundaries and parameters

**Radio.** The [topology](LoRaNetwork.ned) uses stock INET's scalar
RadioMedium, free-space loss, isotropic antennas and constant zero
propagation time. Both gateways are 100 m from the sensor. At 16 dBm
the first reports give −55.22 dBm and 61.78 dB signal-to-noise ratio
against a −117 dBm floor. The [radio](../../src/miot/physicallayer/wireless/lora/)
uses 125 kHz, coding rate 4/5, explicit header, eight preamble symbols
and low-data-rate optimization at SF11 and SF12. Only uplinks use the
radio payload CRC. The [Semtech SX1276 calculation](https://github.com/Lora-net/LoRaMac-node/blob/master/src/radio/sx1276/sx1276.c)
gives the symbol counts before rounding to milliseconds.

| EU rate | Spreading factor | Illustrative sensitivity | Maximum MACPayload without a repeater |
| --- | ---: | ---: | ---: |
| DR0 | 12 | −137 dBm | 59 B |
| DR1 | 11 | −134 dBm | 59 B |
| DR2 | 10 | −132 dBm | 59 B |
| DR3 | 9 | −129 dBm | 123 B |
| DR4 | 8 | −126 dBm | 250 B |
| DR5 | 7 | −123 dBm | 250 B |

Above-threshold signals that overlap at the same frequency and rate
collide. The receiver admits a packet at its start if enough search
time remains for preamble detection. It holds the radio until the end.
The default gateway has eight shared demodulators on three receive
chains. Only actual attempts occupy them. There is no capture, fading
distribution or cross-rate penalty. The `fadeCommand` fault sets the
selected transmission to −160 dBm. These thresholds and fault injections
are simulation choices without deployment calibration.

**Class A.** The [MAC](../../src/miot/linklayer/lorawan/) accepts
`PortData` messages on application ports 1–223. It queues up to 32
requests. The device clock has zero timing error in these runs, with
a 1 ms uncertainty allowance on either side, 1 ms wake time and eight
search symbols. RX1 uses the uplink channel and subtracts the offset
from the rate index with a floor at zero. The first ABP channel is
pinned for reproducibility. The device sets the adaptive data rate
(ADR) bit by default. Later channel selections draw among eligible
channels, avoiding the previous one when possible.

The example applies a 1% device budget separately below 868 MHz,
from 868 to below 869.4 MHz, and at or above 869.4 MHz. These are
simplified accounting bands. Gateway budgets default to unrestricted.
DutyCycleReq adds an aggregate limit of `1 / 2^MaxDutyCycle`.
For join requests and confirmed traffic configured
as susceptible to synchronized retries, MIoT also spaces transmissions
using the section 7 duty fractions of 1%, 0.1% and 0.01% across the
first hour, next ten hours and later time. The ordinary retry timer
adds a uniform 1–3 s after the nominal RX2 start. When access limits
dominate, MIoT adds up to 1 s of jitter. The access log separates
`bandFree`, `aggregateFree` and `backoffFree`.

The server can request LinkADR, RXParamSetup, RXTimingSetup and
DutyCycle settings. A configured request sequence goes in the first
queued response. The optional adaptive policy requests DR5 for a
nonnegative best reported SNR, otherwise one rate lower. Device
backoff uses the 64-frame ADR request threshold and 32-frame steps.
The confirmed retry after a valid non-ACK response is an explicit
model policy given the wording in TS001 §§4.3.1.3 and 5.2.

**Backhaul.** [Gateway and server modules](../../src/miot/applications/lorawan/)
use UDP port 1700 on separate point-to-point IPv4 links. A 20-byte
simulation envelope precedes the original radio bytes. Fields in
order are kind (1 byte, report 1 or command 2), gateway ID (1), rate
index (1), radio length (1), frequency in Hz (4), gateway-local
receive end or scheduled start in simulation ticks (8), signed power
in hundredths of dBm (2) and signed SNR in hundredths of dB (2).
Multi-byte fields use little-endian order.

PPP, IPv4 and UDP add 7, 20 and 8 bytes. At 100 Mbps the reference
80-byte report and 69-byte command take 6400 and 5520 ns to serialize.
The links subtract those times from the configured total delays.
Other lengths pay their actual serialization cost. Keep the link
rate, reference corrections and server estimate consistent when
changing the topology. A gateway knows its clock and command time.
Only the server compares clocks and session counters.

The server groups identical bytes, channel and rate within 1 ms of
the first corrected receive timestamp. It retains up to 256 groups,
discarding stale copies at age 10 s. It ranks candidates by SNR then
gateway ID within each window. Reservations conservatively hold each
transmitter until its booked end and duty cooldown. Each ABP address
has separate counters and a count of configured replies. The join
service provisions one device and JoinEUI pair. A warm restart keeps
session counters, nonce and access restrictions in simulation memory.

**Interpretation.** The profile follows the selected Class A procedures
in [TS001-1.0.4 §§3–7](https://resources.lora-alliance.org/getting-started-with-lorawan/ts001-1-0-4-lorawan-l2-1-0-4-specification)
and [RP002-1.0.4 §§2.3–2.4 and 4.1](https://resources.lora-alliance.org/technical-specifications/rp002-1-0-4-regional-parameters).
The listed [device-to-device correction](https://resources.lora-alliance.org/technical-specifications/errata-l2-1-0-4-d2d)
and [US915/AU915 mask correction](https://resources.lora-alliance.org/document/errata-cr-us915-and-au915-chmaskctrl-contradiction)
do not change these EU gateway experiments. Compare frame sizes,
unencrypted header fields, low counter bytes, options and ports with
captures. Payloads and Join Accept contents remain visible, and the
four-byte integrity marker uses simulation key contexts. The model
cannot establish cryptographic interoperability, regulatory compliance
or hardware range. Classes B and C, 1.1, roaming, relay and standardized
gateway backends are outside this [plan](../../doc/project/plans/lorawan.md).
