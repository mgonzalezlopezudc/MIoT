Reading a simulation result
===========================

.. figure:: figures/landscapes/reading-results.png
   :alt: At a field station, an engineer compares two read times on a laptop. Only the first includes the long setup interval.
   :align: center
   :width: 100%

The controller reads the same temperature twice. The first read
takes **83.904 ms**, the second **7.904 ms**. Did the server spend
an extra 76 ms on the first request?

Look at the client's timestamps in the :doc:`first simulation </README>`.
For most of those extra milliseconds, the client hasn't even sent
its CoAP request. To see how much time that leaves for the server
and the network, start with the two events that bound a read.

When does a read begin?
-----------------------

Start at the controller. Its :doc:`CoAP <ch-coap>` client wants to
read a named value, or **resource**. Before it can send the read
request (GET), :doc:`DTLS <ch-dtls>` sets up a conversation with
the server. The second read can use that same conversation.
A timer that starts at the GET misses the setup. A timer that stops
at an empty acknowledgement can miss the wait for the actual value.

OMNeT++ records a **scalar** as one value for the run, for example
the number of completed requests. A **vector** records a sequence of
timestamped samples. Each sample has two numbers. The timestamp tells
us when the module made the observation. The value might be a duration,
a size or a count.

.. figure:: figures/vector.svg
   :alt: The first timestamp minus its latency gives the start time. The CoAP send falls between the start and completion.
   :align: center
   :width: 100%

   In A the timestamp tells you when the read finished. Subtract the
   recorded duration to find when it began. In B the timestamp marks
   the send, even though the recorded value is a size in bytes.

Repeat one run
--------------

After activating MIoT, run these commands from the repository root.
Keep the results in a new directory so an earlier run cannot add samples.

.. code-block:: bash

   cd examples/lowpan
   out=$(mktemp -d)
   miot --release -u Cmdenv -f secure.ini -c AssociatedGateway -r 1 \
       --result-dir="$out"

The ``-f`` option chooses the configuration file. ``AssociatedGateway``
joins a personal area network (PAN), reads a resource and publishes a
value. Here ``-r 1`` selects the second run, which sends serialized radio
frames. The configuration uses seed set zero and a 12 s time limit.

OMNeT++ can report that the setting ``*.node[*].numApps = 1`` had
no effect. The gateway workload sets the application counts for
both nodes explicitly. Node 0 has two applications and node 1 has four.

Read the module name first
--------------------------

Ask OMNeT++ for the following counters from the ``.sca`` file.

.. code-block:: bash

   opp_scavetool query -l -T s \
       -f 'name =~ "associations" OR name =~ "associationEstablished:count"
           OR name =~ "requestCompleted:count" OR name =~ "deliveredMessages:count"' \
       "$out"/*.sca

Look under ``LowpanNetwork``. Several modules count events with
similar names.

* ``management[0]`` reports one association. Node 0 has joined the PAN.
* Each ``app[0].dtls`` reports one establishment. The two endpoints
  have observed the same DTLS conversation. Adding the counts would
  count it twice.
* ``node[0].app[0].coap`` completes two requests for ``/sensors/temp``.
* ``node[0].app[1]`` reports zero delivered messages. This sensor
  **publishes** a value. Look at the subscriber, ``node[1].app[3]``,
  for the one delivery.

Time one request
----------------

Export the timing and send vectors from the ``.vec`` file.

.. code-block:: bash

   opp_scavetool export -F CSV-R \
       -f 'name =~ "requestLatency:vector" OR name =~ "establishmentTime:vector"
           OR name =~ "packetSent:vector(packetBytes)"' \
       -o "$out/timing.csv" "$out"/*.vec

In each row with ``type`` equal to ``vector``, match each number in
``vectime`` to the number in the same position in ``vecvalue``.
Find the two ``requestLatency`` samples at the CoAP client. Both
columns here are in seconds, rounded to six decimal places.

.. list-table:: CoAP client on node 0, AssociatedGateway run 1
   :header-rows: 1

   * - Read
     - Completion time (s)
     - Latency (s)
     - Start time (s)
   * - First
     - 1.083904
     - 0.083904
     - 1
   * - Second
     - 3.007904
     - 0.007904
     - 3

