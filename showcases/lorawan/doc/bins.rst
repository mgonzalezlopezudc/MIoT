Waste collection | Which bins need a pickup?
============================================

Bin 9 was **76% full** at the first check. Three hours later the
sensor measures **91%**. The truck leaves soon. Can the dispatcher
trust the number on the screen?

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
**Staggered** allows up to five minutes. Each device spends
205.824 ms transmitting its 23-byte update in either run.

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

In this model two above-threshold frames that overlap at the same
frequency and data rate both fail. The receiver cannot recover a
stronger signal by capture. In seed 0 each new transmission overlaps
another on its channel. Each gateway records 12 overlaps. The desk
retains all 12 old readings and has no fresh ones.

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

The reading is already **187.310 s old** when it arrives. Most of
that time was the planned delay before transmission. The dispatcher
still has about 172 s before the cutoff. A longer spread can reduce
collisions while leaving less time to act.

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

Varying the seed changes radio channel draws and upload delays.
The comparison holds the sites, fill levels and propagation model
fixed. The results describe this workload. They cannot predict
a city's collection costs or coverage.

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
