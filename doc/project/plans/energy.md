# Measure the energy cost of timely delivery

Should a sensor spend more time listening if that lets the controller
act on a fresh reading? Start with the existing [6TiSCH scheduling
experiment](../../../examples/sixtisch/comparison.md). Keep the offered
traffic, interferer and observation interval fixed. Measure electricity
at the sender and sink separately, then add their costs.

The radio profiles use stock INET 4.8.0. The optional
[E3 example](../../../examples/energy/README.md#whole-device-illustration-e3)
adds illustrative processor and sensor loads to 6TiSCH and reports
energy per timely reading. It uses ideal storage. The [E4 example](../../../examples/energy/README.md#depletion-and-recharge-illustration-e4)
uses a finite store and a delayed generator to measure shutdown, restart
and spilled harvest on a separate Wi-Fi network.

## What the first experiment can tell us

A feasibility run on MIoT `b0a5cf0` used the existing 18 s workload,
40 readings per run and seed sets 0–4. A temporary configuration attached
INET power consumers to nodes 0 and 1. Node 2 supplies interference and
is outside the energy budget. All figures below use **illustrative**
electrical powers of 10 mW in receive mode, 200 mW in transmit mode and
zero while off. These deliberately simple values make the arithmetic
independently checkable. They describe no particular device.

| Schedule | Mean sender (mJ/run) | Mean sink (mJ/run) | Mean pair (mJ/run) | Within 250 ms, pooled | Pair (mJ/on-time reading) |
| --- | ---: | ---: | ---: | ---: | ---: |
| Fixed | 49.215 | 16.439 | 65.653 | 5 / 200 | 65.653 |
| Hopping | 45.851 | 21.538 | 67.389 | 5 / 200 | 67.389 |
| Adaptive | 41.388 | 30.376 | 71.765 | 200 / 200 | 1.794 |

Adaptive scheduling consumed more across the pair. The sender spent
less because its shorter transmit time outweighed the extra listening
at these powers. The sink bore the larger cost. Hopping and Adaptive
both delivered all 200 readings, so counting deliveries alone hides
the timing difference. The interferer in this example deliberately
coincides with shared cells. Vary phase and load before generalizing.

For example, the Hopping sender in seed 0 spent 281.504 ms in receive
mode and 211.640 ms in transmit mode, rounded to microseconds. Its radio used
about **45.143 mJ** (10 × 0.281504 + 200 × 0.211640). The table uses
unrounded vector intervals. Sum joules across runs before dividing by
the total number of timely readings. Include runs with zero successes
in the numerator. If the total count is zero, report the ratio as
undefined and retain the total energy and count.

## E1. Reproduce the baseline and close the energy balance

In the feasibility runs, the traffic summaries matched with and
without consumers for all 15 schedule and seed combinations in debug
and release. The two builds gave the same energy totals. This check
covers the fields exported by the existing summary.

The [E1 example](../../../examples/energy/README.md) now provides
the overlay and commands to repeat this comparison. It reuses the
[existing network](../../../examples/sixtisch/JoinNetwork.ned) and
[traffic configuration](../../../examples/sixtisch/comparison.ini).

The [summary](../../../examples/energy/summary.py) integrates each
radio's power consumption, holds the last sample until 18 s and
compares the result with the node's storage load and the energy
calculated from radio modes. The consumer and storage account for
the same load. Adding their integrals would double the result.

For future profiles retain the initial state, known end time, finite
nonnegative loads and full measurement interval. Exercise constant
power, repeated timestamps, a change at the stop time and a nonzero
final interval. When checking rounded millisecond columns from the
[traffic summary](../../../examples/sixtisch/compare.py), allow
0.00011 mJ per radio for the two rounding errors in this profile.
Repeat without the overlay and compare packet sequences, times,
retries, drops and schedule decisions in matched runs.

## E2. Attach a power profile to each radio

The [sourced radio examples](../../../examples/energy/README.md#sourced-radio-profiles-e2)
cover the first three rows below. The [environmental sensor](../../../showcases/lorawan/environment/README.md)
uses the same Class A profile with three packet representations.
These cases use constant electrical power per state. Retuning gaps
and changes in radio settings still need separate calibration.

```mermaid
flowchart TD
    Radio[Radio mode and signal state] --> Consumer[Electrical power in W]
    Consumer --> Source[One energy source per device]
    CPU[Processor and sensor loads] --> Source
    Source --> Meter[Energy over the observation interval]
    Sink[Unique application deliveries and times] --> Summary[Cost per delivered and timely reading]
    Meter --> Summary
```

Use INET's [state-based consumer](https://github.com/inet-framework/inet/blob/v4.8.0/src/inet/physicallayer/wireless/common/energyconsumer/StateBasedEpEnergyConsumer.cc)
when a constant draw per state is sufficient. It distinguishes idle
listening, a busy channel, reception, transmitter idle and transmission.
If power changes with radio settings during a run, introduce a selectable
consumer under `src/miot/power/` that accounts for elapsed time before
applying the new setting. Use one consumer for each physical radio.
Keep the configured radiated power separate from the electrical input.

| Profile | Integration point | First check |
| --- | --- | --- |
| IEEE 802.15.4 and TSCH | Attach the consumer to [the interface radio](../../../src/miot/linklayer/ieee802154/Ieee802154StandardInterface.ned). | A reserved receive opportunity with no packet still costs listening time. Compare an idle slot with a retry. |
| LoRaWAN Class A | Add optional storage to [LoRaDevice](../../../src/miot/applications/lorawan/LoRaNodes.ned) and connect its radio. | Compare FirstWindow, SecondWindow and TooLate. Attribute wakeup, RX1, RX2 and sleep separately. Check whether a valid RX1 reception suppresses RX2. |
| Bluetooth LE | Trace [controller reservations](../../../src/miot/linklayer/ble/BleController.cc) alongside [radio changes](../../../src/miot/physicallayer/wireless/ble/BleRadio.cc). | Compare passive scanning, active scanning and a lost acknowledgment. Establish which reserved turnaround intervals actually change the radio state. |
| Thread | After [TH5](thread.md#th5-deliver-to-a-sleepy-child), observe the child's polls and the parent's indirect queue. | Compare the same downlink offered to a listening child and a sleepy child. Include both devices' energy and any expired command. |

Enable the relevant power and radio vectors before the wildcard in
[the LoRaWAN configuration](../../../examples/lorawan/omnetpp.ini),
which disables vector recording. Check for actual samples at startup.
If a controller accounts for retuning while the radio appears off,
document that gap. Add an explicit transition interval only when the
state trace and the hardware profile justify it. Charge it once. A
buffered MQTT-SN or LwM2M transaction alone gives no evidence that
the receiver slept.

Publish each profile's voltage, operating mode, transmit setting, data
rate, source revision and measurement conditions. Convert current to
power at the specified voltage. Identify measured, datasheet and assumed
values individually. Keep the synthetic E1 profile available as a control.
Sweep receive and transmit costs independently to expose rankings that
depend on those choices.

## E3. Account for the whole device and useful work

Add processor, sensor and actuator consumers only when there is an
observable activity interval or a sourced energy cost per operation.
For concurrent work on one processor, account for its shared active
time once. Capture simultaneous radio and processor loads separately.
Keep existing protocol delays unchanged unless a separate experiment
explicitly introduces processing contention.

Carry a measurement identity from production to the application that
uses it. For E1 use the sender sequence number and send time. For a
store-and-forward path retain the original sampling time through every
gateway. Count the first valid delivery for each identity, record
duplicates separately and count equality with the deadline as timely.
Report offered, delivered, late and outstanding counts, elapsed time,
energy per node and per component, and both energy ratios. Reconcile
offered readings with final outcomes at a declared cutoff. Compare an
empty workload over the same interval to expose baseline consumption.

## E4. Make depletion and recharge observable

On an INET StandardHost, set `hasStatus = true`, use
`SimpleEpEnergyStorage` and attach `SimpleEpEnergyManagement`.
Start with a synthetic 1 J store and a constant 100 mW load.
With a 0.2 J shutdown threshold and no other loads the crossing
is at 8 s. Under uninterrupted load the [INET manager](https://github.com/inet-framework/inet/blob/v4.8.0/src/inet/power/management/SimpleEpEnergyManagement.cc)
schedules its check one simulation tick later. Distinguish that check
from completion of shutdown. Verify the actual lifecycle event,
residual energy and absence of post-shutdown transmissions.
Check depletion during a transmission and while an application retry
is pending. Define which protocol state survives restart for each model.

Then add a controlled harvester, separate shutdown and restart thresholds,
and an upper capacity limit. Check the balance between initial energy,
accepted harvest, consumption and final storage. Report spilled harvest
and time unavailable. Inspect the final interval even if the last stored
sample precedes simulation end. Report time to first outage and the
fraction of deadlines met across restarts. Battery chemistry, aging
and field lifetime predictions require separately validated parameters.

Run the [shared implementation checks](README.md#how-to-verify-each-implementation-change)
at each milestone. Preserve per-run inputs, vectors, summaries and
matched controls under `out/`. The E1 feasibility measurements cover
the two simulated radios only.

## E5. Compare sensor energy with measured-current profiles

The [matched uplink experiment](../../../examples/energy/calibration/README.md)
uses Thread, Bluetooth LE, LoRaWAN and 6TiSCH to deliver one 16-byte reading
with a 250 ms deadline during a six-second run. Its reference profiles
use measured state currents where available and document where the mapping
uses typical datasheet values. E1–E4 provide the synthetic and
datasheet controls that the experiment builds on.

Measure the transmitting sensor in all four cases, and account separately
for the receiver when a profile is available. Report the full observation
interval, the interval starting at the offer, and the difference from a
matched empty run. Equal application payloads and deadlines let us compare
the energy and service of the selected configurations. Distinct receive
policies, hardware boundaries and network setup costs remain part of the
interpretation.

The [checker](../../../tests/check-energy-calibration.py) reconciles
radio states with measured-profile consumer and storage power intervals.
It checks a LoRaWAN energy calculation against both empty Class A receive
windows, and repeats the reading workloads with no energy metering to
compare the recorded radio and application traces. Varying RX and TX
powers on the same recorded activity illustrates how sensitive these
results are to profile and state-mapping choices.
