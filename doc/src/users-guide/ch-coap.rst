Constrained Application Protocol (CoAP)
=======================================

.. figure:: figures/landscapes/coap.webp
   :figclass: chapter-scene
   :alt: A green light confirms that the orchard sensor received the request. The controller’s display is still blank.
   :align: center
   :width: 100%

   **In the orchard.** The light on the controller comes on, yet the
   display stays blank. What did the sensor confirm?

The orchard sensor and the greenhouse probe have the same problem.
A measurement may take longer than the controller is willing to wait
before trying again. A quick receipt lets the controller put its
retry timer away while the sensor finishes the job.

The **Constrained Application Protocol (CoAP)** gives the controller
a way to read or change a named resource on the sensor. Its message
layer can confirm receipt independently of the application response.
On a lossy link the distinction lets the controller stop
retransmitting a request without mistaking an acknowledgement for its
answer. We will follow a read first, then see how repeated updates and
larger values change the exchange.

What travels in a GET?
----------------------

The controller acts as a **client** and initiates a request. The sensor
acts as a **server**, receiving the request and responding. The client
chooses a **method**, the operation it wants the server to perform.
GET asks for the current value. PUT supplies a new value.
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

.. figure:: figures/coap-get-bytes.svg
   :alt: A 25-byte GET has a 4-byte header, 8-byte token, 8-byte sensors option and 5-byte temp option.
   :align: center
   :width: 100%

   The option sizes include one header byte for each path segment.

When is an acknowledgement enough?
----------------------------------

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
--------------------------------------------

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

Suppose the client receives the temperature in message **87**, but
its ACK is lost. The server has no confirmation and may repeat 87.
The client already has the answer, so it recognizes the duplicate
from that peer and acknowledges it again. There was still only one
measurement. A **non-confirmable** (NON)
GET also requests a value, but the message layer sends the GET once.

What if the value changes during the read?
------------------------------------------

Polling with repeated GETs is one way to watch the greenhouse, but it
can waste exchanges when the value changes infrequently. As an
alternative, a client can put the Observe option in a GET. If the
server accepts, the first response supplies the current representation. Subsequent
**notifications** carry the same token. An Observe sequence value
helps the client recognize an older update that arrived late. A server
can combine rapid changes, so an observation need not provide a history
of every intermediate value. See `RFC 7641 <https://www.rfc-editor.org/rfc/rfc7641.html>`__.

How does a long response fit?
-----------------------------

A small temperature fits comfortably in one response. A device manual
may take several exchanges. **Block2** divides a response body into
numbered blocks.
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
version and start over. The tag is useful because block numbers alone
identify positions but leave the representation version unknown.

**Block1** divides a request body, for example a firmware upload.
The server can indicate that it is ready for the next piece with
``2.31 Continue``. The block options in
`RFC 7959 <https://www.rfc-editor.org/rfc/rfc7959.html>`__ describe
parts of an application body. A link can still split the datagram
carrying one block into :doc:`several frames <ch-6lowpan>`.

A request can finish after several messages. Now consider a different
problem. How can the controller tell who sent the reply or whether
anyone changed it in transit?

Continue with :doc:`DTLS <ch-dtls>` or test your predictions in
:doc:`lab-coap`.
