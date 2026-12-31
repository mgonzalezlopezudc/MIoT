# How much loss can a reading tolerate?

At one kilometre, increasing the path loss exponent from 3.5 to 3.6
moves the received power from −120.22 to −123.22 dBm. The second value
falls just below the modeled DR5 sensitivity of −123 dBm. Both
gateways stop reporting that reading, while DR3 and DR0 still deliver
it. At the same time the sensor spends exactly the same energy sending
the DR5 packet, whether anyone receives it or not.

The [27 observations](observations.csv) cover one 16-byte application
reading per run. Each row combines a rate with a distance and loss
exponent. Two co-located gateways can report one packet, and the server
removes duplicates. Of the 27 configurations, 19 deliver the reading
and eight lose it. These are deliberately selected points on either
side of reception thresholds. Their ratio cannot estimate a delivery
probability in a deployment.

| Rate | Sensitivity (dBm) | Airtime (ms) | Transmit energy (mJ) | Delivered delay (ms) | Last passing and first failing exponent at 1 km |
| --- | ---: | ---: | ---: | ---: | --- |
| DR5 | −123 | 66.816 | 15.214 | 101.816 | 3.5 to 3.6 |
| DR3 | −129 | 226.304 | 51.529 | 261.304 | 3.6 to 3.8 |
| DR0 | −137 | 1,646.592 | 374.929 | 1,681.592 | 4.0 to 4.1 |

## Reproduce the comparison

From the repository root, build MIoT and activate its environment.
The script needs Python 3 and the simulator. No extra Python packages
are required.

```bash
source setenv
mkdir -p out
python3 examples/energy/link-budget/study.py --mode release --output out/link-budget.csv
diff -u examples/energy/link-budget/observations.csv out/link-budget.csv
```

The [runner](study.py) uses the [calibration workload](../calibration/lorawan.ini)
with its configured seed. One simulator process runs all 27 cases,
with a separate temporary result directory for each run. The runner checks
completion, run identity, seed and input parameters before writing the CSV.
Full recording remains the default. Pass `--focused-recording` to record only
the scalars and power vector used by the comparison.

The study compares 10, 100 and 1,000 metres in free
space, then varies the exponent at 1,000 metres. Distances and exponents
are sensitivity choices. The simulator uses zero propagation time, so
the delay difference between rates comes from airtime. The sink delay
includes approximately 35 ms of forwarding and server processing after
the radio finishes transmitting.

## What the comparison establishes

For a distance in metres, the independent link budget subtracts the loss
at one metre and ten times the exponent times the base-10 logarithm of
distance from the configured 16 dBm. The reference loss uses 868.1 MHz,
isotropic antennas and the speed of light. This follows the INET 4.8
FreeSpacePathLoss equation with a configurable exponent. The first
reported power agrees to the displayed 0.01 dB precision. Blank receive
fields mean no gateway reported the frame. The threshold comparison
matches all 27 delivery outcomes.

The timing calculation uses the [LoRaWAN example's PHY settings](../../lorawan/README.md#model-boundaries-and-parameters).
The 29-byte radio packet includes the 16-byte reading and protocol
overhead. The calculated symbol duration and count give the same airtime
as the radio scalar. The integration uses the consumer power vector
during transmission only, from TX start up to TX end. Multiplying the
[measured-current profile](../calibration/README.md#current-sources-and-state-mapping)
of 69 mA by 3.3 V and the computed duration gives the same energy to
the precision in the table. The calculation deliberately reuses the
same current across rates, an assumption about the RF module.

This validates the accounting and the deterministic model against its
equations. Independent hardware measurements of propagation, fading,
rate-specific current and real packet loss would be needed to calibrate
a particular installation. No CPU, gateway energy, receive window or
sleep cost is included in the transmit column.

The repeat used OMNeT++ 6.5.0 and INET 4.8.0 on Linux x86-64.
Both release and debug builds reproduced the CSV byte for byte.
Their MIoT library SHA-256 values were
`eea2fcf00abb6b53c7248953694afcaf5cfe49c432c8d01724a65c066f6f053e`
and `f3e35d783bf96d36e1e387ec5ec2bfb8560f9a630269aaea7fb2858d05f0311b`,
respectively. This run preceded the final CoAP registration change.
