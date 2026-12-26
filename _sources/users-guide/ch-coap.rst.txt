Constrained Application Protocol (CoAP)
=======================================

.. figure:: figures/landscapes/coap.png
   :alt: A green light confirms that the orchard sensor received the request. The controller’s display is still blank.
   :align: center
   :width: 100%

Two milliseconds after a controller asks for the temperature,
the sensor replies. A hundred milliseconds later the display is
still blank. Should the controller ask again?

If the reply was an empty acknowledgement, the sensor has said
only “I got your request.” The controller can stop repeating the
request while the sensor finishes the measurement. It still has
to wait for the temperature.

The **Constrained Application Protocol (CoAP)** lets a client read
or change a named item on a server. On a lossy link, it helps to
track two events separately. Did the message arrive? Did the
client get an answer?

What travels in a GET?
----------------------

The client chooses a **method**, the operation it wants the server
to perform. GET asks for the current value. PUT supplies a new value.
The same device can play both roles. A controller might read the
temperature as a client and make its own settings available as a server.

Consider the address ``coap://server:5683/sensors/temp``. The client
uses the host name and port to reach the server. It sends a GET with
two Uri-Path options, ``sensors`` and ``temp``. Together they select
a **resource**, the item the server makes available at that path.

The reply can carry a code such as ``2.05 Content``, a Content-Format
option identifying plain text and the three bytes ``21C``. These bytes
are a **representation** of the resource. A PUT can replace that
representation. A GET for a missing resource can instead return
``4.04 Not Found``. A prompt reply by itself says little about
whether the client obtained a usable temperature.

The User Datagram Protocol (UDP) binding in `RFC 7252 <https://www.rfc-editor.org/rfc/rfc7252.html#section-3>`__
starts each message with four bytes. The header carries the version,
message type, token length, code and a 16-bit message ID. The
**token** is a label the client chooses so it can recognize the answer.
**Options** carry details such as the path and the format of the data.
When there is a payload, a byte with value ``0xFF`` marks its beginning.

For example, the GET in the :doc:`delayed reply experiment
</showcases/coap/doc/index>` takes **25 bytes**. MIoT chooses an
eight-byte token. Each path segment needs one option header byte
here. Add 4 + 8 + (1 + 7) + (1 + 4) for the header, token,
``sensors`` and ``temp``. The slashes separate the options in the
written address. The client sends no slash bytes and no request body.

When is an acknowledgement enough?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

A **confirmable** message (CON) asks the peer to acknowledge it. When
the value is ready, the sensor can include it in the acknowledgement
(ACK). This is a **piggybacked response**. If the sensor has to take a
measurement first, it can send an empty ACK and return the value later
in a **separate response**.

.. figure:: figures/coap-exchange.svg
   :alt: A server can return a temperature in its acknowledgement or acknowledge first and send the temperature later.
   :align: center
   :width: 100%

   Read down each panel. On the right the first packet back carries
   only the four-byte header. The sensor asks for an ACK of its own
   when it sends the temperature. This read takes four messages.

How does the client recognize a late answer?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The controller asks one sensor for temperature, then humidity.
The humidity reading arrives first. The controller knows where
to display it because the reply carries the token it chose for
the humidity request.

.. figure:: figures/coap-identifiers.svg
   :alt: The sensor acknowledges message 41. Token A7 connects message 87 to the original GET. The client acknowledges 87.
   :align: center
   :width: 100%

   Follow just the temperature request. The numbers and short token
   are illustrative. Each endpoint chooses its own message IDs.

* **Match the message.** The server acknowledges message **41**.
  The client stops its retry timer for 41. The empty ACK has no token
  and carries no answer, so the request stays open.
* **Match the answer.** The sensor replies with message **87** and
  echoes token **A7**. The client finds the request by the responding
  peer and token. It can now display the temperature and send an
  empty ACK for 87.

If the final ACK is lost, the sensor may repeat **87**. The client
can recognize the duplicate from that peer and acknowledge it again.
There was still only one measurement. A **non-confirmable** (NON)
GET also requests a value, but the message layer sends the GET once.

What if the value changes during the read?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

A client can put the Observe option in a GET. If the server accepts,
the first response supplies the current representation. Subsequent
**notifications** carry the same token. An Observe sequence value
helps the client recognize an older update that arrived late. A server
can combine rapid changes, so an observation need not provide a history
of every intermediate value. See `RFC 7641 <https://www.rfc-editor.org/rfc/rfc7641.html>`__.

How does a long response fit?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

A representation may take several request/response exchanges to
transfer. **Block2** divides a response body into numbered blocks.
For a 205-byte manual, the client retrieves three full
64-byte blocks and a final 13 bytes. Block numbers start at zero.
The More bit tells it whether to fetch another block.

