How much room is left for a sample?
===================================

A router forwards IPv4 packets up to 828 bytes toward the server.
Could the client send a 775-byte sample in one DTLS record? The answer
depends on whether the peers negotiated a connection ID.

How the nodes interact
----------------------

The :download:`network </examples/dtls/DtlsRoutedNetwork.ned>` has
a client, a router and a server. Only the router's outgoing interface
toward the server has the 828-byte maximum transmission unit (MTU).
The peers use heartbeat probes to find how much data the path can
carry. The router can report that a probe was too large.

Both configurations send 128-byte samples every 500 ms. In ``WithId``
each peer supplies an eight-byte connection ID that the other peer
includes in its outgoing records. ``WithoutId`` disables that option.

.. figure:: budget.svg
   :alt: From an 828-byte IP packet subtract 28 bytes for IPv4 and UDP. The record leaves either 778 or 770 bytes for a sample.
   :width: 100%

   Client to server in DTLS 1.3. The application limit is the space
   left after subtracting the IP, UDP and DTLS overhead.

Results
-------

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
and ``server.app[0].dtls`` for delivered samples.

The :download:`showcase configuration <../omnetpp.ini>` builds on
:download:`PathMtu </examples/dtls/omnetpp.ini>`. See
:doc:`/users-guide/ch-dtls` for version 1.2 and processing costs.