Subtract the first latency from the first completion time. The request
starts at 1 s. The DTLS client records ``establishmentTime`` at
1.062880 s, exactly when the CoAP client records the first
``packetSent`` sample. Its value, 25, is a size in bytes.

.. figure:: figures/reading-results.svg
   :alt: The first read takes 83.904 ms including 62.880 ms of DTLS setup. The second takes 7.904 ms on the established association.
   :align: center
   :width: 100%

   Both bars begin when the application starts a read. The second
   begins on an established association. The green sections measure
   the time after the CoAP send in each case.

The first read therefore takes **62.880 ms for setup and 21.024 ms
from the CoAP send to the response**. The second request goes out at
3 s on the existing association.

The difference between the two reads is 76 ms. Subtract 62.880 ms
of setup. The remaining **13.120 ms** is the difference between the
green sections. To attribute it to channel access, retries or server
processing we would need timestamps at those stages for the same
messages.

.. _publication-trace:

Which came first, delivery or PUBACK?
--------------------------------------

The other application on node 0 publishes ``23.5``. The gateway
acknowledges the publication with a message called PUBACK. To see
what happens on the way to the display, repeat the run from
``examples/lowpan`` with the event log enabled.

.. code-block:: bash

   miot --release -u Cmdenv -f secure.ini -c AssociatedGateway -r 1 \
       --cmdenv-express-mode=false --cmdenv-log-level=info \
       --result-dir="$out/trace" > "$out/events.log"
   grep -oE 'mqttsn \([[:digit:]]+ B\) [^,]*' "$out/events.log" | uniq
   grep -E 'Event .*t=1\.5.*\(Mqtt|Transmission started: .*43 B\)' \
       "$out/events.log"

In the first listing find ``mqttsn (11 B) MqttSnPacket``. The next
three lines show the :ref:`sizes at each layer <reading-on-the-radio>`,
19, 59 and 20 bytes. Several modules log the same packet as they pass
it along. The pipeline collapses adjacent repeats of the same size
and header. Use the second listing to locate the radio transmission
and the application events around 1.5 s.

.. figure:: figures/publication-trace.svg
   :alt: At 1.514144 s the gateway and subscriber process the reading on node 1. The sensor on node 0 receives PUBACK at 1.517088 s.
   :align: center
   :width: 100%

   Times are in simulation seconds, rounded to six decimal places.
   The local MQTT packets take several events at the same timestamp.
   The reply to the sensor needs another radio transmission.

The sensor hands the publication to UDP at **1.511072 s**. Its radio
starts transmitting at **1.512032 s**. The frame takes **1.568 ms**
on air. The receiving radio sends a link acknowledgement. At
**1.514144 s** the gateway receives the message and the subscriber
processes the forwarded publication over local TCP. Check the
``on data`` event at ``node[1].app[3]`` and the one delivery in the
scalar file. Both the gateway and the subscriber run on node 1,
so no propagation delay separates them.

The sensor receives the gateway's PUBACK at **1.517088 s**. To
identify it, find the last ``MqttSnClient`` event in the listing
and look just above that event in the full log. The seven bytes
``{7, 13, 0, 1, 0, 2, 0}`` give the length (7), the PUBACK type (13),
topic ID 1, message ID 2 and a success code (0).

The subscriber got the value **2.944 ms earlier** in this run. Move the
subscriber to a distant network and the order could reverse. A link
acknowledgement covers one frame. PUBACK covers the publication to
the gateway. Only the subscriber can tell us when it got the value.

Compare two configurations
--------------------------

Repeat ``AssociatedGateway`` with ``-f telemetry.ini`` and another
output directory. Both reads now take 6.496 ms in run 1. The device still
joins the PAN. CoAP uses UDP directly, and the MQTT-SN publication
still crosses the radio. Compare the first two reads only. The
unprotected run ends at 8 s.

Check failures and unfinished work before comparing delays. A request
still waiting at the cutoff contributes no completed latency. Two
samples tell us little about the range of delays on a busy channel.
To isolate time spent waiting for a server, compare the
:doc:`two response policies </showcases/coap/doc/index>`.
