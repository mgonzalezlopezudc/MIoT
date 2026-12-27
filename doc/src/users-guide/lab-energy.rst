How much energy buys a timely reading?
======================================

:doc:`Energy and time <ch-constraints>` · :doc:`6TiSCH scheduling <lab-sixtisch>` · :doc:`Lab setup </README>`

The greenhouse controller discards readings older than 250 ms. You can
give the sensor extra slots, but its partner must wake up to receive in
them. Would you expect the two radios to use more energy? Would you
expect each useful reading to cost more?

Keep the traffic fixed
----------------------

Use the three-node :doc:`interference experiment <lab-sixtisch>`.
Node 0 sends a 16-byte reading to node 1 every 200 ms, starting at 1 s
and ending at 8.8 s. The simulation runs to 18 s, giving queued readings
time to arrive. Node 2 sends interfering traffic on channel 11 every
340 ms. Include the two communicating radios in the energy budget.
Leave the interferer out.

* **Fixed** uses a shared opportunity on one channel.
* **Hopping** keeps the shared schedule and changes channels.
* **Adaptive** also negotiates dedicated cells. Its short observation
  window makes it react quickly in this particular workload.

For each reading, measure from the application send to the first
delivery at the sink. Count it if the delay is **at most 250 ms**.
The deadline is our scoring rule. It has no effect on a radio's next
transmission. The bridge has a separate six-second lifetime for its work.

Run the comparison
------------------

:download:`energy.ini </examples/energy/energy.ini>` includes
:download:`comparison.ini </examples/sixtisch/comparison.ini>` and
attaches an energy consumer and an ideal supply to each measured radio.
As in :doc:`ch-constraints`, the assumed draw is 200 mW in transmitter
mode, 10 mW in receiver mode and 1 mW in sleep. Switching also costs
1 mW and a radio that is off draws zero. None of these figures comes
from a particular piece of hardware.

Start in the repository root with a release build. Each schedule gets
five runs with seed sets 0 through 4. Keep each log beside its scalar
and vector files. The analysis needs all three.

.. code-block:: bash

   source setenv
   out=$(mktemp -d "$MIOT_ROOT/out/energy-XXXXXXXX")
   cd examples/energy
   for cfg in Fixed Hopping Adaptive; do
       for seed in 0 1 2 3 4; do
           dir="$out/$cfg-$seed"
           mkdir "$dir"
           miot --release -u Cmdenv -f energy.ini -c "$cfg" -r "$seed" \
               --result-dir="$dir" > "$dir/log" 2>&1 || exit 1
       done
   done
   python3 summary.py --runs "$out/runs.csv" --pooled "$out/pooled.csv" "$out"/*/
   cat "$out/pooled.csv"

Check the energy calculation by hand
------------------------------------

Find the row for Adaptive, seed 0, in ``runs.csv``. The source radio
spends about 0.701056 s receiving, 0.171888 s transmitting and the
rest of the 18 s off. Multiply each duration by the corresponding
power in milliwatts. The source spends
10 × 0.701056 + 200 × 0.171888 = **41.38816 mJ**.

The sink consumes another 30.376 mJ. The pair therefore spends about
71.765 mJ using the unrounded durations. The
:download:`analysis script </examples/energy/summary.py>` checks this
calculation against two more measurements. It integrates the radio
consumer's power over time and independently integrates the load
seen by the supply. All three should agree for each radio. Adding the
supply and consumer readings would count the same energy twice.

To reproduce the integral, hold each power sample until the next change.
The last value recorded at an instant applies to the interval that
follows. Include the final interval up to 18 s. A plain mean of vector
values would give a 1 ms burst the same weight as a second of silence.

Which design wins?
------------------

Compare your predictions with these release runs. Each schedule offered
200 readings across five runs. The fourth column is a **mean per run**.
For the final column, divide the **total** energy of all five runs by
the total number of timely deliveries. Include the energy of runs with
no timely deliveries. If the total count is zero the ratio is undefined.

.. list-table:: Two radios over 18 seconds per run
   :header-rows: 1

   * - Schedule
     - Delivered
     - Within 250 ms
     - mJ per run
     - mJ per timely reading
   * - Fixed
     - 119
     - 5
     - 65.653
     - 65.653
   * - Hopping
     - 200
     - 5
     - 67.389
     - 67.389
   * - Adaptive
     - 200
     - 200
     - 71.765
     - 1.794

Why do the last two numbers agree in the Hopping row? Five runs cost
336.943 mJ in total and yield just five timely readings. Adaptive
spends 4.376 mJ more per run on average, yet delivers 195 more readings
in time across the five runs. Every reading arrives under both schedules.
A comparison of delivery counts alone would miss the difference.

Change the deadline
-------------------

Suppose the gardener now wants a reading within **four seconds** for
a chart. Predict which schedule costs least per qualifying reading.
Change only the deadline below. The chart reclassifies the recorded
arrivals from the same 15 runs.

.. raw:: html

   <div id="energy-budget" hidden>
     <label>Deadline in milliseconds <select id="energy-limit"></select></label>
     <p>Timely readings out of 200 and energy per timely reading</p>
     <div id="energy-bars" aria-live="polite"></div>
   </div>
   <script src="../_static/energy.js"></script>

At four seconds both Hopping and Adaptive deliver all 200 readings in
time. Their respective costs are **1.685 and 1.794 mJ** per reading.
The cheaper choice has changed. Fixed still misses readings, even if
you extend the deadline to six seconds.

To check another deadline, make a local copy of ``summary.py`` beside
the original and change the decimal comparison with ``0.250`` seconds.
Relabel the count column in your notes. The script takes the sequence
number from each sink dispatch and uses it to find the corresponding
send time. Pairing arrivals with sends by row number would shift every
delay after the first missing reading.

How far can you generalize?
---------------------------

The interference deliberately coincides with shared cells. Changing
its phase can change the ranking. And an ideal supply that never runs
out tells us little about the lifetime of a complete sensor. For a
control, repeat the runs with the original comparison configuration
and compare the exported traffic metrics. The
`energy example <https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/energy>`__
gives the commands. Those metrics matched with and without the power
model in these 15 pairs of runs.

Carry this question into the :doc:`application studies </showcases/applications/index>`.
If the receiver could use just one more reading, which one would be worth
the energy?
