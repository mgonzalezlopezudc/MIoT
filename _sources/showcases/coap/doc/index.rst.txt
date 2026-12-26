When does the temperature arrive?
=================================

In both runs the controller gets a packet back just over 2 ms
after asking for the temperature. In one run it can update the
display straight away. In the other it waits another half second.

Check the size of that first reply. The controller sends a
**confirmable** CoAP GET to ask the sensor to acknowledge receipt.
A four-byte acknowledgement tells the controller it can stop
retrying. A 28-byte reply in this experiment also carries the
temperature. Compare the arrival time of each with the first completed
read.

How the nodes interact
----------------------

.. figure:: network.svg
   :align: center
   :width: 100%
   :alt: The request crosses two Ethernet links to the server. The server can wait before returning the reading.

   Only the client and server exchange CoAP messages. Each request
   and answer crosses the switch once.

At 1 s the client asks for ``/sensors/temp``. It repeats the request
at 4 s. The two links each add 0.5 ms of propagation in either
direction. Even an immediate answer has to travel out and back.
Four link crossings account for 2 ms before transmission and
switching time.

In ``Immediate`` the server puts the answer in its acknowledgement
(ACK). In ``Delayed`` the first ACK is empty. The later value travels
in a new confirmable message, so the client must acknowledge it.
Only the server's :par:`responseDelay` differs between runs.
The sensor reads the value when the request arrives, even in the
delayed run. The half second models the wait to send that value.

.. figure:: response.svg
   :alt: The quick exchange uses two messages. The delayed exchange uses four, with the value in the third message.
   :align: center
   :width: 100%

   The arrows show the first exchange in each run. Times are measured
   from the client's GET. The half-second wait is shortened.

Results
-------

Which packet completes the read?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Look at the client's receive vector first. In ``Immediate`` the
first 28-byte reply and the first latency sample share a timestamp.
In ``Delayed`` there are two arrivals per read. Count the client's
outgoing ACKs as well as its GETs when reading the send column.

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

The :download:`showcase configuration <../omnetpp.ini>` extends
:download:`the CoAP example </examples/coap/omnetpp.ini>`. See
:doc:`/users-guide/ch-coap` for the message IDs and tokens.

Change the wait without changing the exchange
---------------------------------------------

From the same directory, shorten :par:`responseDelay` to 100 ms.

.. code-block:: bash

   miot --release -u Cmdenv -c Delayed -r 0 --result-dir="$out/short" \
       '--*.server.app[0].responseDelay=100ms'

The first empty ACK still arrives at 1.00202416 s. The answer now
arrives at **1.10202576 s**, exactly 400 ms earlier. Setting the delay
all the way to zero also changes the message sequence.
