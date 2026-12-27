# Radio energy in the 6TiSCH scheduling comparison

This example adds a synthetic electrical load to the sender (node 0) and
sink (node 1) of the [6TiSCH comparison](../sixtisch/comparison.md). Node 2
is an interferer and is outside the energy budget. The traffic, schedules
and 18 s run duration come from the existing comparison configuration.

In five runs per schedule with seeds 0–4, Hopping and Adaptive both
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