.. figure:: figures/coap-blocks.svg
   :alt: The client retrieves bytes 0 through 204 with four GETs. Block 3 contains 13 bytes and clears the More bit.
   :align: center
   :width: 100%

   Each GET selects the next range. The last response clears the
   More bit. Only then does the client have the complete manual.

Suppose the sensor replaces the manual after block 1. Joining the
old first half to the new second half might give us a document that
never existed. An **entity tag (ETag)** labels a representation.
Comparing tags across blocks lets the client detect a change of
version and start over.

**Block1** divides a request body, for example a firmware upload.
The server can indicate that it is ready for the next piece with
``2.31 Continue``. The block options in
`RFC 7959 <https://www.rfc-editor.org/rfc/rfc7959.html>`__ describe
parts of an application body. A link can still split the datagram
carrying one block into :doc:`several frames <ch-6lowpan>`.

CoAP modeling in MIoT
---------------------

Put :ned:`CoapClient` and :ned:`CoapServer` in the ``app[]`` slots
of two INET hosts. The server selects a resource table and listens
on a UDP port. The client names that host and chooses a method and
path. These settings come from the :download:`example configurations
</examples/coap/omnetpp.ini>`.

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
~~~~~~~~~~~~~~~~~~

Run these commands from the MIoT root after sourcing ``setenv``.

.. code-block:: bash

   cd examples/coap
   miot --release -u Cmdenv -c NonConfirmable -r 0

In :download:`CoapNetwork.ned </examples/coap/CoapNetwork.ned>` a
client and a server connect to an Ethernet switch. A third host,
``updater``, stays idle in this run. The server listens on UDP port
5683. The client sends five GET requests, starting at 1 s and then
every two seconds.

Find the temperature in :download:`resources.xml </examples/coap/resources.xml>`.
The server uses the path to look up this entry.

.. code-block:: xml

   <resource path="/sensors/temp" methods="GET,PUT" contentFormat="0"
             obs="true" maxAge="60" rt="temperature" if="sensor"
             title="Room Temperature">21C</resource>

GET reads the value. PUT replaces it. Content format 0 identifies
plain text and ``maxAge`` gives the freshness interval in seconds.
An application that knows the resource type but lacks the path can
request ``/.well-known/core?rt=temperature``. Run ``ResourceDiscovery``
to see the server return matching links.

To see both response policies on these links, run the
:doc:`temperature showcase </showcases/coap/doc/index>`. The server
reads the resource when it handles the request. With a positive
:par:`responseDelay`, the server waits before sending that answer.
If another client writes a new temperature in the meantime, the
delayed response still carries the earlier value.

Who retries a lost request?
~~~~~~~~~~~~~~~~~~~~~~~~~~~

Set :par:`confirmable` on the client. The defaults choose the first
timeout between 2 and 3 s, double the interval after a retry and allow
four retransmissions. With a first timeout of 2.5 s, the first two
retries would occur 2.5 and 7.5 s after the original transmission
if the exchange remained active.

In ``ConfirmableLoss`` the two outgoing host links each have a packet
error probability of 0.25. For run 0, the client records five completed
requests, six packets sent and one retransmission. Look at
``requestFailed:count`` as well. A different sequence of losses can
exhaust the retry limit.

Watch a resource change
~~~~~~~~~~~~~~~~~~~~~~~

In ``Observe`` the client sets :par:`observe` on a single GET.
The server remembers the client's interest. At 3, 6 and 9 s the updater
writes ``23C`` to the same resource. Look at ``client.app[0]``.

* ``requestCompleted:count`` is **1** for the initial request.
* ``notificationReceived:count`` is **4**. The first representation
  counts, followed by three notifications. This workload writes the
  same text three times, so four notifications do not imply four
  distinct temperatures.

Transfer a larger value
~~~~~~~~~~~~~~~~~~~~~~~

In ``Block2Download`` the client asks for ``/large/manual``. Both
endpoints prefer 64-byte blocks. The client sends four GET messages
to complete **one** read. In ``Block1Upload`` the client sends the
firmware in three PUT messages. The request tag helps the server
distinguish uploads. ``ObserveBlockwise`` joins the two ideas by
observing an image and retrieving the rest of each version in blocks.

Compare ``packetSent:count`` with ``requestCompleted:count`` at
``client.app[0]``. With no losses, the download gives four sends
and one completion. Reducing the block size changes the first count.

Use a protected association
~~~~~~~~~~~~~~~~~~~~~~~~~~~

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
costs, use the :doc:`DTLS examples <ch-dtls>`. For the response matching
code, see :doc:`/developers-guide/ch-coap`.
