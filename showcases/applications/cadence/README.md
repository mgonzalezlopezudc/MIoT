# The two-second sprint

[Play both runs](../replay/index.html#cadence) · [Simulation settings](omnetpp.ini) · [Trace analysis](scenario.py)

At 7.12 s both bike computers have just heard about the rider's tenth
crank revolution. One shows **100 rpm** and the other **120 rpm**.
Both received every reading sampled before the end of the run. Why do
they disagree?

The rider pedals at 80 revolutions per minute (rpm), accelerates to 120 rpm
at 5.25 s and returns to 80 rpm at 7.25 s. The sensor reports a running
count and the time of the **last completed revolution**. The computer
calculates the average over the turns since the previous report. The first
report only establishes a baseline.

| Run | Previous turn and time | Latest turn and time | Calculation at 7.003560 s | Reports received in 15 s |
| --- | --- | --- | --- | --- |
| EveryThreeSeconds | 5 at 3.75 s | 10 at 6.75 s | 5 turns in 3 s → 100 rpm | 5 |
| EverySecond | 8 at 5.75 s | 10 at 6.75 s | 2 turns in 1 s → 120 rpm | 14 |

Choose **Key moment**, then **Timing**. Both computers receive turn 10 at
the same time. Only the faster reporting window fits completely inside the
sprint. Step past 7.25 s to see how long the old reading stays on screen.
The pedal animation interpolates between the recorded revolutions.

## Read the crank sensor

The sensor advertises. The handlebar computer initiates a connection,
discovers the sensor value through the Generic Attribute Profile (GATT)
and enables notifications. The connection interval is 30 ms in both runs.
The application chooses when to report. Empty connection events between
reports add no new measurements.

[![Qtenv shows ten crank turns and a 120 rpm display. The log shows the received notification at event 6163.](../replay/packets/cadence.png)](../replay/packets/cadence.png)

In `EverySecond`, find `BLE att-rx` at event 6163. The Attribute Protocol
(ATT) bytes are `1b 03 00 02 0a 00 00 03`. The first three bytes indicate
a notification for handle 3. The remaining fields follow the crank-only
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
That gives exactly one second for two revolutions. Using packet arrival
times instead would include the wait for the next connection event.

## Reproduce the ride

After building MIoT, run from the project root.

```bash
source setenv
python3 showcases/applications/run.py cadence
cd showcases/applications/cadence
miot --release -u Qtenv -c EverySecond -r 0
```

In Qtenv choose **Run Until** and stop before event 6164. The
[network](BikeNetwork.ned) draws the devices on the frame. Their modeled
separation is one metre. The [instrument settings](../BleEndpoint.ned)
specify the sprint and clock offset. When a report and a turn coincide
in these runs, the report samples first. A sample at the 15 s cutoff has
no time to arrive.

The sprint, timing and distance are illustrative. MIoT uses its custom
GATT service and characteristic identifiers. The example exercises the
crank fields and averaging rule without implementing the full cycling
profile, a wheel sensor or a commercial head unit's smoothing algorithm.
