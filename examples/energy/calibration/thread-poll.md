# Empty Thread poll charge on an nRF52840 profile

On channel 11, MIoT estimated **13.95 µC of charge above the sleep floor per empty poll**, averaged across ten simulated one-minute windows. Nordic reported **17.63 µC** for its sleepy nRF52840 DK, leaving **3.68 µC per poll, or 21%**, outside the modeled budget. The simulation matched the one-second polling interval and used published current values for this device, while the hardware measurement also captured activity around the radio exchange. The available hardware data support a comparison of totals. Assigning the remainder to individual hardware phases requires current samples synchronized with a packet trace.

## Hardware and simulation setup

Nordic used an nRF52840 DK v2.0.2 sleepy end device running the low-power OpenThread CLI sample from nRF Connect SDK v2.4.1. A Power Profiler Kit II supplied the device at 3.0 V and sampled its current at 100 kSa/s for 60 s after attachment and a setup ping. The child used channel 11, transmitted at 0 dBm, polled every second, and had child supervision disabled. There was no application data queued for the polls. Across ten hardware runs Nordic reported 17.63 µC per poll, 2.65 µA asleep and 1216.10 µC over one minute. The article provides an example current screenshot with preparatory activity and a receive phase, and publishes averaged totals. It supplies neither the numerical current samples aligned with packets nor the individual measurements needed to estimate run-to-run uncertainty. [Nordic's setup, SED waveform and results](https://devzone.nordicsemi.com/nordic/nordic-blog/b/blog/posts/analyzing-power-consumption-in-thread-sleepy-end-devices).

The simulation uses the [Thread `Empty` configuration](thread.ini) and measures the child only. It retains the profile's 3 V, one-second poll period and 2.65 µA off-state draw. The sleep current is an input taken from the benchmark. The active currents are typical values from Nordic's product specification for 250 kb/s IEEE 802.15.4 with the high-frequency crystal oscillator and DC/DC regulator enabled. The receive current is 6.53 mA and the transmit current at 0 dBm is 6.40 mA. The comparison overrides the scenario's channel 15 with channel 11 at both nodes. The PHY initializes the transmit, unicast and broadcast powers to 0 dBm and sets the packet's transmit power via `SignalPowerReq`. The radio's separate NED power value bounds the medium cache. [nRF52840 product specification v1.9, §5.2.1.5, `IRADIO_RX2` and `IRADIO_TX5`](https://docs-be.nordicsemi.com/bundle/nRF52840_PS_v1.9/raw/resource/enus/nRF52840_PS_v1.9.pdf#page=77), [MIoT PHY service](../../../src/miot/physicallayer/wireless/ieee802154/Ieee802154PhyService.cc), [radio definition](../../../src/miot/physicallayer/wireless/ieee802154/packetlevel/Ieee802154StandardRadio.ned).

Each 63 s simulation postpones application traffic and uses a 180 s child timeout to place the next maintenance exchange beyond the measurement. In preliminary 63 s seed-0 runs on channels 11 and 15 that retained the stock 12 s child timeout, postponed UDP traffic and disabled the probe, the child sent a Child Update at 7.77 s and started its last poll at 12.86 s. The measurement starts with the second poll and ends just before the 62nd, giving 60 complete cycles after attachment and the initial Child Update. All 62 polls in each extended run completed with `NO_DATA`, and no UDP readings were offered or delivered. The seed-0 measurement window was `[2.863920006672, 62.863920006672)` s. [Child maintenance and poll implementation](../../../src/miot/routing/thread/ThreadAttachment.cc).

## Where the charge goes

For each state, multiply its duration by the current and sum over a complete one-second cycle. To compare activity above the sleep floor, subtract 2.65 µA from each state's current before multiplying. For example, transmitting for 0.576 ms at 6.40 mA contributes `(6.40 − 0.00265) × 0.576 = 3.685 µC` above the floor. The integrated consumer power and ideal storage load agree interval by interval, so the two traces measure the same charge.

| Child radio state | Mean time per second (ms), seed 0 | Profile current (mA) | Excess charge per cycle (µC) |
| --- | ---: | ---: | ---: |
| Off, including PHY transition intervals | 997.941327 | 0.00265 | 0.000000 |
| RX idle, including backoff and clear-channel assessment | 1.130673 | 6.53 | 7.380301 |
| Receiving the parent's MAC acknowledgment | 0.352000 | 6.53 | 2.297627 |
| Transmitting the MAC Data Request | 0.576000 | 6.40 | 3.684874 |
| **Total** | **1000** | | **13.362801** |

The radio reported zero time in sleep, switching, RX busy and TX idle during these windows. In seed 0, the request and acknowledgment airtimes stayed fixed. The receiver stayed on during the MAC's random backoff, so idle RX time drove the charge variation. Each extra 320 µs backoff slot added 2.089 µC at the configured receive current. The seed-0 cycles ranged from 6.82 to 21.44 µC, while the ten seed means ranged from 12.91 to 15.03 µC and had a sample standard deviation of 0.57 µC. The range describes the simulator's access timing under this two-node workload. [Unslotted access implementation](../../../src/miot/linklayer/ieee802154/Ieee802154UnslottedAccess.cc).

| Comparison | Complete cycles per run | Excess charge (µC/poll) | Total charge (µC/min) |
| --- | ---: | ---: | ---: |
| Stock channel 15, seed 0, release | 3 | 11.692 | 860.51 (scaled from 3 s) |
| Extended channel 15, seed 0, release | 60 | 13.363 | 960.77 |
| Extended channel 11, seed 0, release and debug | 60 | 13.363 | 960.77 |
| Extended channel 11, seeds 0–9, release mean | 60 | 13.951 | 996.07 |
| Nordic nRF52840 DK, ten hardware runs | About 60 | 17.630 | 1216.10 |

The short run sampled only three backoffs, with mean RX idle time of 0.875 ms per poll. Extending the window at channel 15 increased the mean RX idle time to 1.131 ms and reproduced the channel-11 result at seed 0. With ten seed means, the model's total is **220.03 µC/min below** the hardware report, a difference of 18.1%. Multiplying Nordic's separately reported sleep and poll summaries gives `2.65 × 60 + 17.63 × 60 = 1216.80 µC`, within 0.70 µC of its reported minute total. The comparison uses the minute total as published and does not infer a finer integration rule from the rounded summaries.

## Sensitivity and interpretation

The seed-0 deficit of 4.27 µC is equivalent to another 0.654 ms at 6.53 mA in place of the sleep floor. At the ten-seed mean the equivalent duration is 0.564 ms. This conversion gives the scale of the deficit. It cannot identify where the hardware spends that charge.

The simulation traces show three 192 µs intervals per poll charged at the off-state current, covering activation into RX, transition into TX and return to RX for the acknowledgment. Applying 6.53 mA to those same intervals would add 3.76 µC at unchanged timings and take seed 0 to 17.12 µC per poll. Charging only one such interval would give 14.62 µC. A separate sensitivity calculation that varies all existing active-state currents together by ±25% gives 10.02–16.70 µC. These arithmetic cases illustrate possible effects of state-current assignment. They supply no evidence that the hardware drew those currents for those intervals. Nordic's published waveform description includes request preparation and processing, while the MIoT meter follows radio states and models no separate firmware, oscillator, or board power budget. Hardware backoff and turnaround behavior, frame format and the waveform integration boundaries could also contribute. Matching voltage, channel, transmit power and poll interval leaves those contributions unresolved. [Nordic's description of the SED waveform](https://devzone.nordicsemi.com/nordic/nordic-blog/b/blog/posts/analyzing-power-consumption-in-thread-sleepy-end-devices).

## Reproduce the comparison

The runs used MIoT `9c6a5c5d`, OMNeT++ 6.5.0 build `261029-ccd51e11a4` and INET 4.8.0 at `d32fbda99f` with OSG enabled. The launcher loaded `libINET.so` and `libMIoT.so` from the two checkouts' `src` directories, and the `_dbg` equivalents for debug. All runs used configuration `Empty`, repetition 0 and zero simulator warmup. The measurement window is selected from recorded poll times.

From the repository root with the release and debug builds available, run the launcher and keep the resolved configurations alongside the output.

```bash
source setenv
mkdir -p out
trial=$(mktemp -d "$MIOT_ROOT/out/thread-poll.XXXXXX")
cd examples/energy

run_poll() {
    local mode=$1 channel=$2 seed=$3 stop=$4 name=$5
    local target="$trial/$name"
    mkdir "$target" || return
    local args=(-u Cmdenv -f calibration/thread.ini -c Empty -r 0
        "--result-dir=$target")
    if [[ $stop == 63 ]]; then
        args+=(--sim-time-limit=63s "--seed-set=$seed"
            "--*.node[*].wlan[0].phy.channelNumber=$channel"
            '--*.node[0].app[0].childTimeout=180s'
            '--*.node[0].app[1].startTime=80s')
    fi
    miot "--$mode" "${args[@]}" -q runconfig >"$target/runconfig" 2>&1 &&
        miot "--$mode" "${args[@]}" >"$target/log" 2>&1
}

(
    set -e
    for seed in {0..9}; do run_poll release 11 "$seed" 63 "seed-$seed"; done
    run_poll release 15 0 63 channel15
    run_poll debug 11 0 63 debug
    run_poll release 15 0 6 stock
)
```

After all runs succeed, use Python without optimization in the same shell to integrate the recorded state and power traces with the existing calibration analyzer. It checks scalar and vector run identity, normal completion and interval-by-interval agreement between the state mapping, consumer and storage. Poll IDs tie each request to the empty completion in the log.

```bash
python3 - "$trial" <<'PY'
import re
import sys
from decimal import Decimal
from pathlib import Path
from statistics import mean, stdev

import calibration_summary as review

root = Path(sys.argv[1])
network, sensor, _ = review.NODES['thread']
node = f'{network.rsplit(".", 1)[-1]}.{sensor}'
app = node + '.app[0]'
watts = review.powers('thread')
voltage = review.PROFILES['thread'][0]
seed_means = []
for case in [*(f'seed-{seed}' for seed in range(10)), 'channel15', 'debug', 'stock']:
    short = case == 'stock'
    review.STOP = Decimal(6 if short else 63)
    records, attrs, log = review.read_run(root / case)
    expected_seed = case.removeprefix('seed-') if case.startswith('seed-') else '0'
    assert tuple(attrs[key] for key in ('network', 'configname', 'runnumber', 'seedset')) == (
        network, 'Empty', '0', expected_seed)
    traffic, _ = review.traffic(records, log, 'thread', network.rsplit('.', 1)[-1])
    assert traffic['offered'] == traffic['delivered'] == 0
    polls = records[app, 'threadPoll:vector']
    confirmations = re.findall(
        rf'^\[INFO\] event=\d+ time=([\d.]+) module={re.escape(app)} Thread poll (\d+) result=25$',
        log, re.M)
    assert len(polls) == len(confirmations) == (5 if short else 62)
    assert all(request == int(confirmed) and 0 < Decimal(time) - start < 1
               for (start, request), (time, confirmed) in zip(polls, confirmations))
    segments = list(review.meter(records, node, node + '.wlan[0].radio', watts))
    windows = [(start, end) for (start, _), (end, _) in zip(polls[1:], polls[2:])]
    assert all(end - start == 1 for start, end in windows)
    durations = [review.duration(segments, start, end) for start, end in windows]
    charges = [(review.joules(row, watts) - watts['sleep']) * 1e6 / voltage
               for row in durations]
    average = mean(charges)
    print(case, len(windows), windows[0][0], windows[-1][1],
          f'{average:.6f} uC per poll above sleep', f'{(average + 2.65) * 60:.2f} uC/min')
    if case.startswith('seed-'):
        seed_means.append(average)
    if case == 'seed-0':
        print(f'  Per-cycle charge range {min(charges):.6f} to {max(charges):.6f} uC')
        for state in watts:
            seconds = mean(row[state] for row in durations)
            excess = float(seconds) * (watts[state] - watts['sleep']) * 1e6 / voltage
            print(f'  {state:<10} {seconds * 1000:10.6f} ms  {excess:.6f} uC excess')
print(f'Across seeds mean {mean(seed_means):.6f} uC, SD {stdev(seed_means):.6f} uC')
PY
```
