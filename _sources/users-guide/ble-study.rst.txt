How often should a BLE sensor report?
=====================================

The :doc:`previous lab <lab-ble>` followed individual advertisements,
connection events and retries. Those traces explain how a reading travels,
but one successful exchange cannot tell us how a reporting policy behaves
across a whole ride, pour or baggage pass. The
:doc:`gallery </showcases/applications/index>` shows one of each at
each reporting rate. Would faster reporting still help if the devices
started at different times or another transmitter used the same channel?

With the gallery radio settings and no added interference, reporting
once a second let the bike computer show the sprint in **50 of 50
rides**. Increasing the scale's reporting rate to 10 Hz reduced the
excess in the cup by **0.953 g on average**. Advertising every 250 ms
let the reader identify all six bags on **50 of 50 passes**, up from
four complete passes.

.. list-table:: Same 50 seeds for both rates, with the original radio settings and no added bursts
   :header-rows: 1

   * - Outcome
     - Slower
     - Faster
   * - Mean peak cadence
     - 102.55 rpm at 3 s
     - 120 rpm at 1 s
   * - Mean mass above 36 g
     - 1.242 g at 1 Hz
     - 0.289 g at 10 Hz
   * - Mean number of bags identified
     - 3.84 at 2 s
     - 6.00 at 250 ms

These outcomes answer different questions. Peak cadence asks whether a
short event is visible. Excess mass measures how far a control action
overshoots. Identified bags show whether every moving tag was seen.
Packet counts help explain the cost of each policy, while the three
outcomes describe what each application achieved.

The cost differs by application. The faster scale took 13,257
measurements across the 50 pours, up from 1,350. The faster tags
sent an average of 777.04 advertising packets per pass, up from
99.40. These counts measure work. To estimate battery life you
would also need the power consumed in each radio state.

What was varied?
----------------

To compare rates fairly, the study repeats each scenario across starting
times and radio conditions. Each application ran with two reporting
rates, two radio settings and the added transmitter either off or on.
Each of the eight combinations used seeds 0 through 49. Multiplying
eight combinations by 50 seeds and three applications gives **1,200
runs**. Each run starts from an empty history. Its outcome belongs to
the whole ride, pour or six-bag pass.

* **Starting time.** The bike's first report falls uniformly between
  1 and 4 s. The scale's falls between 1 and 2 s. A pair of runs uses
  the same first report time. Each tag independently starts at a
  random fraction of its own interval. Paired tags use the same
  fraction, so their first transmissions differ in absolute time.
  Each subsequent interval adds a random delay of 0 to 10 ms.
* **Radio settings.** The bike and scale keep a 30 ms connection
  interval. Their Central can use all 37 data channels or only
  channels 1 and 2. The baggage experiment changes the receiver
  sensitivity on both reader and tags from −76 to −74 dBm. The
  higher threshold shortens the stretch of belt where the devices
  can hear one another.
* **Interference.** An INET noise source sleeps for a uniformly
  chosen 6 to 12 ms before each 3 ms transmission. It occupies about
  a quarter of the time on one frequency. The 1 mW, 1 MHz bursts use
  data channel 1 (2406 MHz) for connected devices and advertising
  channel 37 (2402 MHz) for bags. In the control runs the source
  sleeps past the end of the simulation.

The source uses random number stream 2, the six tags use streams 3
through 8 and the connected sensors use stream 9 for their first
report. Keeping the draws separate lets us repeat the interference
schedule while changing the reporting rate. Within a pair, the same
interference schedule helps isolate the effect of the reporting policy.
The tag start times have a different pairing rule. A shared fraction
of the interval produces different absolute start times when the
interval changes.

When does a faster report help?
--------------------------------

On the :doc:`bike </showcases/applications/cadence/README>`, the
rider goes from 80 to 120 revolutions per minute (rpm) at 5.25 s
and returns to 80 rpm at 7.25 s. A three-second interval can include
turns on either side of that sprint. Its peak varied from **92.31
to 109.09 rpm** over the 15 s rides. Every one-second run produced
a 120 rpm update during the sprint, even with two channels and
interference. A shorter sprint could fall between reports. Imagine it
beginning just after one sample and ending before the next. Its peak
would then be absent even if every transmitted reading arrived.
Delivery quality and sampling resolution both matter to the display.

For the :doc:`espresso machine </showcases/applications/espresso/README>`,
the valve takes 120 ms to close after the first received value of at
least 36.0 g. At 1.84 g/s that alone adds about 0.221 g. The scale
rounds each reading to 0.1 g. We subtract 36 g from the unrounded
final mass after closure. Every valve closed within the 28 s run.

With the original radios and no added bursts, 10 Hz reduced the
excess in **48 paired pours** and tied in two. The slow scale sometimes
sampled just as the cup reached the target. In those two pours (seeds 1 and 22),
both scales first reported 36.1 g at the same time within each pair.

