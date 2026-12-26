Application showcases
=====================

At 2.651 s, half the stadium has turned pink. In the arena beside
it, all 24 wristbands are still blue. Both audiences received the
same cues. Why is one still waiting?

`Open the interactive gallery <replay/index.html>`_, start the
stadium replay and choose **Key moment**. Count the 12 pink
wristbands on the left. Open **Event record** and jump to a later
delivery. On the left each wristband changes colour when its cue
arrives. On the right each waits for the scheduled beat.

The gallery works offline. Each of the 13 experiments pairs two
recorded MIoT runs. Follow a fire alarm to a gateway, race a sorting
decision against a moving package or `watch the 90-second tour <replay/tour.mp4>`_.

The clock beside the playback controls shows simulation time. The coloured ticks
mark selected events in each run. **Previous event** and **Next event**
step through the combined timeline, including events too close together
to distinguish at normal speed. The measurements summarize the full run
even when the replay is paused.

Switch to **Timing** to see a row for each kind of event. Select a mark
to move both clocks, then choose **Scene** to inspect the outcome. The
count at the right includes simultaneous events even when their marks
overlap.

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

Choose an experiment
--------------------

.. toctree::
   :maxdepth: 1

   stadium/README
   fire/README
   port/README
   conveyor/README
   greenhouse/README
   drone/README
   blackout/README
   firmware/README
   river/README
   parking/README
   cadence/README
   espresso/README
   baggage/README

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
