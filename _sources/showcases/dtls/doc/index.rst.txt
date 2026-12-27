How much room is left for a sample?
===================================

A sensor may be able to send a sample over a path until a change in
record overhead leaves too little room for it. A DTLS **record** wraps
the sample with information the receiver uses to process it. An optional
connection ID occupies part of that record and helps identify an
association when an address changes.

Could a 775-byte reading still fit if each record carried an
eight-byte connection ID? Work out the two limits, then compare them
with the limits the client discovers. The experiment sends 128-byte
samples. The 775-byte case is a calculation.

How the nodes interact
----------------------

.. figure:: network.svg
   :align: center
   :width: 100%
   :alt: The router limits packets heading toward the server to 828 bytes. The reverse route is measured separately.

   Follow a probe from left to right. The router can report that it
   cannot forward a packet of that size.

In :download:`DtlsRoutedNetwork </examples/dtls/DtlsRoutedNetwork.ned>`
only the router interface toward the server has a maximum transmission
unit (MTU) of 828 bytes. The client starts with a provisional UDP
payload limit of 512 bytes. A **heartbeat probe** is a test
datagram padded to a chosen size. A reply shows that a datagram
that large reached the server. The client can try a larger size
without risking an application sample. A matching IPv4 error can
reveal the bottleneck.

Both configurations send 128-byte samples every 500 ms over modeled
DTLS 1.3. In ``WithId`` each peer supplies an eight-byte identifier
that the other includes in outgoing records. ``WithoutId`` disables
this option. The ID lets a receiver recognize the association after
an address change. Here both addresses stay fixed.

.. figure:: budget.svg
   :alt: From an 828-byte IP packet subtract 28 bytes for IPv4 and UDP. The record leaves either 778 or 770 bytes for a sample.
   :align: center
   :width: 100%

   Client to server in DTLS 1.3. The application limit is the space
   left after subtracting the IP, UDP and DTLS overhead.

Run the experiment
------------------

Start at the MIoT root with the environment active. Save the event
output because the limit changes during discovery.

.. code-block:: bash

   cd showcases/dtls
   out=$(mktemp -d)
   for c in WithoutId WithId; do
       miot --release -u Cmdenv -c "$c" -r 0 --result-dir="$out" \
           > "$out/$c.log"
       grep 'maximum application datagram' "$out/$c.log"
   done
   opp_scavetool query -l -T s \
       -f 'name =~ "recordOverhead:mean" OR name =~ "packetReceived:count"' \
       "$out"/*.sca

In these runs association 1 is the client. Check the preceding event's
module name in the log. The server probes in the reverse direction
and reports a different limit. Use ``client.app[0].dtls`` for overhead
and ``server.app[0].dtls`` for delivered samples. Both runs should
deliver 20 samples because 128 bytes fits even the initial budget.

The :download:`showcase configuration <../omnetpp.ini>` builds on
:download:`PathMtu </examples/dtls/omnetpp.ini>`. See
:doc:`/users-guide/lab-dtls` for version 1.2 and processing costs.

Results
-------

How does the limit change during discovery?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. figure:: limits.svg
   :align: center
   :width: 100%
   :alt: Client limits rise from 490 to 778 bytes without a CID and from 482 to 770 bytes with one.

   Read the updates in order. The horizontal axis counts reported
   changes. It does not measure elapsed time.

After two 128-byte increases, the client with an ID can send 738
bytes. One more full increase would exceed the router's limit. The
last update adds just 32 bytes. Both series end with the same UDP
budget.

.. list-table:: Confirmed client limits and server deliveries in ten seconds, run 0
   :header-rows: 1

   * - Configuration
     - UDP payload limit (B)
     - Record overhead (B)
     - Application limit (B)
     - Samples received
   * - WithoutId
     - 800
     - 22
     - 778
     - 20
   * - WithId
     - 800
     - 30
     - 770
     - 20

The client subtracts 20 bytes for IPv4 and eight for UDP. Without an
ID the remaining 800 bytes can carry 778 application bytes. Adding the
ID leaves **770 bytes**. A 775-byte sample would fit only in the first
case after confirmation. The runs measure the limits using probes.
Their actual 128-byte samples fit in both cases.


Adding the reported overhead to each client limit gives UDP budgets of
512, 640, 768 and 800 bytes in both runs. A source choosing its datagram
size at startup would see only the first limit.
