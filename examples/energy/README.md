# Energy per timely reading in the 6TiSCH scheduling comparison

This example adds a synthetic electrical load to the sender (node 0) and
sink (node 1) of the [6TiSCH comparison](../sixtisch/comparison.md). Node 2
is an interferer and is outside the energy budget. The traffic, schedules
and 18 s run duration come from the existing comparison configuration.
Start with the two radios below or [include the processors and sensor](#whole-device-illustration-e3).

In five radio-only runs per schedule with seeds 0–4, Hopping and Adaptive both
delivered every reading. Adaptive spent an extra 4.376 mJ per run across
the pair and brought 195 more readings within the deadline across all runs.

| Schedule | Delivered out of 200 | Within 250 ms | Pair mJ per run (mean) | Pair mJ per timely reading |
| --- | ---: | ---: | ---: | ---: |
| Fixed | 119 | 5 | 65.653 | 65.653 |
| Hopping | 200 | 5 | 67.389 | 67.389 |
| Adaptive | 200 | 200 | 71.765 | 1.794 |

These results depend on the interferer's timing and a synthetic power
profile. The radios draw 0 mW when off, 1 mW while sleeping or switching,
10 mW in receiver mode and 200 mW in transmitter mode. Each receive
substate uses the same power. The same holds for transmit substates.
Transceiver mode would require tracking both at once, so the analysis
rejects it and any unknown mode. Keep the profile in the analysis and
the INI in sync.

## Reproduce the comparison

Start in the repository root with a release build.

```bash
source setenv
mkdir -p "$MIOT_ROOT/out"
out=$(mktemp -d "$MIOT_ROOT/out/energy-XXXXXXXX")
cd "$MIOT_ROOT/examples/energy"
for cfg in Fixed Hopping Adaptive; do
    for seed in 0 1 2 3 4; do
        dir="$out/$cfg-$seed"
        mkdir "$dir"
        miot --release -u Cmdenv -f "$MIOT_ROOT/examples/energy/energy.ini" \
            -c "$cfg" -r "$seed" --result-dir="$dir" >"$dir/log" 2>&1 || exit 1
    done
done
python3 "$MIOT_ROOT/examples/energy/summary.py" --runs "$out/runs.csv" \
    --pooled "$out/pooled.csv" "$out"/*/
python3 ../sixtisch/compare.py "$out"/*/ > "$out/traffic.csv"
echo "$out"
```

To check whether the energy model affects traffic, repeat the loop in
a fresh directory with `-f "$MIOT_ROOT/examples/sixtisch/comparison.ini"`.
Run only the `compare.py` command on that set. Compare the two
`traffic.csv` files with `diff -u` to check the exported traffic metrics.

## Read the results

Keep the log, scalar file and vector file together for each run. The
[summary script](summary.py) requires normal termination at 18 s, matching
result IDs and unique schedule and seed pairs. A subset of schedules
is fine if each uses the same seeds. Check the reported run count
against the intended experiment, since a seed missing from every
schedule cannot be detected.

The script uses [the comparison log reader](../sixtisch/compare.py) to
recover sequence numbers in sink dispatch order. It pairs those numbers
with the application receive timestamps in order and looks up the
corresponding send times by sequence number. It checks for duplicate
or out-of-range sequences and uses decimal timestamps to include a
reading that arrives exactly 250 ms after its send time.

For each radio, `runs.csv` gives seconds in each mode and three estimates
of energy in joules. The consumer power integral, the storage load
integral and the sum of mode durations times profile powers must agree.
Each vector must have a finite, nonnegative state at or before time zero
and finite, nondecreasing timestamps. The last sample at each timestamp
applies until the next change or 18 s. A change at 18 s adds no energy.

The consumer and storage measure the same load. Pair energy adds only
the two consumer integrals. In `pooled.csv`, divide total pair energy
by the total timely count, including energy from runs with zero timely
readings. A zero denominator gives `undefined`. For example, Hopping
used 336.943 mJ in five runs and delivered five timely readings, giving
67.389 mJ per timely reading.

These measurements cover only the two radios. Estimating battery
lifetime would require additional device loads and a battery model.
See the [energy plan](../../doc/project/plans/energy.md) for scope and
follow-up experiments.

## Sourced radio profiles (E2)

The opt-in [TSCH](tsch.ini), [LoRaWAN](lorawan.ini), and [BLE](ble.ini)
configurations attach one INET state-based electrical consumer to each
measured device and an ideal storage that records its load. The default
examples do not enable these consumers. The [LoRaWAN include](lorawan-power.inc)
can also be included in another configuration with `device[*]` and `radio`
modules. Put it before any `**.vector-recording = false` setting. It
records the actual state changes, including empty receive windows. The
profiles stay fixed even when RF power or data rate changes. Electrical input and radiated power are different.

| Radio | Input voltage | Electrical RX | Electrical TX | Source and applicability |
| --- | ---: | ---: | ---: | --- |
| CC2420, 802.15.4/TSCH | 3 V | 56.4 mW | 52.2 mW | [TI CC2420 datasheet rev. C](https://www.ti.com/lit/ds/symlink/cc2420.pdf), section 6.10, typical 18.8 mA RX and 17.4 mA TX at 0 dBm, 250 kb/s. The PHY defaults to 0 dBm. |
| SX1276, LoRaWAN | 3.3 V | 33.99 mW | 297 mW | Semtech SX1276/77/78/79 datasheet, [rev. 4, table 10](https://www.mouser.com/datasheet/2/761/sx1276-1278113.pdf#page=19), [Semtech product page](https://www.semtech.com/products/wireless-rf/lora-connect/sx1276). Typical draws are 10.3 mA, LoRa, 868 MHz band, 125 kHz, LNA boost off and 90 mA at +17 dBm using PA_BOOST and external matching. Values are typical at 25 °C. The model sends at +16 dBm. Applying the +17 dBm figure is an explicit approximation. RX1 is DR5/SF7 and RX2 DR0/SF12. The tabulated receiver conditions use SF12 and coding rate 4/6, so using the same RX current at DR5 is an assumption. |
| nRF52832, BLE | 3 V | 16.2 mW | 15.9 mW | [Nordic nRF52832 product specification v1.9](https://docs-be.nordicsemi.com/bundle/nRF52832_PS_v1.9/raw/resource/enus/nRF52832_PS_v1.9.pdf), RADIO electrical specification, 5.4 mA RX at 1 Mb/s and 5.3 mA TX at 0 dBm with DC/DC. These are peak radio currents, applied here as constant active-state draws. The model uses LE 1M and 0 dBm. |

The profile multiplies current by voltage to obtain power. RX idle, busy, and receiving use the same RX value. Transmitter
idle is assumed to draw the TX value. The CC2420 profile maps sleep and
switching to its 426 µA oscillator-on idle state (1.28 mW rounded) and off
to zero. The SX1276 profile maps sleep to 0.2 µA (0.00066 mW) and switching
to its 1.6 mA standby state (5.28 mW), from datasheet table 6. Off is zero.
BLE off, sleep and switching are assumed zero. These state mappings are
assumptions about how the simulated states correspond to hardware.
No CPU, sensor, board, regulator loss or battery depletion is included.
For BLE, controller `transmit()` and `txEnd()` set the radio off during
reserved turnaround. `advance()` tunes at the end of a reserved retune.
Those intervals therefore have zero charge here, even though a physical
controller would consume energy. No extra transition charge is inferred.

### Run the controls

The commands below use the debug executable, seed 0, and a fresh output
folder. Use absolute result paths because OMNeT++ resolves relative result
paths from the INI directory. `profiles_summary.py` checks normal termination,
matching result IDs, samples from time zero, and equality of consumer,
storage and mode integrals. It rejects transceiver and unknown modes. It
uses the powers above. Update the script if changing the profile.

```bash
source setenv
out=$(mktemp -d "$MIOT_ROOT/out/energy-profiles-XXXXXXXX")
for spec in 'lorawan FirstWindow SecondWindow TooLate' 'ble Active Passive Notify LostAck' 'tsch Fixed Hopping Adaptive'; do
    set -- $spec
    kind=$1; shift
    for cfg in "$@"; do
        dir="$out/$kind-$cfg"; mkdir -p "$dir"
        miot --debug -u Cmdenv -f "$MIOT_ROOT/examples/energy/$kind.ini" \
            -c "$cfg" -r 0 --result-dir="$dir" >"$dir/log" 2>&1 || exit 1
    done
    python3 "$MIOT_ROOT/examples/energy/profiles_summary.py" "$kind" \
        "$out"/"$kind"-*/ > "$out/$kind.csv" || exit 1
done
python3 "$MIOT_ROOT/examples/sixtisch/compare.py" "$out"/tsch-*/ > "$out/traffic.csv"
echo "$out"
```

### What the controls show

The following results cover one run per case with seed 0.
LoRaWAN measures the device radio for 6 s. The first uplink is identical.
`FirstWindow` receives a valid RX1 reply and suppresses RX2. `SecondWindow`
misses RX1 and receives at RX2. `TooLate` receives neither reply. The
window columns partition the run into [0,2), [2,3), and [3,6] seconds.
They include sleep and switching energy, and RX2 may continue beyond 4 s.

| LoRaWAN case | Radio mJ | RX1 listening ms | RX2 and later listening ms |
| --- | ---: | ---: | ---: |
| FirstWindow | 19.768 | 42.216 | 0 |
| SecondWindow | 57.979 | 10.192 | 1156.072 |
| TooLate | 27.663 | 10.192 | 264.144 |

For TSCH, Fixed, Hopping and Adaptive use 65.778, 55.853 and 109.475 mJ
respectively across the sender and sink over 18 s. The underlying run logs
show 35, 15 and 0 transmission timeouts, and 20, 40 and 40 readings delivered
out of 40. An empty Fixed sink opportunity at 0.17102–0.17322 s holds RX
for 2.2 ms, costing 0.124 mJ under this profile. Comparing schedules changes
several activities at once, so the total difference is not a per-retry cost.
The interferer is excluded, as in E1.

The Fixed/Hopping ranking depends on the electrical assumptions. Reweighting
exactly the recorded state durations with half RX power and unchanged TX
power gives 39.585/35.696 mJ. Keeping RX unchanged and multiplying TX by six
gives 132.736/133.543 mJ. The ranking reverses because Hopping has more TX
and less RX time. This sensitivity calculation holds radio schedules and delivery
outcomes fixed. For other draws, calculate `RX seconds × RX watts + TX seconds × TX
watts` per node, adding the other mode costs as applicable.

BLE Active and Passive scanner energy is 0.321 and 0.324 mJ over 20 ms.
The corresponding advertiser uses 0.00959 and 0.00990 mJ. The 1 s Notify
and LostAck runs use 1.42860 and 1.42858 mJ summed across both radios. The
lost acknowledgment changes their RX/TX time but barely changes this
particular energy estimate because the chosen RX and TX draws are similar.
It does not establish a general cost for retransmissions. Inspect the event
logs and radio vectors when choosing a different run or turnaround model.

## Whole-device illustration (E3)

In the seed 0 run, Adaptive spent 123.965 mJ across the two devices
and delivered all 40 readings on time. Fixed spent less at 108.997 mJ,
but only one reading met the deadline. The cost per timely reading was
3.099 mJ for Adaptive and 108.997 mJ for Fixed.

[device.ini](device.ini) adds three loads to the E1 radio profile.
The powers and durations are **illustrative assumptions**. Each event
starts an interval at the active power shown below.

| Component | Trigger | Idle | Active | Duration |
| --- | --- | ---: | ---: | ---: |
| Sender CPU | UDP send | 1 mW | 20 mW | 10 ms |
| Sender sensor | UDP send | 0 mW | 5 mW | 5 ms |
| Sink CPU | UDP receive | 1 mW | 20 mW | 10 ms |

The example takes the UDP send time as the production time. The sensor
load starts at that event, so it cannot tell us how long a physical
sensor took to sample before transmission. The intervals add electrical
load without delaying packet processing. There is no actuator.

Each component has one [consumer](../../src/miot/power/OperationEpEnergyConsumer.ned)
on its node's ideal storage. Overlapping intervals on the same component
count once. Different components can draw power simultaneously. The
summary integrates each power vector up to 18 s and compares the sum
with the storage load. Adding that storage integral to the sum would
count the same energy twice.

Run from the repository root with a release build.

```bash
source setenv
out=$(mktemp -d "$MIOT_ROOT/out/energy-device-XXXXXXXX")
cd "$MIOT_ROOT/examples/energy"
for cfg in Fixed Hopping Adaptive EmptyFixed OverlapFixed; do
    dir="$out/$cfg-0"
    mkdir "$dir"
    miot --release -u Cmdenv -f device.ini -c "$cfg" -r 0 \
        --result-dir="$dir" >"$dir/log" 2>&1 || exit 1
done
python3 device_summary.py --output "$out/device.csv" "$out"/*/
```

`EmptyFixed` keeps the schedule, interferer and 18 s observation period.
With no readings each processor consumes 18 mJ at idle. The radios
still spend energy on background activity.

`OverlapFixed` extends the sender CPU interval to 250 ms. Sends occur
every 200 ms, so the 40 intervals from 1.0 s through 8.8 s keep the CPU
active until 9.05 s. The resulting 8.05 s of activity costs
18 s × 1 mW + 8.05 s × 19 mW = 170.95 mJ. The ordinary 10 ms
intervals yield 25.6 mJ. The 40 sensor intervals yield 1 mJ in both runs.

[device_summary.py](device_summary.py) matches the first sink delivery
of each sequence number to its send timestamp. It counts repeats
separately. A reading received exactly 250 ms after send is timely.
At 18 s, delivered readings equal timely plus late readings, and
offered readings equal delivered plus outstanding readings. The summary
checks log identities against packet vectors in order. This example
covers a direct path. A gateway that forwards stored readings would
also have to preserve their original identities and timestamps.

The table reports one release run with seed 0. Both ratios include all
energy drawn by the pair during the run, including idle draw. A ratio
with zero qualifying readings is undefined.

| Configuration | Offered | Delivered | Timely | Late | Outstanding | Pair mJ | mJ per delivered | mJ per timely |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Fixed | 40 | 20 | 1 | 19 | 20 | 108.997 | 5.450 | 108.997 |
| Hopping | 40 | 40 | 1 | 39 | 0 | 118.881 | 2.972 | 118.881 |
| Adaptive | 40 | 40 | 40 | 0 | 0 | 123.965 | 3.099 | 3.099 |
| EmptyFixed | 0 | 0 | 0 | 0 | 0 | 48.195 | undefined | undefined |
| OverlapFixed | 40 | 20 | 1 | 19 | 20 | 254.347 | 12.717 | 254.347 |

All five runs had zero duplicate deliveries. Each node's component
sum agreed with its storage integral. A matched radio-only Fixed run
had the same packet send and receive timestamps, sequence order and
exported traffic metrics as Fixed with the additional loads. This
comparison covers only Fixed at seed 0.

## Depletion and recharge illustration (E4)

In [Depletion](lifecycle.ini), a sender starts with 1 J, draws 100 mW
while powered and shuts down at 0.2 J. That leaves 0.8 J to spend, so
the threshold crossing is at 8 s. The INET energy manager checks one
simulation tick later. Both shutdown initiation and completion appear
at 8.000000000001 s in the seed-zero run.

The [network](LifecycleNetwork.ned) uses two INET ad hoc Wi-Fi hosts.
The sender has a SimpleEpEnergyStorage store and SimpleEpEnergyManagement
manager. These synthetic loads isolate the lifecycle behavior. They
exclude battery chemistry and aging.

| Configuration | Observation through 24 s |
| --- | --- |
| `Depletion` | UDP frame 7 starts at 7.997 s. The radio logs an abort during shutdown. INET reports that it cannot withdraw the signal already on air. The receiver gets frame 7 at 8.005704003336 s. The sender starts no further transmissions. |
| `TransmissionControl` | A 10 J store keeps the sender up. Frame 7 finishes normally and reaches the receiver at the same time. |
| `Harvest` | The [generator](../../src/miot/power/DelayedEpEnergyGenerator.cc) starts at 12 s. At 300 mW it replenishes 0.5 J in about 1.667 s. The node restarts at 13.666666666668 s after about 5.667 s unavailable. |
| `RetryPending` | A confirmable CoAP GET to an unanswered port at 7 s leaves a retry pending. Shutdown aborts the exchange. The client issues no new request after restart during this run. |
| `RetryControl` | With 10 J the client remains up and retransmits at 14.118129343144 s. |

In Harvest the generator offers 3.6 J. About 1.767 J spills once the
store reaches capacity. The remaining 1.833 J offsets consumption of
1.833 J, leaving 1 J at 24 s. The [summary](lifecycle_summary.py)
integrates power through the last interval even if the final storage
sample precedes the cutoff. It reports radio-off time separately from
node unavailability, measured from shutdown initiation to restart
completion. All 19 readings produced met the inclusive 250 ms deadline.
This denominator excludes readings never produced during downtime.

Run all [five checks](../../tests/check-energy-lifecycle.py) from the repository
root with a release build. The checker creates the output directory.

```bash
source setenv
out=$(mktemp -d "$MIOT_ROOT/out/lifecycle-XXXXXXXX")
python3 tests/check-energy-lifecycle.py --mode release --out "$out/runs"
python3 examples/energy/lifecycle_summary.py "$out/runs/Harvest"
```

## Measured-current comparison (E5)

The [matched uplink experiment](calibration/README.md) compares one 16-byte
reading on Thread, BLE, LoRaWAN and 6TiSCH using device-specific current
profiles and empty-workload controls. It reports sensor energy, application
latency and sensitivity to the profile, with local peer energy where measured.
