# Field study research campaigns

The [field studies gallery](../index.html) shows individual network mechanisms in
action. These campaigns extend five of those experiments by varying one control at
a time or crossing two controls. The 168 release simulations use the same MIoT
examples as the gallery. The modeled application workload and environment stay
fixed within each comparison unless their variation is part of the design.

| Study | Question | Run data |
| --- | --- | --- |
| Smart home | Can a controller discover the light before registration expires, and can it finish the command sequence after losing a response? | [Home CSV](data/home.csv) |
| Agriculture | How much airtime and device radio energy does SCHC save as the LoRaWAN data rate changes? | [Agriculture CSV](data/agriculture.csv) |
| Smart city | Where does each configured uplink stop delivering the report as separation increases? | [City CSV](data/city.csv) |
| Industry | How do channel hopping and adaptive scheduling change the fraction of reports delivered on time as interference and offered load change? | [Run CSV](data/industry.csv), [packet CSV](data/industry-packets.csv), [uncertainty CSV](data/industry-uncertainty.csv) |
| Connected building | How do polling interval and cache freshness affect the number of reads that reach the origin? | [Building CSV](data/building.csv) |

## Smart home · discovery and retry

The browser discovered the light with 3 and 60 s leases in this setup. Both
actions completed when retries were enabled, even after losing the first
response. That loss caused one retry and one duplicate request, while the
light applied Toggle once. With the retry budget set to zero, the controller
timed out and completed neither action, although the light was already on.

A wired controller browses at 7 s for a Thread light that starts registration
at 5 s. After discovery it issues Toggle followed by Read, using the same two
actions at every setting. The sweep crosses four registration leases
(1, 2, 3 and 60 s) with normal transmission or deliberate suppression of the
first light response. The configured retry budget for the sweep is two, with one
additional 60 s lease run that suppresses the response and sets the budget to zero.
This additional control distinguishes a physical state change at the light from
the controller's knowledge of the outcome. [Thread border configuration](../../../examples/thread/border.ini)

The lease starts when the registrar receives the registration, and the model
holds a multicast DNS response for a random 20–120 ms. Lease lengths near this
timing boundary are illustrative sensitivity points. Each setting uses seed 0,
so this experiment does not estimate the probability of discovering a light
with a lease close to expiry. The CSV records browser discoveries, controller
completions, retries and timeouts, together with the light's applied Toggle
count, duplicate requests and final value. The `actions` column gives the
configured script length even when the controller has no destination and
sends no command.

## Agriculture · encoding and data rate

SCHC cut the IPv6/UDP uplink's airtime by 53–56% across the three data rates.
Measured device radio energy fell from 847.631 to 409.688 mJ at DR0, from
218.704 to 109.218 mJ at DR2, and from 44.391 to 24.623 mJ at DR5. At each rate
the native and compressed frames used the same airtime: the two extra bytes
in the compressed residue fit into the same group of transmitted symbols.

One device sends the same three reading bytes through two gateways, each 100 m
away, with no server downlink. Native LoRaWAN sends the three bytes. The
uncompressed IPv6/UDP case sends the complete 51-byte datagram, and SCHC sends a
five-byte residue using a preinstalled rule that reconstructs that same
datagram. Each encoding runs at DR0, DR2 and DR5 in seed 0 over eight seconds.
The three rates are model settings selected to sample the effect of LoRa symbol
duration, without changing gateway distance or report contents.

