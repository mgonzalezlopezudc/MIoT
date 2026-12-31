# LoRaWAN population scaling

This experiment measures the cost of increasing the device population in
MIoT's existing [LoRaWAN example](../lorawan/). It runs one process at a
time and records elapsed wall time, simulated events, peak resident memory,
and application deliveries. It is a scaling measurement for this workload. Deployment capacity also depends
on traffic overlap, radio losses and protocol behavior.

## Workload

The existing `LoRaNetwork` contains two gateways and one network server.
Each device has a distinct, pre-provisioned address and sends one 12-byte
reading at `1 + 0.1 × device index` seconds. The horizon is `5 + 0.1 × N`
seconds for N devices, leaving 4.1 seconds after the last scheduled reading.
All devices are co-located, both gateways are 100 m away, and the server
sends no application replies. The default DR5 transmission takes 61.696 ms,
so the 100 ms spacing prevents uplink overlap in this configuration. Both
gateways can report each reading; the server removes duplicate copies and
forwards each accepted new reading to the sink. This is a deliberately light,
serialized radio workload.

The sweep increases both population and simulated duration, keeping each
sensor's offered workload fixed at one reading. Thus the results do not
isolate population from horizon, and cannot be compared to a fixed-duration
or fixed-total-workload sweep as though only one factor changed. The radio
medium still has to model the interaction of transmissions with the other
radios, so the events per reading need not remain constant. Initialization,
network construction, result recording, teardown and executable startup are
included in elapsed time; peak RSS is the process high-water mark, including
shared library pages, not an incremental per-device memory measurement.

## Reproduce

Build the release libraries as described in the [build guide](../../README.md#build-on-linux), then from the repository root:

```bash
source setenv
python3 examples/scalability/run.py
```

The runner requires GNU `/usr/bin/time`, executes sizes 10, 100, 500 and
1000 in that order, three repeats each, and overwrites `measurements.csv`.
It uses seed 0 for every repeat: these are timing repeats of the same
workload, not independent random traffic samples. Intermediate scalar files
and logs are written to a temporary directory and removed. Use
`--sizes 10 100 --repeats 2 --output /tmp/miot-scaling.csv` for a smaller
smoke run. All sizes and repeat counts must be positive. The benchmark checks
that each simulation reached its time limit and that the expected scalar
files and fields exist; it records delivery outcomes rather than assuming
them.

Pass `--radio-mode-filter` to enable the radio mode filter and bound
transmission duration at 100 ms. This accommodates the 61.696 ms uplinks in
this workload. Longer frames may fail. Filtering changes the radio signal
and event counts, so treat this as a separate benchmark. The filtered run
writes to `measurements-filtered.csv` unless you specify `--output`.

`events` is the final event number printed by Cmdenv. `gateway_reports` is
the server's count of received gateway copies; `unique_readings` counts
accepted new application readings sent onward by the network server, while
`sink_deliveries` is measured separately at the application sink. The
elapsed and RSS columns are GNU time's `%e` seconds and `%M` KiB. No vector
samples are recorded. Scalar output is still produced and its cost is part
of the measurement.

## Measurement context

The checked-in CSV was measured on 30 December 2026 using the release MIoT
library used for the integrated model at revision `aee98c65d2e54d9d7009753ce54204ae91e863f9`,
OMNeT++ 6.5.0 and INET 4.8.0. The host reported Linux 7.0.0-44-generic,
an Intel Core i7-4790 at 3.60 GHz with eight logical CPUs, and 31 GiB RAM.
The MIoT library SHA-256 was
`58851d9956aa77c6f0c415ea589af0068a4e1096d35c5ddfd13db39407badcdc`.
The INET release library SHA-256 was
`76cbf367743add7235d478be1ed9100823f858a4a85767fa0ca7defb03ca420b`.
The machine was shared and had swap in use. Other workloads were
active and the operating system could move the process between CPUs.
These conditions limit comparisons of wall time across machines. Sizes were run in ascending order, so cache
warming and changes in host load may also bias comparisons. The full CSV
retains each repeat instead of hiding that variation.

## Observations

Every completed repeat delivered all scheduled readings to the sink, with
two gateway reports per reading. Event counts and delivered totals were
identical across repeats. With 10, 100, 500 and 1000 devices, Cmdenv reported
494, 13,904, 269,504 and 1,039,004 events respectively. In this workload,
a tenfold increase from 100 to 1000 devices produced about 75 times as many
events, while the simulated horizon grew from 15 to 105 seconds. This is an
observed scaling pattern over these sizes, not an asymptotic complexity
proof or an attribution to a specific implementation component.

| Devices | Events | Sink deliveries | Median elapsed (s) | Elapsed range (s) | Peak RSS range (MiB) |
| ---: | ---: | ---: | ---: | ---: | ---: |
| 10 | 494 | 10 / 10 | 2.22 | 1.76–3.37 | 122.0–122.2 |
| 100 | 13,904 | 100 / 100 | 3.40 | 2.75–3.72 | 126.6–126.8 |
| 500 | 269,504 | 500 / 500 | 11.98 | 9.12–17.17 | 149.7–150.2 |
| 1,000 | 1,039,004 | 1000 / 1000 | 74.26 | 61.42–82.72 | 177.2–179.9 |

The runtime ranges reflect both the workload and uncontrolled host load.
The observed RSS includes a substantial fixed baseline, so subtracting the
10-device result gives only an approximate incremental process footprint.
