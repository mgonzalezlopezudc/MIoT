Count reads, replies and retries in CoAP
========================================

:doc:`CoAP <ch-coap>`  ·  :doc:`Lab setup </README>`

Five GETs arrive at an unchanged resource. How many times will the
application report a completed read? Keep that prediction while you
change the experiment to send one GET and three updates.

A simulation needs both sides of the exchange and a resource to read.
Put :ned:`CoapClient` and :ned:`CoapServer` in the ``app[]`` slots
of two INET hosts. The server loads a resource table and listens on a
UDP port. The client selects the server, method and path. In these
settings from the :download:`example configurations
</examples/coap/omnetpp.ini>`, the client sends a non-confirmable GET
to port 5683 and listens for the reply on its own port, 16000.

.. code-block:: ini

   *.server.numApps = 1
   *.client.numApps = 1
   *.server.app[0].typename = "CoapServer"
   *.server.app[0].localPort = 5683
   *.server.app[0].resources = xmldoc("resources.xml")
   *.client.app[0].typename = "CoapClient"
   *.client.app[0].localPort = 16000
   *.client.app[0].peerAddress = "server"
   *.client.app[0].peerPort = 5683
   *.client.app[0].requestMethod = "GET"
   *.client.app[0].requestUri = "/sensors/temp"
   *.client.app[0].confirmable = false

Read a temperature
------------------

Run these commands from the MIoT root after sourcing ``setenv``.

.. code-block:: bash

   cd examples/coap
   miot --release -u Cmdenv -c NonConfirmable -r 0

The topology in :download:`CoapNetwork.ned </examples/coap/CoapNetwork.ned>`
connects the client and server through an Ethernet switch. A third host,
``updater``, stays idle in this run. The client sends five GET requests
at 1, 3, 5, 7 and 9 s. With no loss, expect five responses containing
the same value, because no host changes the resource during this run.

Find the temperature in :download:`resources.xml </examples/coap/resources.xml>`.
The server uses the path to look up this entry.

.. code-block:: xml

   <resource path="/sensors/temp" methods="GET,PUT" contentFormat="0"
             obs="true" maxAge="60" rt="temperature" if="sensor"
             title="Room Temperature">21C</resource>

The table supplies ``21C`` to each GET and permits a PUT to replace it.
Content format 0 identifies plain text, while ``maxAge`` gives the
freshness interval in seconds. A client may know it wants a temperature
without knowing the path. It can request
``/.well-known/core?rt=temperature`` to discover matching links. Run
``ResourceDiscovery`` and compare the returned path with this entry.

The :doc:`temperature showcase </showcases/coap/doc/index>` compares
the two response policies. The server reads the resource when it handles
the request. A positive :par:`responseDelay` postpones the answer,
leaving time for another client to update the value. The delayed answer
still contains the value read earlier. Its arrival time therefore need
not be the time at which the measurement was obtained.

Who retries a lost request?
---------------------------

Now set :par:`confirmable` on the client and consider a request whose
acknowledgement never arrives. The defaults choose its first timeout
between 2 and 3 s, double the interval after each retry and allow four
retransmissions. If the first timeout is 2.5 s, the first retry occurs
2.5 s after the original. The next interval is 5 s, so the second
retry occurs at 7.5 s, provided the exchange remains active.

``ConfirmableLoss`` gives each of the two outgoing host links a packet
error probability of 0.25. In run 0 the client completes five requests
and sends six packets, including one retransmission. Those counts
describe this run and delivery can differ under loss. Inspect
``requestFailed:count`` too. A different sequence can exhaust the retry
limit before an exchange completes.

Watch a resource change
-----------------------

In ``Observe`` the client expresses continuing interest with
:par:`observe` on one GET. The updater writes ``23C`` at 3, 6 and 9 s.
The server can send an update after each write without waiting for a
new GET. At ``client.app[0]``, distinguish the completed request from
the representations received through that observation.

* ``requestCompleted:count`` is **1** for the initial request.
* ``notificationReceived:count`` is **4**. The first representation
  counts, followed by three notifications. This workload writes the
  same text three times, so four notifications do not imply four
  distinct temperatures.

Transfer a larger value
-----------------------

In ``Block2Download`` the client reads ``/large/manual`` with a
64-byte block preference at each endpoint. The 205-byte value needs
three full blocks and a final 13-byte block. Expect four GET messages
for one completed read. ``Block1Upload`` moves in the other direction,
sending firmware in three PUT messages. A request tag helps the server
distinguish uploads. ``ObserveBlockwise`` combines observation with
block transfer for successive image versions.

Compare ``packetSent:count`` with ``requestCompleted:count`` at
``client.app[0]``. With no losses the download gives four sends and
one completion. A smaller block size requires more requests for the same
value, while the number of completed reads remains one.

Use a protected association
---------------------------

From the repository root, try the same resource over modeled Datagram
Transport Layer Security (DTLS).

.. code-block:: bash

   cd examples/coapdtls
   miot --release -u Cmdenv -c PskBasic -r 0

The ``coaps://server:5684/sensors/temp`` URI selects the protected
service. One association carries three reads. Check
``client.app[0].dtls`` for establishment and ``client.app[0].coap``
for completions. ``CertificateMutualAuth`` changes the authentication
profile and sends two PUTs to ``/actuators/log``. To isolate transport
costs, use the :doc:`DTLS examples <lab-dtls>`. For the response matching
code, see :doc:`/developers-guide/ch-coap`.
