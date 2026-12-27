Waste collection | Which bins need a pickup?
============================================

Bin 9 was **76% full** at the first check. Three hours later the
sensor measures **91%**, above the collection threshold. A dispatcher
can use that new value only if the radio update arrives before the
list is due. Simultaneous surveys make the readings current, but they
can also concentrate transmissions in the same short interval.

`Compare the collection lists <../replay/index.html#bins>`_. The
desk flags a bin at or above 80% only if it has a reading from the
latest survey. A grey bin still needs checking. To calculate the
fill level, the sensor measures the empty space above the waste.
For bin 9 the gap has shrunk from 48 to 18 cm in a 200 cm container.
That leaves 182 cm occupied, or 91%.

A shared sampling time
----------------------

`Sensoneo's Nicosia deployment <https://www.sensoneo.com/success-stories/fill-level-monitoring-underground-bins-cyprus/>`_
uses 150 ultrasonic sensors over LoRaWAN. This smaller scenario
uses 12 bins and two surveys. An initial round supplies earlier
readings. All sensors sample again at 10,801 s, about three hours
later. The dispatcher has until 11,160 s to prepare a list. The
simulation ends there, before vehicles depart.

Both runs sample at exactly the same times. **FleetBurst** gives
each device a random upload delay of up to one second.
**Staggered** allows up to five minutes. Each 23-byte update occupies
205.824 ms on air in either run. With twelve devices choosing starts
within one second, overlapping transmissions are plausible. Spreading
those starts over five minutes creates more separation, while using
part of the time available before the dispatch deadline.

When six milliseconds matter
----------------------------

.. figure:: collision.svg
   :alt: Uplinks from bins 8 and 9 overlap for 5.915 ms. The detail enlarges the small overlap at the join between two 205.824 ms transmissions.
   :width: 100%

   Subtract the start time of bin 9 from the end time of bin 8.
   The overlap occupies less than 3% of either transmission.

Run **FleetBurst** to 10802.1 s in Fast mode. Look at **Sender
Event#** in the network packet inspector. The filter keeps the
gateway paths for these two uplinks and any reports sent in seconds
10,801 and 10,802 up to the stop time.

.. figure:: ../replay/packets/fleetburst-pair.png
   :alt: Bin 8 sends at event 650 and bin 9 at event 755. No gateway report follows in the displayed interval.
   :width: 100%

   Event #650 starts at 10801.423655 s. Event #755 starts just
   199.909 ms later. The table shows two distinct uplinks, each
   with six gateway paths. To find out why no report follows,
   check the frequency and reception results.

.. figure:: fleetburst-action.png
   :alt: Both transmissions use 868300000 Hz at DR3. Four gateway reception attempts end with success zero.
   :width: 100%

   **Log** shows both transmissions on 868.3 MHz at DR3. The four
   ``success=0`` lines are the two failed receptions at each of two
   gateways. The earlier pair ends near 10801.62948 s and the
   later pair near 10801.82939 s.

The two frames use the same frequency and data rate. In this model,
above-threshold frames with that overlap both fail, even if one signal
is stronger. In seed 0 each new transmission overlaps another on its
channel. Each gateway records 12 overlaps. No fresh update reaches the
desk, which retains all 12 old readings. The packet paths show attempts
to receive the signals, while the reception results establish failure.

Separate the uploads
--------------------

In **Staggered**, bin 8 starts at 10928.096439 s. Bin 9 uses the
same channel almost a minute later. Run to 10988.4 s and compare
the last two rows with the burst.

.. figure:: ../replay/packets/staggered-pair.png
   :alt: Bin 9 sends one uplink at event 930. Gateways A and B forward reports to the server at events 953 and 958.
   :width: 100%

   Event #930 sends the update. The filter keeps hops involving a
   gateway. Events #953 and #958 carry two copies of that update
   over separate links.

.. figure:: staggered-action.png
   :alt: Two forwarders record different received powers for the same frame and the desk receives one 91 percent report.
   :width: 100%

   Compare the two ``wire`` fields. The radio bytes match even though
   the received powers differ. The single ``Site 9`` entry gives the
   original sample time, 10801 s, and delivery at 10988.309935 s.

Subtract the sample time from delivery to find the age of the
reading. It is already **187.310 s old**, mostly because of the
planned delay before transmission. The dispatcher still has about
172 s before the cutoff. Spreading uploads gives this reading a clearer
channel while consuming part of the decision window.

.. figure:: survey.png
   :alt: Qtenv shows the fill levels of twelve bins, two gateways and a server with 24 readings, 12 fresh sites and six active sites.
   :width: 100%

   **Staggered** in Qtenv at the end of run 0. The blue numbers above
   the devices show local measurements. The server counts only delivered
   readings. Bin 7 is exactly at the 80% threshold.

All 12 updates arrive before the cutoff in this run. The six
flagged sites are **0, 2, 4, 5, 7 and 9**. The desk has enough
information to prepare a list. The model stops before routing
or collection.

How unusual is the replay?
--------------------------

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

Varying the seed changes radio channel draws and upload delays. The
comparison holds sites, fill levels and propagation fixed. The mean
fresh-site count rises from 2.95 to 11.70 under the longer spread in
these runs. The observed ranges show that individual outcomes vary.
These results describe the modeled workload and do not predict a
city's collection costs or coverage.

Repeat the comparison
---------------------

With the MIoT environment active, run the following in Bash from
``showcases/lorawan``.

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
