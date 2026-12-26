LoRaWAN in the field
====================

A water meter keeps counting litres even when the utility hears
nothing. A refrigerator can warm up and cool down between two reports.
A bin can be nearly full while the dispatcher still sees the earlier
reading. How can an operator tell what happened?

`Open the field replay <../replay/index.html>`_. Choose a study and
press **Key moment**. Press **Play** there to start at zero. Use the arrows to step between uplinks and
deliveries. Open **Radio and delivery events** to jump to a particular
packet. Each pair uses the same local measurements. Only messages that
cross the simulated network update the desk.

These studies take their reporting patterns from real products and
deployments. The readings, site coordinates, radio conditions and
operating decisions are illustrative. All times are elapsed simulation
time, with run 0 and seed set 0 unless stated otherwise.

Water meters | A quiet connection
----------------------------------

`Compare the two meters <../replay/index.html#water>`_ at 24 h 13 s.
The distant meter reads **47,706 litres** in both runs. Only one
utility desk sees the warning. The nearby meter keeps reporting in
both runs, so a working server alone cannot rule out a coverage gap.

The `OY1310 water meter manual <https://arcobel.com/media/datasheets/Manual%20OY1310.pdf>`_
describes three-hour reporting and a latched leak alarm after sustained
flow. Here each meter adds an hourly volume to a running total and
sends the total every third hour. At the near site several hours have
zero consumption. At the distant site, **24 successive nonzero hourly
increments** set a flag. The final three hours have no consumption,
but the flag remains set. This approximation cannot distinguish
continuous flow from intermittent draws in every hour. A technician
would need to investigate.

.. list-table:: Distant meter over 27 hours and one minute
   :header-rows: 1

   * - Configuration
     - Radio rate
     - Delivered
     - Uplink airtime
     - First warning at desk
   * - FastMeters
     - DR5 (SF7)
     - 0 of 9
     - 0.555264 s
     - None
   * - EdgeMeter
     - DR2 (SF10)
     - 9 of 9
     - 3.336192 s
     - 24 h 12.406 s

The lower data rate uses a larger spreading factor (SF). It takes
longer to send the same bytes, and the model can decode a weaker
signal. Gateway A is 1.6 km away horizontally. Its first distant
report in **EdgeMeter** measures −127.36 dBm. That falls below
the DR5 sensitivity of −123 dBm but above the DR2 threshold of
−132 dBm. Gateway B is 2.9 km away and misses all nine distant
transmissions at either rate. Both gateways hear the nine nearby
reports. In **EdgeMeter** the server therefore receives 27 copies
and forwards 18 distinct readings.

Try moving just the distant meter to 800 m on the x axis in
**FastMeters**. Watch the gateway's ``weak`` count and compare it with
the meter's ``airtime``. Changing a radio rate consumes airtime even
when a packet goes unheard.

Refrigeration | The missing peak
--------------------------------

`Inspect the refrigerator <../replay/index.html#cold>`_ at 11 min.
One desk still shows **3.9 °C**. The other shows **9.8 °C** and a
warm alarm. Both see a routine **4.2 °C** reading just after 20 min.
By then a glance at the latest temperature would miss the excursion.

`eEAT's refrigerator logger <https://eeat-haccp.io/en/haccp-functionalities/connected-temperature-data-logger>`_
uses LoRaWAN and describes a default 20-minute recording interval.
Here both loggers sample air temperature every minute, starting at
1 s, and send a routine reading every 20 minutes. The test trace
represents a cabinet opened during restocking. It is a prescribed
air temperature trace with no model of the food or thermostat.

* **Periodic** delivers three readings in 41 minutes. They all fall
  outside the warm spell.
* **LocalAlarm** also sends a confirmed uplink after three consecutive
  samples above 8 °C. Watch 8.4, 9.2 and 9.8 °C at 481, 541 and 601 s.
  The desk receives the alert at 601.148153 s. The network server
  schedules a radio acknowledgement in the first Class A receive
  window. The device records one acknowledgement.
* The first sample back below the threshold is 7.5 °C at 841 s.
  The desk clears the alert at 841.148153 s. The two extra reports
  increase total device airtime from 339.456 to 565.760 ms.

The sample count and threshold are example settings with no food
safety interpretation. The two-minute wait between the first warm
sample and the alarm dominates the 148 ms delivery delay. A radio
acknowledgement says nothing about whether staff saw the warning.

Waste collection | A morning survey
------------------------------------

`Inspect the collection list <../replay/index.html#bins>`_. Each bin
has a sensor measuring the empty space above the waste. For bin 9,
18 cm of headspace in a 200 cm container gives 91% fill. The desk
marks sites at or above 80% for collection, provided the reading
comes from the latest survey. A grey bin still needs checking.

`Sensoneo's Nicosia deployment <https://www.sensoneo.com/success-stories/fill-level-monitoring-underground-bins-cyprus/>`_
uses 150 ultrasonic sensors over LoRaWAN. This smaller scenario
uses 12 bins and two surveys. An initial round supplies earlier
readings. All sensors sample again at 10,801 s, about three hours
later. The dispatcher has until 11,160 s to prepare a list. The
simulation ends there, before vehicles depart.

