When does the temperature arrive?
=================================

The client receives a packet just over 2 ms after asking for a
temperature. In one run it can display the value immediately. In the
other it must wait another half second. What was in that first packet?

How the nodes interact
----------------------

The client sends a confirmable GET for ``/sensors/temp`` at 1 s and
again at 4 s. The server and client each connect to the same switch
through a 100 Mbit/s Ethernet link with 0.5 ms propagation delay.
The third host on the switch stays idle.

In ``Immediate`` the server puts the answer in its acknowledgement.
In ``Delayed`` it sends an empty acknowledgement and waits 0.5 s before
sending the value in a new confirmable message. Now the client owes
the server an acknowledgement.

.. figure:: response.svg
   :alt: The quick exchange uses two messages. The delayed exchange uses four, with the value in the third message.
   :width: 100%

   The arrows show the first exchange in each run. Times are measured
   from the client's GET. The half-second wait is shortened.

Results
-------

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
Change :par:`responseDelay` to 100 ms and locate the first packet
that changes its arrival time.

The :download:`showcase configuration <../omnetpp.ini>` extends
:download:`the CoAP example </examples/coap/omnetpp.ini>`. See
:doc:`/users-guide/ch-coap` for the message IDs and tokens.
