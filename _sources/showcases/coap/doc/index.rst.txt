When does the temperature arrive?
=================================

A greenhouse display needs a temperature from a sensor, but the sensor
may need time before it sends the answer. Does a quick reply mean the
reading is ready? A **confirmable** CoAP GET asks the sensor to
acknowledge the request. That acknowledgement may carry the answer or
it may be empty, leaving the answer to follow later.

We can distinguish the cases by comparing packet sizes and completion
times. In this experiment a four-byte acknowledgement confirms receipt,
while a 28-byte response also carries the temperature. Predict a quick
completed read when the answer travels in the acknowledgement and a
half-second longer wait when the sensor sends a separate response.

How the nodes interact
----------------------

.. figure:: network.svg
   :align: center
   :width: 100%
   :alt: The request crosses two Ethernet links to the server. The server can wait before returning the reading.

   Only the client and server exchange CoAP messages. Each request
   and answer crosses the switch once.

At 1 s the client asks for ``/sensors/temp``. It makes a second read
at 4 s. Each link adds 0.5 ms of propagation in either direction. A request
and response make four link crossings, so even an immediate read needs
at least 2 ms plus transmission and switching time.

In ``Immediate`` the server puts the answer in its acknowledgement
(ACK), giving two CoAP messages per read. In ``Delayed`` it sends an
empty ACK, then the value in a new confirmable message. The client
acknowledges that message, giving four messages per read. Only the
server's :par:`responseDelay` differs between runs. The sensor reads
the value when the request arrives in both cases. The half-second delay
models waiting to send that value.

.. figure:: response.svg
   :alt: The quick exchange uses two messages. The delayed exchange uses four, with the value in the third message.
   :align: center
   :width: 100%

   The arrows show the first exchange in each run. Times are measured
   from the client's GET. The half-second wait is shortened.

Run the experiment
------------------

After sourcing ``setenv``, start at the MIoT root.

.. code-block:: bash

   cd showcases/coap
   out=$(mktemp -d)
   for c in Immediate Delayed; do
       miot --release -u Cmdenv -c "$c" -r 0 --result-dir="$out"
   done
   opp_scavetool export -F CSV-R -f 'module =~ "**.client.app[*]"' \
       -o "$out/reads.csv" "$out"/*.vec

Compare ``packetReceived:vector(packetBytes)`` with
``requestLatency:vector`` as in :doc:`/users-guide/ch-reading-results`.
The prediction is two sends and two receives at the client in the
immediate run, and four of each in the delayed run. Both complete two
reads.

The :download:`showcase configuration <../omnetpp.ini>` extends
:download:`the CoAP example </examples/coap/omnetpp.ini>`. See
:doc:`/users-guide/ch-coap` for the message IDs and tokens.

Results
-------

Which packet completes the read?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The first 28-byte reply and first latency sample share a timestamp in
``Immediate``. In ``Delayed`` there are two arrivals per read. The send
count includes the client's ACKs as well as its GETs.

.. list-table:: CoapNetwork.client.app[0], two reads in 20 s, run 0
   :header-rows: 1

   * - Configuration
     - Packets sent
     - Packets received
     - Reads completed
     - First read (ms)
   * - Immediate
     - 2
     - 2
     - 2
     - 2.02576
   * - Delayed
     - 4
     - 4
     - 2
     - 502.02576

In ``Delayed`` the client's first ``packetReceived`` sample contains
four bytes at 1.00202416 s. The empty acknowledgement stops retries.
The 28-byte response arrives at 1.50202576 s. The client records
``requestLatency`` then and sends a four-byte acknowledgement.
The result includes the wait for the temperature. It ends before
that last acknowledgement reaches the server.

Change the wait without changing the exchange
---------------------------------------------

From the same directory, shorten :par:`responseDelay` to 100 ms.

.. code-block:: bash

   miot --release -u Cmdenv -c Delayed -r 0 --result-dir="$out/short" \
       '--*.server.app[0].responseDelay=100ms'

The first empty ACK still arrives at 1.00202416 s. The answer now
arrives at **1.10202576 s**, exactly 400 ms earlier. Setting the delay
all the way to zero also changes the message sequence.