.. figure:: survey.png
   :alt: Qtenv shows the fill levels of twelve bins, two gateways and a server with 24 readings, 12 fresh sites and six active sites.
   :width: 100%

   **Staggered** in Qtenv at the end of run 0. The blue numbers above
   the devices show local measurements. The server counts only delivered
   readings. Bin 7 is exactly at the 80% threshold.

**FleetBurst** gives each device a random upload delay of up to
one second. Each 23-byte DR3 transmission occupies 205.824 ms.
In seed 0 each new transmission overlaps another at the same rate
on its channel. Both gateways record 12 overlaps. The desk still
has all 12 old readings and no fresh ones. An empty pickup list
would be misleading.

**Staggered** stretches those delays over five minutes. The values,
sampling times and channel choices stay the same. In seed 0 all
12 fresh readings arrive before the cutoff. The six flagged sites
are **0, 2, 4, 5, 7 and 9**. The bins spend the same total time
transmitting in both runs.

How unusual is the replay?
~~~~~~~~~~~~~~~~~~~~~~~~~~

The one-second burst is a stress case for synchronized reporting.
Seed 0 has the worst possible outcome. Repeating the pair for seed
sets 0 through 19 gives the following results at the cutoff. Each
mean gives equal weight to all 20 runs of that configuration.

.. list-table:: Per-run counts, mean and observed range
   :header-rows: 1

   * - Configuration
     - Fresh sites out of 12
     - Flagged sites out of 6
   * - FleetBurst
     - 2.95 (0–6)
     - 1.55 (0–3)
   * - Staggered
     - 11.70 (10–12)
     - 5.90 (5–6)

Varying the seed changes radio channel draws and upload delays.
The comparison holds the sites, fill levels and propagation model
fixed. The results describe this workload. They cannot predict
a city's collection costs or coverage.

What crosses the network?
-------------------------

The :download:`field applications <../FieldApps.ned>` replace the default
sensor and sink in the :download:`two-gateway network <../../../examples/lorawan/LoRaNetwork.ned>`.
The sensor passes ten application bytes to the Class A MAC. One byte
identifies the site, four carry the measurement time in whole seconds,
four carry the value and one carries the alarm flag. Multibyte fields
use little-endian order. Ports 10, 11 and 12 carry litres, tenths of a
degree Celsius and percent full respectively. This compact format is
specific to the examples.

Each gateway forwards successfully received frames over a separate
UDP/IPv4 link. The server collects copies for 20 ms, spends 5 ms
deciding and delivers a reading once. A device opens receive windows
after its uplink. Only the refrigerator alert asks for confirmation.
The studies start with provisioned sessions and use fixed data rates,
three EU868 uplink channels and a 1% transmit budget per modeled band
on each device. Each gateway has a 1% transmit budget.

The gateway antennas are 20 m high and the devices are at 1 m.
The INET distance-loss model uses exponent 3.25 and 8 dB of system
loss for all links. These are scenario choices. The model omits
building geometry, fading and capture of a stronger frame during
a collision. Integrity markers stand in for cryptography. Canvas
positions are schematic. The :download:`configuration <../omnetpp.ini>`
gives the radio coordinates and sample sequences.

Reproduce the observations
--------------------------

From a built MIoT checkout, run the :download:`six-case check <../verify.py>`.
The printed directory contains a log, scalars, vectors and a CSV export
for each configuration. The replay uses the recorded transmit times
and the sensor and desk vectors, rounded to microseconds. The airtime
display adds up time spent transmitting across the indicated devices.
Two bins transmitting together each contribute their full duration.

.. code-block:: bash

   source setenv
   python3 showcases/lorawan/verify.py --mode release
   cd showcases/lorawan
   miot --release -u Qtenv -c Staggered -r 0

In Qtenv choose **Run in Express Mode** to reach the final survey.
For a packet trace use Cmdenv and look for ``LoRa TX``, ``Forward``,
``Validated`` and ``Site``. To repeat the seed comparison, run the
following in Bash from ``showcases/lorawan`` with the environment active.

.. code-block:: bash

   results=$(mktemp -d)
   for seed in {0..19}; do
       for config in FleetBurst Staggered; do
           dir="$results/$config-$seed"
           mkdir "$dir"
           miot --release -u Cmdenv -c "$config" -r 0 --seed-set="$seed" \
               --result-dir="$dir" > "$dir/run.log" || exit 1
       done
   done
   opp_scavetool export -F CSV-R -f 'type =~ scalar AND module =~ "**.sink" AND name =~ "*Sites"' \
       -o "$results/counts.csv" "$results"/*/*.sca

Group the scalar rows by configuration. Use ``freshSites`` for the
number of current reports and ``actionSites`` for the number flagged.
Check the run count before averaging and keep recorded zeros.
