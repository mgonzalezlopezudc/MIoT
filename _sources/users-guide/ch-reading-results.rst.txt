Reading a simulation result
===========================

.. figure:: figures/openings/clock.svg
   :alt: The first read starts at 1 s. The CoAP send occurs at 1.062880 s and the answer arrives at 1.083904 s.
   :align: center
   :width: 100%

Two reads of the same temperature take **83.904 ms** and
**7.904 ms**. Was the server slower the first time? We can account
for much of the difference without looking inside the server.

We will choose the events that bound a read, find their timestamps in
the :doc:`first simulation </README>` and separate transport setup from
the wait for a response. The same procedure works when an application
shares the radio with other traffic.

When does a read begin?
-----------------------

Start at the controller. It asks for a resource, waits for a transport
association if necessary, hands off the GET and finally receives a
response. A timer that starts at the GET misses the first wait.
A timer that stops at an empty acknowledgement can miss the second.

OMNeT++ records a **scalar** as one value for the run, for example
the number of completed requests. A **vector** records a sequence of
timestamped samples. Each sample has two numbers. The timestamp tells
us when the module made the observation. The value might be a duration,
a size or a count.

.. figure:: figures/vector.svg
   :alt: The first timestamp minus its latency gives the start time. The CoAP send falls between the start and completion.
   :align: center
   :width: 100%

   In A both numbers happen to be times. In B the sample time of
   a different vector, the packet size, marks the send.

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
