Reading a simulation result
===========================

.. figure:: figures/landscapes/reading-results.webp
   :figclass: chapter-scene
   :alt: At a field station, an engineer compares two read times on a laptop. Only the first includes the long setup interval.
   :align: center
   :width: 100%

   **A field station.** Two reads return the same text. Which events
   would you time to decide whether the network treated them alike?

One link, two conversations
---------------------------

The :doc:`first run </README>` puts two hosts one metre apart. Think
of each host as a computer running several programs. A path such as
``node[0].app[1]`` refers to the second application on the first host.
Counting starts at zero.

.. figure:: figures/two-paths.svg
   :alt: The client reads a resource across the link. A second application publishes to a gateway, broker and display, all on node 1.
   :width: 100%

   Cover panel B and follow the two arrows in A. Now cover A. In B
   only the first arrow needs the radio. Both MQTT connections stay
   on node 1.

Open :download:`secure.ini </examples/lowpan/secure.ini>` and its two
included files. :download:`link.inc </examples/lowpan/link.inc>` sets up
the network. The CoAP client in ``app[0]`` on node 0 reads
``/sensors/temp`` from node 1. The server takes ``21C`` from
:download:`resources.xml </examples/coap/resources.xml>`. Here the
client and server each contain a CoAP module and a DTLS module.

:download:`gateway.inc </examples/lowpan/gateway.inc>` adds the second
conversation. The MQTT-SN sensor on node 0 publishes the text ``23.5``
on ``sensor/temperature``. On node 1 the gateway connects to the broker
at the IPv6 loopback address ``::1``. The subscriber on that same host
has requested ``sensor/#``, a filter that matches the publication.

We can make two predictions before running the model. The first
read should take longer if it has to establish a DTLS association.
And the subscriber could receive a publication while the sensor is
still waiting for the gateway's acknowledgement. What evidence would
settle each question?

Choose the ends of the interval
-------------------------------

Start the read clock when the application asks for the temperature.
Starting it when CoAP sends the GET would omit any setup. Stop it
when the client has the answer. An empty acknowledgement would stop
a retry timer but leave the application waiting.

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

That leaves a puzzle. The two reads differ by 76 ms, yet setup
accounts for only 62.880 ms. Look for the other **13.120 ms** in
the two green sections.

Where did the other 13.120 ms go?
---------------------------------

Go back to the CSV file and find the **server's** CoAP
``packetSent`` row at ``node[1].app[0].coap``. It contains two
28-byte responses. Use the send times to cut each green section
into two intervals. All timestamps below are rounded to microseconds.

.. list-table:: AssociatedGateway run 1, measured at the two CoAP modules
   :header-rows: 1

   * - Read
     - GET sent (s)
     - Response sent (s)
     - Answer received (s)
   * - First
     - 1.062880
     - 1.079584
     - 1.083904
   * - Second
     - 3.000000
     - 3.003584
     - 3.007904

Subtract across each row. The time from the GET to the server's send
falls from **16.704 ms to 3.584 ms**. Both replies take **4.320 ms**
to get back. We have located the entire difference before the server
sends the response. That interval includes the outward trip, so we
still cannot charge the delay to the server.

.. figure:: figures/read-gap.svg
   :alt: Both reads take 4.320 milliseconds after the response leaves the server. An extra 13.120 milliseconds precedes the first response.
   :width: 100%

   Reset the origin to the instant each GET leaves CoAP. The dark
   sections include time in the sending host, access to the channel,
   transmission and handling at the server.

To look inside that interval, enable the simulator's text log. Run
these commands from ``examples/lowpan`` in the same shell.

.. code-block:: bash

   miot --release -u Cmdenv -f secure.ini -c AssociatedGateway -r 1 \
       --cmdenv-express-mode=false --cmdenv-log-level=info \
       --result-dir="$out/trace" > "$out/events.log"
   grep -E 'Event .*t=1[.]0[67].*(adapter |ackTimer)|Transmission started: .* (72|79) B\)' \
       "$out/events.log"

At 1.062880 s the client submits a handshake packet to the radio
interface. The CoAP request reaches that same adapter at 1.067712 s.
By then the other host has a DTLS acknowledgement ready. Check
``startTime`` and ``endTime`` in the transmission lines. The 72-byte
and 79-byte frames both start near 1.068672 s and overlap. Both MAC
acknowledgement timers fire. The two frames go out again, this time
one after the other. The second read has just one 79-byte request
transmission near 3 s.

The client can report an established association while handshake
traffic still occupies the radio. The timestamps locate the delay
and the trace shows the overlap and retries in this run. A different
backoff could change the order and the cost. Treating 13.120 ms as
a fixed DTLS surcharge would carry that coincidence to every network.

.. _publication-trace:

Which came first, delivery or PUBACK?
--------------------------------------

The other application on node 0 publishes ``23.5``. The gateway
acknowledges the publication with a message called PUBACK. To see
which application heard first, search the same text log around 1.5 s.

.. code-block:: bash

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

What would happen if the two reads used plain UDP? Leave the
network join and publication in place. From the same directory run

.. code-block:: bash

   miot --release -u Cmdenv -f telemetry.ini -c AssociatedGateway -r 1 \
       --result-dir="$out/plain"
   opp_scavetool export -F CSV-R -f 'name =~ "requestLatency:vector"' \
       -o "$out/plain.csv" "$out/plain"/*.vec

Look at ``node[0].app[0]``. Both reads take 6.496 ms in run 1. The device still
joins the PAN. CoAP uses UDP directly, and the MQTT-SN publication
still crosses the radio. Compare the first two reads only. The
unprotected run ends at 8 s.

Check failures and unfinished work before comparing delays. A request
still waiting at the cutoff contributes no completed latency. Two
samples tell us little about the range of delays on a busy channel.
To isolate time spent waiting for a server, compare the
:doc:`two response policies </showcases/coap/doc/index>`.