.. list-table:: Interference and channel choice with the faster sensors
   :header-rows: 1

   * - Channels
     - Bursts
     - Bike delay
     - Scale delay
     - Excess
   * - 37
     - Off
     - 15.01 ms
     - 15.24 ms
     - 0.289 g
   * - 37
     - On
     - 15.29 ms
     - 15.44 ms
     - 0.289 g
   * - 2
     - Off
     - 15.01 ms
     - 15.24 ms
     - 0.289 g
   * - 2
     - On
     - 19.73 ms
     - 20.07 ms
     - 0.306 g

With two available channels, the radio visits the busy channel more
often. Compare the last two rows. Adding bursts raises mean bike delay
from 15.01 to 19.73 ms and scale delay from 15.24 to 20.07 ms. The
scale's mean excess rises from 0.289 to 0.306 g. Sampling time and
valve closure also affect that mass. The roughly 5 ms delay increase
is small beside the 900 ms reduction in the scale's reporting period.

Delay runs from sampling to delivery at the subscriber. We pair
values in send order, average the delays within each run, then
give each run equal weight. For example, 13,236 of the 13,257
fast scale readings arrived before the 28 s cutoff with the
original radios and no bursts. The other 21 have no measured delay.
A reading can still be waiting for its connection event at the cutoff.

Why did one bag go missing?
---------------------------

In the :doc:`baggage experiment </showcases/applications/baggage/README>`,
six tags move at 2.5 m/s, spaced 4 m apart. The reader listens for
39 ms every 40 ms. Count each name once in the 11 s pass, even if
the tag advertises many times.

.. figure:: figures/ble-reads.svg
   :alt: With two-second advertising the number of complete passes ranges from zero to four. At 250 ms it ranges from 49 to 50.
   :width: 100%

   Each row adds up to 50 passes. Read down the last column to count
   complete passes. The bottom row contains one pass with five bags
   and 49 with all six.

Seed 22 explains the exception. With the −74 dBm threshold, BAG-4
starts an advertisement on channel 37 at **4.806569 s** in both
fast runs. Without the added bursts, the reader sends a scan request
at 4.806871 s and decodes BAG-4 at 4.807381 s. With bursts, its radio
logs ``BLE overlap`` at 4.806721 s. The advertisement fails the checksum
and the reader sends no request in response. It never records that
name. At −76 dBm the reader already knew BAG-4 at 4.301101 s in both
runs.

The missing name is an application outcome. The overlap in the log
explains one failed opportunity to read it. Other missed bags may have
different causes and need their own traces.

These are deliberately chosen stress conditions. The modeled receiver
rejects a packet when another interfering transmission on the same
centre frequency overlaps it. This rule cannot tell us whether a
particular physical receiver could recover the stronger signal. The
belt model also omits reflections from metal and changes in tag
orientation. The counts describe these simulated passes.

Repeat the study
----------------

Download the :download:`1,200 per-run measurements
</showcases/applications/bleStudy/measurements.csv>` or generate a
new set from the repository root after a release build.

.. code-block:: bash

   source setenv
   bash showcases/applications/bleStudy/run.sh

The :download:`launcher </showcases/applications/bleStudy/run.sh>`
prints an output directory under ``out/`` and keeps scalars, vectors
and a log for every batch. The :download:`extraction script
</showcases/applications/bleStudy/measurements.py>` uses
``opp_scavetool`` to create ``measurements.csv`` from those results.
To compare rates, match rows on ``scene``, ``radio``, ``air`` and
``seed``. For example, two scale rows with the same four values form
a pair under the same radio and interference choices.

``limited`` selects the two-channel map for connected devices or
−74 dBm for baggage, while ``busy`` enables bursts. A blank column
indicates an unavailable or inapplicable measurement. The
``duplicates`` column counts duplicate link packets at both
controllers, including empty packets, so it is a link activity count
and can exceed the number of duplicate application readings.

To see the missing advertisement, repeat just the two fast passes.
These commands use Bash and leave the detailed logs in a temporary
directory.

.. code-block:: bash

   cd showcases/applications/bleStudy
   logs=$(mktemp -d)
   for air in clear busy
   do
       options=()
       if [[ $air == clear ]]; then options+=('--*.noise.sleepInterval=60s'); fi
       miot --release -u Cmdenv -f baggage.ini -c Fast -r 22 \
           '--**.radio.receiver.sensitivity=-74dBm' "${options[@]}" \
           --result-dir="$logs/$air" --cmdenv-express-mode=false \
           --cmdenv-event-banners=false '--cmdenv-log-prefix=time=%t module=%M ' \
           > "$logs/$air.log" 2>&1
   done
   grep -E 'time=4\.80[67].*BLE (air|overlap|rx|name)' "$logs"/*.log

When comparing a new result with this study, treat each ride, pour or
pass as one outcome. Then use packet-level traces to investigate the
runs that differ. For a guided introduction to scan requests and link
acknowledgements, return to :doc:`ch-ble`.
