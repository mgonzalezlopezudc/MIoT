# Stop at 36 grams

<iframe class="replay-preview" title="Stop at 36 grams comparison" src="../replay/index.html?preview#espresso"></iframe>

<a href="../replay/index.html#espresso">Play both runs</a> · [Simulation settings](omnetpp.ini) · [Trace analysis](scenario.py)

A connected scale can tell an espresso machine when to stop a shot.
[Decent Espresso's scale](https://decentespresso.com/decentscale) is a
real example of this use of Bluetooth. In this experiment the machine
orders its valve to close when it receives a weight of at least 36.0 g.
The scale samples the cup and sends measurements as Bluetooth Low Energy
notifications. Coffee continues to flow during sampling, radio delivery
and valve closure.

A faster reporting rate should reduce the time the controller waits
for a qualifying sample. The two runs change that rate while keeping
the flow and control rule fixed. At 25.85 s the slow machine is still
pouring with a last reading of **35.9 g** and **37.44 g** in the cup.
The faster machine has closed its valve at **36.33 g**. Choose **Key
moment** to compare the cups.

![The two cups follow the same flow curve until the faster scale triggers a stop. The two valves close 0.9 seconds apart.](pour.svg)

The lines trace the mass **in the cup**. Each circle marks the stop
command and each square marks valve closure. The controller only knows
the most recent reading it received.

| Run | First qualifying sample | Stop command | Valve closed | Final mass |
| --- | --- | --- | --- | --- |
| OneHertz | 37.7 g at 26.0 s | 26.023536 s | 26.143536 s | 37.98 g |
| TenHertz | 36.1 g at 25.1 s | 25.123536 s | 25.243536 s | 36.33 g |

## Follow the reading that stops the pour

The scale advertises and the machine initiates a connection. Through the
Generic Attribute Profile (GATT), the machine finds the weight value
and enables notifications. The [bike computer](../cadence/README.md#how-the-computer-subscribes)
shows the setup exchange. Each connection has a 30 ms interval, so a
new sample may wait for a connection event before it travels.

At 25.1 s the scale samples 36.1 g. Until that notification arrives,
the machine still acts on the earlier 35.9 g reading. The scale display
updates at sampling and the machine display updates at delivery. The
green light beside **At the machine** flashes with each delivery.

In `TenHertz`, pause before event **22798**. Look for two **19-byte**
frames from `scale` to `machine` in **Message/Packet Traffic**.

![Sender events 22684 and 22792 are 19-byte transmissions from the scale. Three empty packet pairs separate them.](../replay/packets/ble-weigh.png)

The first frame at event **22684** carries 35.9 g. Three pairs of
10-byte packets follow as the radios meet every 30 ms. Those packets
carry no new measurement. At **22784** the machine opens the next
event, and the scale replies at **22792** with another 19-byte frame.
The packet length identifies its size. Decoding the value reveals
whether it satisfies the stop rule.

Switch to **Log** and filter for `Machine: scale reports`. The capture
also includes the matching Attribute Protocol (ATT) notifications and
the instant the scale updates its value.

![The machine receives 35.9 g, the scale samples 36.1 g at 25.1 s and the machine issues STOP at 25.123536 s.](../replay/packets/ble-stop.png)

| Host event | Time (s) | What changed |
| --- | --- | --- |
| 22689 | 25.003536 | The machine receives `1b 03 00 67 01`. The last two bytes encode 359 tenths of a gram. Continue pouring. |
| 22774 | 25.100000 | The scale samples 36.1 g and updates its value to `69 01`. The machine still displays 35.9 g. |
| 22797 | 25.123536 | The machine receives `1b 03 00 69 01`. The new value is 361 tenths of a gram. Command the valve to close. |

The common prefix `1b 03 00` means a notification for handle 3.
Read the two weight bytes least significant first. For example,
`69 01` represents `0x0169`, or 361. The **STOP** command is local to
the machine. The only value crossing the radio link here is the weight.

[![The Qtenv scale and machine both report 36.1 grams. The machine issues STOP at event 22797.](../replay/packets/espresso.png)](../replay/packets/espresso.png)

## Where the extra coffee comes from

Choose **Timing** and select **Stop command**, then **Valve closes**.
For the 10 Hz shot, separate three contributions to the **0.33 g** excess.

| Stage | Time or observation | Added mass |
| --- | --- | --- |
| Wait for a sample | At 25.1 s the model already holds 36.064 g. | 0.064 g above target |
| Deliver the reading | 23.536 ms from sample to host delivery, including 152 µs on air | 0.043 g |
| Close the valve | Flow continues for 120 ms after the command. | 0.221 g |

The 1 Hz scale also reported 35.9 g at 25 s. Its next sample came at
26 s, 0.9 s after the 10 Hz sample. Both qualifying samples took
23.536 ms to arrive. At 1.84 g/s, multiplying the extra 0.9 s by the
flow rate predicts 1.656 g. That matches the difference between the
unrounded final masses in these runs.

## What determines the weight

The [cup model](../BleEndpoint.ned) starts with a tared cup. After five
seconds of pre-infusion the flow rises linearly from zero to 1.84 g/s in
one second and stays there until closure. Integrating that flow gives
`1.84 × (t − 5.5)` grams after 6 s, with time capped at closure.
Only the scale samples that mass and rounds it to 0.1 g. The replay's
**In the cup** readout shows the underlying model to two decimal places.
The controller sees only the delivered tenths of a gram.

The [network](EspressoNetwork.ned) places the machine 20 cm across and
35 cm above the scale. The distances, flow curve, latency, target and
two-byte weight format are illustrative choices. The model uses MIoT's
custom service. It omits measurement noise, residual drips, predictive
stopping and vendor-specific controls.

## Repeat the shot

After building MIoT, run from the project root. In Qtenv use **Run Until**
and stop before event 22798 to inspect the command.

```bash
source setenv
python3 showcases/applications/run.py espresso
cd showcases/applications/espresso
miot --release -u Qtenv -c TenHertz -r 0
```
