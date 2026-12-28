Application showcases
=====================

At 5 s a greenhouse controller reads 24 °C. At 9 s it reads 23 °C.
Between those polls the temperature reaches 30 °C and the vent stays
shut. Both readings are correct. Their timing leaves the controller
unaware of the peak.

Start with the :doc:`greenhouse <greenhouse/README>` and ask what a
sensor must report, when it must report it, and how the controller can
act on the information. The other experiments carry those
questions into moving devices, shared radio links, interrupted
connections and scheduled actions. Each compares two recorded MIoT
runs. The `interactive gallery <replay/index.html>`_ works offline, and
the `90-second tour <replay/tour.mp4>`_ introduces its controls.

Choose **Key moment** in a replay to align its runs at the same instant.
The event record connects the visible result to individual deliveries.
In the greenhouse, follow the hot reading at 6.1 s to the controller
and then to the vent.

The clock beside the playback controls shows simulation time. The coloured ticks
mark selected events in each run. **Previous event** and **Next event**
step through the combined timeline, including events too close together
to distinguish at normal speed. The measurements summarize the full run
even when the replay is paused.

Switch to **Timing** to see a row for each kind of event. Select a mark
to move both clocks, then choose **Scene** to inspect the outcome. The
count at the right includes simultaneous events even when their marks
overlap.

From sunset to the meteor shower
--------------------------------

Watch the `24-second film <replay/after-dark.mp4>`_, then try the
three replays. Use **Key moment** to pause at the turning point.

At sunset, the :doc:`mountain station <alpine/README>` loses a radio
link. Follow reading 11 over a different relay. At the
:doc:`ramen counter <ramen/README>`, follow order 1 to two cooks and
decide how many bowls the customer should get. At the
:doc:`observatory <observatory/README>`, both controllers wake before
the first meteor. Only one still has a command waiting for it.

.. toctree::
   :maxdepth: 1

   alpine/README
   ramen/README
   observatory/README

When is a late packet still useful?
-----------------------------------

Watch the `30-second film <replay/three-stories.mp4>`_, then use
**Previous event** in each replay to find the packet that changed the
outcome.

At the :doc:`harbour <fireworks/README>`, five old cues can light up
the sky together. In the :doc:`aquarium <manta/README>`, every packet
arrives but a tracker can still trail the ray by more than a second.
Now try the :doc:`photo finish <finish/README>`. A late reply works
perfectly for the timing desk because the camera kept the frame.

.. toctree::
   :maxdepth: 1

   fireworks/README
   manta/README
   finish/README

Read a packet exchange in Qtenv
-------------------------------

Open **Packet exchange in Qtenv** below a scene's measurements. Each
capture comes from run 0 in Qtenv, the graphical interface to OMNeT++.
Select a capture to enlarge it. Open the experiment guide to see
where the packet was in the network at that instant.

Try the :doc:`greenhouse <greenhouse/README>`. A probe reports a hot
reading at 6.1 s. The network view shows two packets leaving the switch.
Which one opens the vent? Follow **Relevant Hops** to the controller
and match message ID 33524 to its acknowledgment. **Sending Time** gives
the start of each hop in seconds. Use the replay's event record to find
when the reading reached the application.

.. figure:: vent-timing.svg
   :alt: The server confirms write 15430 to the probe. Notification 33524 goes to the controller, which opens the vent on receipt.
   :width: 100%

   Pair arrows by message ID. The response on the left tells the
   probe that its write succeeded. Only the notification on the
   right carries the hot reading to the controller. The two sides
   can be active at the same time.

To inspect this exchange yourself, build MIoT and run the following
commands from the project root.

.. code-block:: bash

   source setenv
   cd showcases/applications/greenhouse
   miot --release -u Qtenv -c Observe -r 0

Press **Ctrl+F5** and stop at 6.2 s. In the network's log inspector,
select **Message/Packet Traffic** and filter for ``CoapNotification``.
Remove the filter to see the write and the acknowledgment as well.
The screenshots use the packet printer's innermost protocol information
and show the active line filter. Event numbers identify sends within
that run. The same packet can appear again on a different link.

Canvas positions are schematic. In the radio examples, red paths show
signals sent into the medium. Use the receiver's recorded deliveries
to tell which messages arrived.

Three ways to use Bluetooth LE
------------------------------

