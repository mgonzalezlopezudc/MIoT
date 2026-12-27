Design a warning that arrives in time
=====================================

.. figure:: figures/landscapes/design.webp
   :figclass: chapter-scene
   :alt: A gardener studies a temperature peak in a logbook beneath open greenhouse vents.
   :align: center
   :width: 100%

   **Back in the greenhouse.** The log shows yesterday’s peak. How
   would you check whether the vent opened in time?

The greenhouse now has a second customer. The gardener wants a record
of every hot spell, even when the office loses its connection. The
vent still needs to open while the air is hot. Can a single change
to the network satisfy both requests?

Start by writing down how each customer would judge the result.
For the vent, count how many hot spells produce an open command
before the temperature falls. For the gardener, compare a log of
the probe's threshold crossings with the record in the office
after reconnection. A report that arrives an hour late could pass
the second check and fail the first.

Three ways to lose a peak
-------------------------

.. figure:: figures/missing-peak.svg
   :alt: A peak can disappear before measurement, between polls, or while a recorder is offline. Each failure leaves different evidence.
   :width: 100%

   Here the office records what the controller forwards. Read across
   each row. The first place where the peak disappears
   determines which change could bring it back. The recorder in the
   last row has no queue to draw on when it reconnects.

**Start at the probe.** If the probe samples only at 5 and 9 s,
its own record misses the peak. Even a perfect copy of that record
has a gap in our knowledge. In the :doc:`river experiment
</showcases/applications/river/README>`, changing the sampling interval
as the water rises buys the town five extra seconds of warning in
the recorded run.

**Now inspect the controller.** In the :doc:`greenhouse
</showcases/applications/greenhouse/README>` the probe did report
30 °C. Only the polling client missed it. With CoAP Observe the
controller learns of the change at 6.102 s. The next probe update
is due at 8.2 s, leaving about **2.098 s** to act before that update.
The replay changes the vent state on receipt. A real motor would
spend part of that interval moving.

**Finally disconnect the recorder.** In the :doc:`container experiment
</showcases/applications/port/README>`, a monitor returns to a perfectly
plausible 4.1 °C. Only the persistent subscriber recovers the 12 °C
peak as well. A queue helps because the broker received that reading
while the monitor was away. If the sensor had lost its own uplink,
the broker would have nothing to queue.

Where should the record live?
-----------------------------

Keep the controller near the probe. Have the probe report changes to
the local controller and keep a timestamped log of threshold crossings
until the office confirms receipt. Give each event a sequence number
so the office can detect gaps and discard repeated events. Decide
how long the log must survive an outage and what happens if a reboot
erases its contents.

Suppose the log can store 60 events and the worst case you plan for
is one event per minute. An empty log covers an hour at that rate.
If the design records opening and closing separately, a minute with
one complete hot spell consumes two entries. Sixty entries then buy
only half an hour. This is a proposed design. The gallery runs test
the individual mechanisms in different networks.

Test the timing of the first design
-----------------------------------

Before implementing the log, try one change to the original experiment.
Shift the polls from 5 and 9 s to 7 and 11 s. Predict the first vent
action for the same temperature trace, then run this variation from
the project root after :doc:`building MIoT </README>`.

