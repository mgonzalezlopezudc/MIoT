# Stop at 36 grams

[Play both runs](../replay/index.html#espresso) · [Simulation settings](omnetpp.ini) · [Trace analysis](scenario.py)

At 25.85 s one machine is still pouring. Its last reading says **35.9 g**
but the cup already holds **37.44 g**. The other machine has closed its
valve at **36.33 g**. Choose **Key moment** to compare the two cups.

A connected scale can tell an espresso machine when to stop a shot.
[Decent Espresso's scale](https://decentespresso.com/decentscale) is a
real example of this use of Bluetooth. Here the machine uses a simple
rule. It orders the valve to close on the first received weight of at
least 36.0 g. Only the scale's reporting rate changes.

| Run | First qualifying sample | Stop command | Valve closed | Final mass | Over target |
| --- | --- | --- | --- | --- | --- |
| OneHertz | 37.7 g at 26.0 s | 26.023536 s | 26.143536 s | 37.98 g | 1.98 g |
| TenHertz | 36.1 g at 25.1 s | 25.123536 s | 25.243536 s | 36.33 g | 0.33 g |

## Follow the reading that stops the pour

The scale beneath the cup advertises. The machine initiates a connection,
discovers the scale's GATT characteristic and subscribes to notifications.
Both connections have a 30 ms interval. Each sample waits for a connection
event. The scale display updates when it samples. The machine's display
changes only when the notification arrives. The green light beside
**At the machine** flashes on each delivery.

[![The Qtenv scale and machine both report 36.1 grams. The machine issues STOP at event 22797.](../replay/packets/espresso.png)](../replay/packets/espresso.png)

In `TenHertz`, event 22797 delivers `1b 03 00 69 01` to the machine.
The Attribute Protocol notification (`1b`) names handle 3 (`03 00`).
The last two bytes, least significant first, encode 361 tenths of a gram.
The machine commands a stop. The valve takes another 120 ms to close.

Choose **Timing** and select **Stop command**, then **Valve closes**.
The cup continues filling between these marks. At 1.84 g/s the delay
alone adds about 0.22 g. The faster scale reduces the wait for a fresh
sample. It cannot remove the valve delay. Both threshold samples took
23.536 ms to reach the machine in this run.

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
