# The two-second sprint

<iframe class="replay-preview" title="The two-second sprint comparison" src="../replay/index.html?preview#cadence"></iframe>

<a href="../replay/index.html#cadence">Play both runs</a> · [Simulation settings](omnetpp.ini) · [Trace analysis](scenario.py)

A bike computer needs a cadence, measured in crank revolutions per
minute (rpm). The sensor sends a running revolution count and the time
of the **last completed revolution** over Bluetooth Low Energy (BLE).
The computer compares successive reports and calculates the average
rate across those turns. Its first report establishes the baseline.

Now imagine a two-second sprint from 80 to 120 rpm. A report spanning
both ordinary pedalling and the sprint will average them together. A
shorter reporting window can fit inside the sprint and reveal the peak.
The two computers here receive every reading sampled before the run
ends, yet at 7.12 s one shows **100 rpm** and the other **120 rpm**.
The rider accelerates at 5.25 s and returns to 80 rpm at 7.25 s.

![The three-second window starts at turn 5 before the sprint. The one-second window starts at turn 8 during the sprint. Both end at turn 10.](turns.svg)

| Run | Previous turn | Average at 7.003560 s | Reports in 15 s |
| --- | --- | --- | --- |
| EveryThreeSeconds | 5 at 3.75 s | 5 turns in 3 s → 100 rpm | 5 |
| EverySecond | 8 at 5.75 s | 2 turns in 1 s → 120 rpm | 14 |

For the three-second window, five turns in three seconds give
5 × 60 / 3 = 100 rpm. For the one-second window, two turns give
2 × 60 / 1 = 120 rpm. Choose **Key moment**, then **Timing**, and
check turn 10 in both runs. The faster window fits inside the sprint.
Step past 7.25 s to see how long the last calculated value remains on
screen. The pedal animation interpolates between recorded revolutions.

## How the computer subscribes

The sensor first advertises its presence and the computer initiates a
connection. The Generic Attribute Profile (GATT) organizes the sensor
value as a characteristic identified by a handle. The computer discovers
that handle and writes the associated configuration descriptor to
enable notifications. Once enabled, the sensor can send new values at
connection events without an application read for each sample.

In `EverySecond`, stop before event **276**. In Qtenv's
**Message/Packet Traffic** view, follow **Relevant Hops** from
advertisement through discovery and the write. Each row is a radio
transmission.

![Qtenv packet traffic from the initial advertisement through the write response. The final four rows are selected.](../replay/packets/ble-subscribe.png)

| Sender events | Exchange | What the computer learns or does |
| --- | --- | --- |
| 8 and 16 | Advertisement and connection request | Select the crank sensor and establish a 30 ms connection interval. |
| 59 and 96 | Primary service discovery | The custom sensor service occupies handles 1 through 4. |
| 117 and 154 | Characteristic discovery | The sensor stores the reading at handle 3. |
| 175 and 212 | Descriptor discovery | Handle 4 controls notifications. |
| 233 and 270 | Write request and response | Enable notifications and receive confirmation. |

The computer begins each connection event. While the sensor host
prepares a response, the radios can still exchange empty packets. The
10-byte frames at events 244 and 262 carry no application data. The
15-byte frame at 270 carries the write response. Radio activity between
a request and a response therefore does not imply another measurement.

Switch to **Log** and filter for `BLE att-rx|BLE cccd` with **Regular
expression** enabled. These are the Attribute Protocol (ATT) messages
as the two hosts decode them.

![At event 238 the sensor accepts a write to handle 4 and records cccd=1. At event 275 the computer receives the response byte 13.](../replay/packets/ble-enable.png)

At event **238**, `12 04 00 01 00` writes 1 to handle 4. This sets the
Client Characteristic Configuration Descriptor (`cccd=1`). At event
**275**, `13` confirms the write. In these log lines, `handle=` identifies
the local **connection**. Read the attribute handle from the bytes after
the opcode in the write request.

## How ten turns become 120 rpm

The rate calculation uses the sensor's event clock. A fixed-width
clock eventually wraps to zero, so a later report can contain a smaller
timestamp. Continue to just before event **6164** and filter for
`Bike computer`. The readings delivered at 6.013560 s and 7.003560 s
show the count rising from 8 to 10 while the timestamp wraps.

![Qtenv records turn 8 with 65,280 ticks at event 5299 and turn 10 with 768 ticks at event 6163.](../replay/packets/ble-turns.png)

The crank radio starts sending at event **6158** on data channel 10.
At event **6163** the computer receives `1b 03 00 02 0a 00 00 03`.
The first three bytes indicate a notification for handle 3.
The remaining fields follow the crank-only
measurement in the [Bluetooth SIG Cycling Speed and Cadence Service,
§3.1](https://www.bluetooth.com/wp-content/uploads/Files/Specification/HTML/CSCS_v1.0/out/en/index-en.html).

| Bytes | Meaning |
| --- | --- |
| `02` | Crank data present, wheel data absent |
| `0a 00` | 10 cumulative revolutions, least significant byte first |
| `00 03` | Last crank event at 768 ticks on a 1,024 Hz clock |

The 16-bit clock wraps every 64 seconds. Starting the sensor clock at
58 s makes a wrap visible during this short ride. The previous report
carried 65,280 ticks. Count 256 ticks to the wrap, then another 768.
That gives exactly one second for two revolutions and predicts 120 rpm.
The notifications arrived only 0.990 s apart. Their delivery spacing
would give about 121.2 rpm because each report waited a different time
for a connection event. The event timestamps preserve the interval
between turns across that variable transport delay.

[![Qtenv shows ten crank turns and a 120 rpm display. The log shows the received notification at event 6163.](../replay/packets/cadence.png)](../replay/packets/cadence.png)

The crank module shows ten revolutions. The computer displays the
rate it calculated from the last two reports.

## Reproduce the ride

After building MIoT, run from the project root.

```bash
source setenv
python3 showcases/applications/run.py cadence
cd showcases/applications/cadence
miot --release -u Qtenv -c EverySecond -r 0
```

In Qtenv choose **Run Until** and stop before event 276, then 6164. The
[network](BikeNetwork.ned) draws the devices on the frame. Their modeled
separation is one metre. The [instrument settings](../BleEndpoint.ned)
specify the sprint and clock offset. When a report and a turn coincide
in these runs, the report samples first. A sample at the 15 s cutoff has
no time to arrive.

The sprint, timing and distance are illustrative. MIoT uses its custom
GATT service and characteristic identifiers. The example exercises the
crank fields and averaging rule without implementing the full cycling
profile, a wheel sensor or a commercial head unit's smoothing algorithm.
