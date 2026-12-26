#!/usr/bin/env bash
# SPDX-License-Identifier: LGPL-3.0-or-later
# Run the paired sensitivity study separately from the fixed gallery traces.
set -eu
: "${MIOT_ROOT:?Source setenv from the MIoT root first}"
mkdir -p "$MIOT_ROOT/out"
results=$(mktemp -d "$MIOT_ROOT/out/ble-study-runs.XXXXXXXX")
echo "Study results in $results"
cd "$MIOT_ROOT/showcases/applications/bleStudy"
for scene in cadence espresso baggage; do
    case "$scene" in
        cadence) restriction='--*.computer.controller.channelMap=6' ;;
        espresso) restriction='--*.machine.controller.channelMap=6' ;;
        baggage) restriction='--**.radio.receiver.sensitivity=-74dBm' ;;
    esac
    for radio in standard limited; do
        for air in clear busy; do
            options=()
            if [[ $radio == limited ]]; then options+=("$restriction"); fi
            if [[ $air == clear ]]; then options+=('--*.noise.sleepInterval=60s'); fi
            jobs=()
            for rate in Slow Fast; do
                path="$results/$scene/$radio/$air/$rate"
                mkdir -p "$path"
                echo "$scene $radio $air $rate"
                "$MIOT_ROOT/bin/miot" --release -u Cmdenv -f "$scene.ini" -c "$rate" \
                    --result-dir="$path" "${options[@]}" >"$path/log" 2>&1 &
                jobs+=("$!")
            done
            for pid in "${jobs[@]}"; do wait "$pid"; done
        done
    done
done
python3 measurements.py "$results"