.. code-block:: bash

   source setenv
   cd showcases/applications/greenhouse
   out=$(mktemp -d)
   miot --release -u Cmdenv -c Poll -r 0 --result-dir="$out" \
       '--*.client.app[0].startTime=3s'
   opp_scavetool export -F CSV-R -f 'name =~ "deliveredOctet:vector"' \
       -o "$out/values.csv" "$out"/*.vec

In the client's ``vecvalue`` column, each −1 marks the start of a new
payload. The next two integers encode decimal characters. At
7.00202512 s the group ``-1 51 48`` contains the digits ``30``
in ASCII, so the control rule would open the vent. The next poll
would see ``23``. Shifting the phase rescued this particular peak
without increasing the polling rate. The 43 s run now ends before
the eleventh poll, due at 43 s, can return an answer. Use the
first hot spell for this comparison. The total counts cover different
numbers of completed polls.
A different hot spell could still fall between polls.

Design project · a second greenhouse
------------------------------------

A second greenhouse is going up beyond the first one's radio range.
The grower wants one office display for both buildings and local
control that keeps working when the office link fails. Draw the
system before choosing the protocols. Put a mark wherever a reading
can wait and a second mark wherever it can disappear.

.. figure:: figures/greenhouse-design.svg
   :alt: Each greenhouse has a probe, controller, vent and an event log. The office link can fail without breaking the local control path. A broker serves a live display and a recorder.
   :width: 100%

   One possible division of work. Trace a hot reading from the upper
   probe twice, once to the vent and once to the recorder. Which
   devices must stay awake for each trip? The drawing is a proposed
   architecture. The experiments below isolate its individual decisions.

Use the following design targets for this exercise. They are choices
for the grower to review. Trigger the local open command within **1 s**
of a measured crossing. Recover **both edges** of every hot spell
after a **30-minute** office outage. Assume at most one complete spell
per minute per greenhouse. The office display should show the age of
the most recent reading it has, even if the latest message says the
temperature is normal.

Work through four decisions
~~~~~~~~~~~~~~~~~~~~~~~~~~~

#. **Protect the local decision.** Compare polling with Observe on
   the greenhouse trace. Which component will know when an observation
   relationship has silently stopped working? Use the
   :doc:`first and second protected reads <ch-reading-results>`
   to identify the work that a new DTLS association may add. Include
   a test in which a peer restarts just before a hot spell. Don't add
   delays from two different networks and call the sum a measurement.
#. **Separate current state from history.** Pick the MQTT topic names
   for a current value and an event log. A display can use a retained
   value with a sample timestamp. Use :doc:`lab-mqtt5` to decide
   whether an expiring message would be appropriate for the recorder.
   Then put the outage *before* the broker. Mark which device can
   replay the missing events and which acknowledgement lets it erase
   a local copy. State what happens if that acknowledgement gets lost.
#. **Choose the link between buildings.** A chain of relays creates
   alternate routes only if the physical links provide alternatives.
   Use :doc:`lab-rpl` to contrast a failed next hop with a partition,
   then :doc:`lab-sixtisch` to ask whether a scheduled route can
   carry a backlog. Alternatively, study the
   :doc:`long-range alarm </showcases/lorawan/doc/cold>`.
   Could a Class A receiver waiting for its next uplink be the only
   way to issue an urgent command? State where you would place the
   controller in each design.
#. **Pay for listening.** Give the probes a wake schedule. Decide
   which maintenance requests can wait for :doc:`a later contact
   <lab-lwm2m>`. Compare the cost of a timely reading at 250 ms and
   1 s in :doc:`lab-energy`. Which radio consumes the extra energy?
   Estimate what else you would have to measure before recommending
   a battery.

Check the design against a failure
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Suppose both buildings heat up while the office is disconnected.
At the assumed maximum rate, each produces 30 openings and 30 closings
in half an hour. A shared buffer with 60 entries would be full after
15 minutes. Two independent 60-entry logs cover the outage exactly
if they start empty. Neither has space for a single new event while
old ones await confirmation. Leave room for that traffic and check
that the network can drain the backlog faster than new events arrive.

Now let an old high-temperature report arrive after a newer cool one.
The recorder should keep both. A controller that blindly acts on each
arrival could reopen the vent. Give your controller a rule for
recognizing stale samples and explain how it survives a probe reboot.

Finish with a diagram and a short decision for the grower. For each
target, give one observation that supports the design, one failure
that would disprove it and one measurement still needed in the actual
greenhouse. The simulations provide no measurement of the motor's
travel time or of how the crop responds to heat. A timely command is
only the first of those questions.

To implement a controller that keeps its own log, start by finding
where the application actually receives a reading.
:doc:`/developers-guide/ch-iot-extensions` follows that event into
the model.
