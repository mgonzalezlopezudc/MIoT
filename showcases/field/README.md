# Four field studies

Open [index.html](index.html) locally. The gallery reads [results.js](results.js)
and the MIoT icons without a web server. Select a study and expand **Run details**
for the simulation ID, seed and stop time. The 32 simulations use fixed inputs.
Each panel groups comparable observations. The studies do not model simultaneous
operation of every technology on one site.

* **Building.** A browser on Ethernet discovers an attached Thread light through
  the border router. Suppressing a reply still yields one Toggle. Expiring the
  registration leaves the controller without a destination. Other panels show
  the cost of changing parents, wake windows and a BLE relay.
* **Farm.** All four links deliver a single 40-byte report at 100 and 1000 m.
  Radio energy is the integral of each recorded device radio mode over the
  first four seconds, using a common illustrative power budget. The LoRaWAN
  run lasts six seconds, so its final two seconds are excluded. Both distances
  produce the same estimates. The models differ in propagation, gateway count,
  bandwidth and initial state. These samples cannot identify a range limit,
  rank device lifetimes or predict deployment coverage.
* **Factory.** Fixed scheduling delivers 20 of 40 reports, with one on time.
  Hopping raises delivery to 40 but only one meets the 250 ms deadline.
  The adaptive schedule delivers all 40 within the deadline in this seed.
  [The 6TiSCH analysis](../../examples/sixtisch/compare.py) matches packet
  sequence numbers to vector timestamps. Separate RPL and Bluetooth Mesh
  experiments record delivery during failures, retransmission and overlap.
* **Telemetry.** The reverse proxy completes 100 repeated reads with either
  cache setting. Caching reduces origin receipts from 100 to one. The MQTT
  and MQTT-SN paths each deliver 100 publications to a subscriber. For
  LwM2M the expiring registration loses one of two commands.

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