A :doc:`bike computer <cadence/README>` and an
:doc:`espresso machine <espresso/README>` both subscribe to a sensor.
The rider wants an accurate peak reading. The machine needs a fresh
measurement in time to stop a valve. In both experiments change the
sensor's reporting period while keeping the connection interval fixed.

.. figure:: ble-subscription.svg
   :alt: A sensor advertises, accepts a connection and reports its value after the central subscribes.

   The central initiates the connection. The peripheral supplies the
   measurements. Both applications use the same discovery procedure.
   The diagram groups the discovery messages and omits empty radio packets.

The sensor exposes its readings through the Bluetooth **Generic Attribute
Profile** (GATT). A handle is a number that identifies an attribute on
that sensor. In these runs handle 3 holds the measurement. Writing 1 to
handle 4 enables notifications, so the sensor can send new values without
waiting for an application read request.

The :doc:`baggage reader <baggage/README>` has a different problem.
A bag stays nearby for so little time that the reader asks for the
tag's name during discovery. Compare how often the tags advertise with
how many bags the reader identifies.

To trace a lost acknowledgement, see :doc:`/users-guide/ch-ble`.
For the effect of timing and interference across 50 seeds, see
:doc:`/users-guide/ble-study`.

How to follow the BLE captures
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

In the network inspector, select **Message/Packet Traffic**. The first
column identifies the sending event. **Sending Time** gives simulation
seconds, with apostrophes separating groups of digits. In **Relevant
Hops**, follow the arrow from the transmitter to the receiving
radio. **Length** includes the modeled radio frame overhead. Under
**Configure Columns and More**, keep **Protocol** and **Length** and
hide **Info**, **Source**, **Destination**, **TxUpdate** and **Type**
to match the packet tables.

Switch to **Log** to see what the receiving host decoded. The
captures show their line filters. If a filter hides the packets when
you change views, clear it first. Match each send to its later receive
event by direction, time and contents. For example, the scale starts
sending at 25.123384 s. The machine acts at 25.123536 s, when all
19 bytes have arrived.

Choose the next question
------------------------

When does a reading become useful?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The greenhouse shows a peak between polls. The river gauge asks how
sampling affects warning time, and the parking sign asks how stale
occupancy changes a driver's decision. The bike and scale extend the
question to Bluetooth measurements and control.

.. toctree::
   :maxdepth: 1

   greenhouse/README
   river/README
   parking/README
   cadence/README
   espresso/README

Can messages reach the receiver in time?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

A moving bag has a short discovery window. A drone has a limited
contact with each sensor. Fire sensors must share a channel, while a
conveyor reply must arrive before a package reaches the diverter.

.. toctree::
   :maxdepth: 1

   baggage/README
   drone/README
   fire/README
   conveyor/README

What happens when communication stops?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The refrigerated container needs a temperature reported during an
outage. Streetlight monitoring asks how quickly a lost connection can
be detected.

.. toctree::
   :maxdepth: 1

   port/README
   blackout/README

How should a transfer or action be scheduled?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Firmware blocks trade request overhead against fragmentation. Stadium
wristbands receive the same cues at different times and use a scheduled
beat to act together.

.. toctree::
   :maxdepth: 1

   firmware/README
   stadium/README

Reproduce the measurements
--------------------------

After :doc:`building MIoT </README>` in release mode, run these commands
from the repository root.

.. code-block:: bash

   source setenv
   python3 showcases/applications/run.py --check

This runs both configurations of every experiment with run number zero.
It checks each experiment's expected behaviour and compares all replay
data with the copy in the gallery. To keep raw results for two experiments,
choose a new output directory.

.. code-block:: bash

   output=$(mktemp -d)
   python3 showcases/applications/run.py stadium fire --output "$output"

Each configuration has its own directory of scalars, vectors, an event
log and a simulator log. The files ``stadium.json`` and ``fire.json``
contain the extracted timelines. For example, each stadium cue records
its delivery time, its scheduled time and the time the wristband changes
colour. Only delivery is measured at the receiving MQTT application.
The replay calculates the switch time from that delivery, the cue
payload and the chosen timer rule.

The comparisons use one seed and a specific workload. Read each
experiment's assumptions before applying its result to a different
network. To update the gallery after a deliberate workload change,
review the measurements, run ``python3 showcases/applications/run.py
--refresh`` and repeat the check.
