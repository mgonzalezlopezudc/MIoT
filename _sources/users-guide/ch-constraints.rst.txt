How much time can a radio spend asleep?
=======================================

.. figure:: figures/landscapes/constraints.webp
   :figclass: chapter-scene
   :alt: A grower checks a battery-powered probe among the vines at dusk.
   :align: center
   :width: 100%

   **After sunset.** The probe wakes once a second. What happens to a
   request that arrives just after its radio goes to sleep?

A grower wants to replace a cable with a battery-powered probe. The
cable carries one temperature every second. It also lets the controller
ask for a fresh reading at any instant. Which of those services would
you promise to keep?

Sending once a second is easy to schedule. The probe can wake, take a
sample, transmit it and switch the radio off. An unexpected request
presents a different problem. Even a silent channel costs the probe
energy if it keeps the receiver listening.

Spend a second three ways
-------------------------

Suppose the radio transmits for 2 ms and listens for 8 ms every second.
For the remaining 990 ms it sleeps. Give the three modes illustrative
powers of 200, 10 and 1 mW respectively. Before calculating anything,
rank the modes by the energy each uses in one second.

.. figure:: figures/power-budget.svg
   :alt: Sleep accounts for 990 of 1000 milliseconds but only 0.99 of 1.47 millijoules. The two milliseconds of transmission cost 0.40 millijoules.
   :width: 100%

   Compare the two bars. The narrow orange slice in the time budget
   consumes more than a quarter of the energy. The labels below give
   the values even for slices too thin to see.

Power is the rate of spending energy. Holding 1 mW for 1 s consumes
1 mJ. Multiply the power in each mode by its duration in **seconds**.

* Sleep costs 1 × 0.990 = **0.990 mJ**.
* Listening costs 10 × 0.008 = **0.080 mJ**.
* Transmission costs 200 × 0.002 = **0.400 mJ**.

The total is 1.470 mJ per second, an average radio power of 1.470 mW.
Even the weakest load wins if it lasts long enough. A hardware designer
who can halve sleep power saves 0.495 mJ here. Halving the time spent
transmitting and sleeping for the extra millisecond saves 0.199 mJ.

These powers are teaching assumptions. The :doc:`energy experiment
<lab-energy>` uses the same three figures and also lets the radio turn
off completely. You'll see that the time spent in each state matters
as much as the list of available states. A battery estimate would also
need the sensor, processor, power supply and usable battery capacity.

Who waits for whom?
-------------------

Let the probe listen from 0 to 8 ms in each second. A command becomes
ready at 9 ms. If its sender knows the schedule and can buffer the
command, the wait to the next window is **991 ms**. If the sender
transmits once at 9 ms, the probe misses the command altogether.
A longer window may help. It also consumes energy even on days when
the controller issues no command.

Three arrangements recur throughout the book.

* **Poll a waiting intermediary.** A gateway holds a message until the
  device asks for it. Decide how much memory to set aside and how long
  the message remains useful.
* **Arrange a meeting.** Two radios share a schedule. Their clocks can
  drift, so the receiver may have to wake early and stay on a little
  longer to cover the uncertainty.
* **Listen after sending.** A sensor opens brief receive windows after
  its own report. The network can time a reply from that report. A
  command that misses both windows may wait until the next report.

Look for these choices in :doc:`ch-mqtt-sn`, :doc:`ch-tsch` and
:doc:`ch-lorawan`. The first manages pending application messages.
The other two determine when the radio can receive a frame. A design
can need both kinds of coordination.

What counts as reliable?
------------------------

Suppose the controller needs 100 distinct readings. It receives 98 on
time, one late and one duplicate of an on-time reading. It counts 100
arrivals. The recorder can reconstruct 99 samples. The controller can
use only 98. To compare two designs, give them the same set of readings
and the same deadline. Count each reading at most once.

Now consider one reading crossing two radio links. For a rough estimate,
give each attempt an independent 90% chance of success. With one attempt
per link, the chance of crossing both is 0.9 × 0.9 = 81%. With one retry
available at each link, a link fails only when both attempts fail,
a probability of 0.1 × 0.1 = 1%. End-to-end success rises to
0.99 × 0.99 = **98.01%**.

Would you promise the controller 98 timely readings? Two assumptions
make that risky. A long burst of interference can spoil successive
attempts together. And waiting for another turn on the radio can push
an otherwise successful delivery past its deadline. We'll test both
ideas in the :doc:`scheduled network <lab-sixtisch>`.

For the vent, start a budget at the moment the temperature crosses
28 °C. Subtract the time until the next sample, the wait for a chance
to report, the transmission and processing time, and the time it takes
the motor to move. Which intervals could you measure with a packet
capture alone? In :doc:`ch-coap` even a perfectly captured reply can
be misleading if you stop the clock at the first acknowledgement.
