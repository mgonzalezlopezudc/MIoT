# Five field studies

Open [index.html](index.html) locally. The gallery reads [results.js](results.js)
and the MIoT icons without a web server. Select a study and expand **Run details**
for the simulation ID, seed and stop time. The 47 runs include five seeds for each industrial schedule.
Each panel groups comparable observations. The studies do not model simultaneous
operation of every technology on one site.

* **[Smart home](index.html#home).** A browser on Ethernet discovers an attached Thread light through
  the border router. Suppressing a reply still yields one Toggle. Expiring the
  registration leaves the controller without a destination. Other panels show
  the cost of changing parents, wake windows and a BLE relay.
* **[Agriculture](index.html#farm).** At DR0, a three-byte reading in an
  IPv6/UDP datagram occupies 2,793.472 ms of airtime. SCHC reduces this to
  1,318.912 ms. The two bytes it adds relative to a native report fit the
  same symbol group. The [experiment](../lorawan/environment/) measures
  eight seconds of device radio energy, excluding the CPU and gateways.
* **[Smart city](index.html#city).** All four links deliver a single 40-byte report at 100 and 1000 m.
  Radio energy is the integral of each recorded device radio mode over the
  first four seconds, using a common illustrative power budget. The LoRaWAN
  run lasts six seconds, so its final two seconds are excluded. Both distances
  produce the same estimates. The models differ in propagation, gateway count,
  bandwidth and initial state. These samples cannot identify a range limit,
  rank device lifetimes or predict deployment coverage.
* **[Industry](index.html#factory).** Each schedule offers 40 readings per
  seed. Fixed scheduling delivers 20, 25, 24, 23 and 27 for seeds 0 through
  4, respectively. Exactly one reading per seed arrives on time.
  Hopping raises delivery to 40 but only one meets the 250 ms deadline.
  The adaptive schedule delivers all 40 within the deadline in every run.
  Select a seed to see how individual runs differ from the pooled counts.
  Moving the deadline reclassifies the same recorded arrivals without
  rerunning the simulation. Missing readings stay missing at every deadline.
  [The 6TiSCH analysis](../../examples/sixtisch/compare.py) matches packet
  sequence numbers to vector timestamps. Separate RPL and Bluetooth Mesh
  experiments record delivery during failures, retransmission and overlap.
* **[Connected building](index.html#building).** The reverse proxy completes 100 repeated reads with either
  cache setting. Caching reduces origin receipts from 100 to one. The MQTT
  and MQTT-SN paths each deliver 100 publications to a subscriber. For
  LwM2M the expiring registration loses one of two commands.

## Explore the sensitivity studies

Each panel ends with a separate [research campaign](campaign/README.md).
The 168 additional runs vary registration lifetime, data rate, distance,
industrial workload and polling interval. The CSV downloads keep the
run identifiers. The industrial packet table retains missing readings,
and the uncertainty table compares matched seeds. The interactive
deadline slider above still uses the original five-seed experiment.

## Reading the evidence

Each Qtenv clip shows an excerpt of a separate release run. The event log
and simulated clock give the timing. Playback speed varies with the number
of events. For the home, farm, city, factory and building respectively,
open run 0 of `BorderMatterRetry`, `EnvironmentalSchc`, `NbRadio`,
`Adaptive` or MQTT `General` with the corresponding options in
[run.py](run.py). The city clip uses 100 m and the MQTT clip uses 100
publications. The charts use completed Cmdenv runs. The clips use a reduced
zoom to show the full network. Use the event log to identify each sender,
since labels can overlap and brief exchanges may pass between frames.

The industrial comparison matches each received sequence number to its
offer time. A delay of exactly 250 ms counts as on time. A missing reading
has no observed arrival by the 18 s limit. The pooled bars count 200 offers
per schedule, with five independent simulation seeds as the replication
units. The fixed workload and interference pattern limit generalization
to other traffic or radio conditions. The other studies describe individual
configurations. They do not estimate population means or deployment reliability.

## Reproduce the measurements

Build OMNeT++ 6.5.0 and INET 4.8.0, then run from the MIoT root.

```bash
source setenv
make MODE=release
python3 showcases/field/run.py
bash showcases/field/capture.sh
```

The Python runner creates a fresh directory under `out/` and prints each
numbered workload. It checks the run ID against the scalar file and extracts
the configured endpoint measurements. It replaces `results.js` after the
last run. Use the same checkout for the viewer and runner. The optional
capture script requires TShark and writes fifteen independent CoAP captures,
logs and decoded tables under `out/dissect.*`. It enables computed checksums
for serialization. A client interface may see forwarded packets while the
switch learns its forwarding table. Filter by source and destination when
counting exchanges. See the [evidence table](../../doc/project/evidence/field-studies.md)
for interpretation and scope.