The CSV records the uplink frame length and the difference between the radio
transmission's end and start timestamps. The receiving application verifies
the reconstructed bytes in the IPv6/UDP cases. Radio energy uses the
[LoRaWAN power profile](../../../examples/energy/README.md#sourced-radio-profiles-e2)
and includes both post-uplink receive windows. The
[environmental experiment](../../lorawan/environment/README.md) describes the
input frame, the shared compression rule and the energy profile assumptions.
The run covers one delivered reading on a clear link, so its energy figures
exclude the cost of commissioning SCHC rules, recovering from losses and
running the rest of the device.

## Smart city · distance within each access model

NB-IoT, LTE-M and HaLow delivered at 3 km and at the two shorter distances.
All three missed delivery at 10 km and at the two farther distances. The
LoRaWAN example delivered at all six sampled distances under its own
propagation and receiver assumptions. These observations describe the
configured models.

Each model offers one 40-byte report at 1 s and records application delivery
through 6 s. The sweep uses 100 m, 1 km, 3 km, 10 km, 30 km and 100 km,
with seed 0 for LoRaWAN and seed 1 for the other three configurations.
NB-IoT, LTE-M and HaLow use the [scheduled-access examples](../../../examples/access/omnetpp.ini).
LoRaWAN uses the [two-gateway example](../../../examples/lorawan/omnetpp.ini) with
both gateways at the same distance and server replies disabled. An observed
transition can bound where delivery changes among the sampled distances for a
particular run configuration.

The CSV also integrates device radio modes over the first four seconds with
the gallery's illustrative power budget. Off, sleep, receive, transmit,
transceiver and switching use 0, 0.01, 20, 50, 70 and 20 mW, respectively. This
captures mode occupancy even when the report fails, so a lower value can occur
without delivering useful data. Distance is a controlled parameter within a
technology. Gateway count, radio parameters, channel settings and the access
procedures differ across technologies. The examples lack an empirical urban
propagation model or load trace, and the sweep gives neither field coverage nor
battery life.

## Industry · scheduling under interference and traffic

At the 200 ms offer interval with multicast traffic, Hopping eventually
delivered all readings in every run. Only 2.5% reached the sink by 250 ms.
Adaptive delivered all readings by the deadline at this rate. When the sensor
offered twice as often, Adaptive still delivered every reading within 1 s,
while 75% met the original deadline.

| Offer interval | Multicast application | Fixed by 250 ms | Hopping by 250 ms | Adaptive by 250 ms |
| ---: | --- | ---: | ---: | ---: |
| 200 ms | Disabled | 100% | 100% | 100% |
| 100 ms | Enabled | 0.875% | 2.5% | 75% |
| 200 ms | Enabled | 1.75% | 2.5% | 100% |
| 400 ms | Enabled | 14.5% | 79% | 100% |

The table gives seed means. At the reference 200 ms cadence with multicast
traffic, Fixed delivered 58.5% of all offered readings by the run's stop time
(95% interval 54.0–63.0%). At 400 ms with multicast traffic, Adaptive gained
21.0 percentage points of timely delivery over Hopping (paired 95% interval
17.7–24.3 points).

The [6TiSCH comparison](../../../examples/sixtisch/comparison.ini) sends
16-byte readings between a sensor and sink. Fixed uses one shared cell on
channel 11, Hopping keeps the shared cell and changes its frequency as the
schedule advances, and Adaptive also enables autonomous and negotiated cells.
A third node offers multicast frames on channel 11 every 340 ms in the loaded
cases. The control disables that multicast application while retaining the
third node and geometry. At the gallery workload the sensor offers a reading
every 200 ms. Two loaded sensitivity cases double or halve the rate, offering
a reading every 100 or 400 ms. Readers can distinguish the effects of adding
multicast load at 200 ms from those of changing offered load in its presence.

The main outcome is the fraction of **all offers** arriving by 250 ms, the
gallery's illustrative deadline. A 500 ms or 1 s deadline reclassifies the same
packet observations. Readings still missing at the 18 s stop time count as
undelivered and have an empty `delay_ms` in the packet CSV. The
[comparison helper](../../../examples/sixtisch/compare.py) matches application
sequence numbers and times. The packet CSV uses zero-based sequence numbers
from the offered stream and joins to the run CSV on `case`.

The independent unit is a simulation seed. Each schedule and load condition
uses the preselected ten seed sets 0–9. Ten replicates give a first estimate of
seed variation for the 250 ms outcome while keeping the campaign small enough
to rerun locally. A gain of 10 percentage points, four extra timely reports per
40 offers at the reference load, is an illustrative threshold of practical
interest rather than a pass criterion. Each schedule's summary averages the
per-seed fractions. Schedule contrasts subtract the two percentages within the
same seed before computing their mean and uncertainty. This matches run
settings by seed without assuming that schedules consume random draws in the
same order.

The uncertainty CSV reports the mean, sample standard deviation, observed
minimum and maximum, and a two-sided Student *t* interval
(`mean ± 2.262157 × SD / √10`) when sample variance is positive. For schedule
levels, the numbers are on a 0–100 percent scale. Differences between schedules
use percentage points. Empty intervals mean there was no variation in the
ten observed values. The intervals are approximate, unadjusted for multiple
comparisons, and can extend outside an outcome's feasible range. The fixed
topology, simulated clock and synthetic competing traffic limit inference to
this workload. Results at secondary deadlines and other load levels are
exploratory.

## Connected building · polling and cache freshness

The client completed all 20 requests in every run. The cache reduced origin
receipts from 20 to one at a 1 s poll interval and from 20 to five at 20 s.
At 75 s, all 20 polls reached the origin with either cache setting.

One client sends 20 GET requests for the same stable resource through a reverse
proxy. It polls every 1, 20 or 75 s with caching enabled or disabled, using
seed 0 in all six runs. The 1 s interval keeps the entire workload inside the
origin's 60 s freshness lifetime. The 20 s interval crosses that lifetime
multiple times, and at 75 s a response is already stale by the next poll.
The [resource description](../../../examples/coap/resources.xml) sets the
freshness lifetime, and the [proxy example](../../../examples/coap/omnetpp.ini)
sets the topology.

The CSV counts client requests, completed exchanges and requests received by
the origin. The stop time leaves nine seconds after the last scheduled poll at
every cadence. When a cached response expires, the proxy can revalidate it
with the origin, which still counts as origin work even if the body can be
reused. The comparison uses one URI and no concurrent writers or competing
clients, so it characterizes cache reuse under repeated polling.

## Reproduce the data

From the MIoT checkout, build with OMNeT++ 6.5.0 and INET 4.8.0. Use a fresh
output directory so each manifest describes exactly the results alongside it.

```bash
source setenv
make MODE=release
python3 showcases/field/campaign/run_campaign.py --output out/field-campaign-results
```

The runner defaults to two concurrent simulations. Use `--jobs 1` for serial
runs or `--study industry` to recreate a single study. It uses
[the gallery runner](../run.py) for simulations and its endpoint extraction
for four studies. Agriculture uses the environmental example's energy
integration and verifies the logged encoding, sink delivery and exact
transmission timestamps. Unparseable or unsuccessful runs stop publication of
the CSV set. The runner keeps their raw output under `out/` for investigation
and clears successfully extracted raw logs and vectors as it goes.

The [input manifest](data/inputs.json) records the MIoT Git base revision and
release-library SHA-256, with the example identifiers, configurations, run
numbers and command-line overrides for every run. Each row in the study CSVs
names its seed, simulator run ID and observation length. Run IDs include
wall-clock and process information, so their text changes when reproducing the
campaign. Blank delay values denote missing arrivals. Blank uncertainty bounds
denote a constant sample.
