Application showcases
=====================

`Open the interactive gallery <replay/index.html>`_ to follow a message
from a stadium controller to a wristband, from a fire sensor to a gateway
or from a scanner to a sorting machine. The gallery works offline and
includes two recorded MIoT runs for each experiment. For a quick look
at all ten, `watch the 90-second tour <replay/tour.mp4>`_.

Start with the stadium. Choose **Key moment** to stop midway through the
second colour change. At 2.651 s, 12 of the 24 receivers in the left arena
have switched to pink. On the right every receiver still shows blue.
Open **Event record** and jump to a later delivery. Both runs receive
the same cues. The right arena waits for the scheduled beat.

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
The guides below pair these packet records with a view of the network
during the exchange. Select a packet capture in the gallery to enlarge it.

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
