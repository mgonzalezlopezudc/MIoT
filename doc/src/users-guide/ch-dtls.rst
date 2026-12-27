Datagram Transport Layer Security (DTLS)
========================================

.. figure:: figures/landscapes/dtls.webp
   :figclass: chapter-scene
   :alt: A monitoring buoy and a coastal station exchange handshake messages across an inlet.
   :align: center
   :width: 100%

   **Across the inlet.** The station receives samples 7 and 9 from
   a buoy. Should it wait for sample 8 before displaying 9?

Move the thermometer to a buoy and imagine that anyone within radio
range can listen or transmit. The shore station needs to distinguish
a genuine reading from an altered one. Even a genuine reading can
arrive late, or go missing entirely. Which problems can the transport
solve for us?

**Datagram Transport Layer Security (DTLS)** lets two applications
exchange protected datagrams over an unreliable transport such as
the User Datagram Protocol (UDP). A real DTLS endpoint can check who
its peer is, keep the contents private and detect changes to a
datagram. Each datagram keeps its own boundaries. The station can
deliver sample 9 immediately. If the application needs every sample,
it has to arrange recovery itself.

.. important::

   MIoT simulates the exchanges and their cost. The model provides
   **no encryption or authentication**. Use fictitious data, including
   for the identities and keys in an experiment.

What survives the loss of a datagram?
-------------------------------------

In a full **handshake** the two peers agree on a protocol version
and how to protect their traffic. This creates the state for a
conversation, called an **association**. A **record** carries a piece of handshake traffic,
an alert or application data. Several records can belong to the same
association, each with a record number. In the following example a
single UDP datagram carries one application record. The receiver
removes the record overhead before passing the sample up.

A server can ask the client to echo a **cookie**, a value chosen by
the server. The returning value gives the server evidence that a
reply reached the client's address. Follow the first three arrows
below. This check costs a trip to the client and back before the
server sends the rest of its handshake.

.. figure:: figures/dtls-record.svg
   :alt: The DTLS peers establish one association and use it to carry a series of application datagrams over UDP.
   :align: center
   :width: 100%

   The ``Basic`` example uses DTLS 1.3. The diagram groups the
   server's handshake messages and omits acknowledgements and retries.
   The two samples reuse the same association.

The **ClientHello** offers the versions and options the sensor can
use. After the cookie exchange, the **ServerHello** reports the
server's selection. With a **pre-shared key (PSK)** the peers already
share a secret. A certificate profile can instead carry credentials
in the handshake. The **Finished** messages let real peers check
that they agree on the handshake. MIoT models the messages and
their sizes. A longer certificate can add transmissions before the
first sample even when the sample size stays fixed.

A peer often has several handshake messages to send before it expects
an answer. This group is a **flight**. A long message, for example a
certificate, can span several records. A receiver uses the handshake
message sequence number and fragment offsets to put the pieces back
together even when UDP delivers them out of order.

* **During setup**, the sender can retry missing handshake traffic.
  DTLS 1.3 acknowledgements can identify records that arrived so the
  sender can avoid repeating acknowledged pieces. DTLS 1.2 normally
  repeats a flight. See the flight examples in
  `RFC 9147, section 5.7 <https://www.rfc-editor.org/rfc/rfc9147.html#section-5.7>`__.
* **After setup**, losing sample 8 need not prevent delivery of
  sample 9. DTLS supplies no application retransmission. An application
  that needs an answer can run a protocol such as :doc:`CoAP <ch-coap>`
  inside the association.

Can a late sample still arrive?
-------------------------------

Protection also has to deal with an attacker replaying an old record.
The receiver must distinguish a duplicate from a delayed record that
it has not yet seen. Suppose it gets records **7, 9, 8, 9** in that
order. It can deliver 9 before 8 and accept 8 when it fills the gap.
It drops
the second copy of 9. A display that simply shows each arrival
would end up showing sample 8. Give the display a sample time or
sequence number so it can keep the newest measurement on screen.

.. figure:: figures/dtls-replay-example.svg
   :alt: Records arrive in the order 7, 9, 8, 9. The first three are delivered and the second 9 is dropped.
   :align: center
   :width: 100%

   Delivery order can differ from sample order even when duplicates are rejected.

The receiver keeps this history in a sliding **replay window**.
MIoT's default :par:`replayWindowSize` is 64. If 80 is the highest
record number accepted, the window covers 17 through 80. An unseen
17 can still pass this check. A late 16 falls outside. The example
assumes a single direction and **epoch**, the period using one set
of traffic keys. See
`RFC 9147, section 4.5.1 <https://www.rfc-editor.org/rfc/rfc9147.html#section-4.5.1>`__.

Now suppose the application retries a confirmable CoAP GET. DTLS
carries the repeated GET in a **new record**. The CoAP message ID
still identifies it as a retry. The two layers recognize different
kinds of duplicates.

How large can a sample be?
--------------------------

The **path maximum transmission unit (MTU)** is the smallest IP packet
limit along the route. Count the headers from the outside in. The
example below uses an IPv4 header without options, one UDP header
and a single unpadded application record. A **connection ID (CID)**
lets a peer recognize an association when the sender's address or
port changes. Including it consumes some of the record budget.

.. figure:: figures/record-space.svg
   :alt: IPv4 and UDP leave 800 bytes. A five-byte header, eight-byte CID, inner type and sixteen-byte tag leave 770 bytes.
   :align: center
   :width: 100%

   Start with the limit in A. In B, change just the ID length. The
   fields have been widened for readability. These lengths apply to
   the 1.3 record format selected in the example.

.. admonition:: Can the source send 775 bytes?

   The router allows 828 bytes. Subtract 20 for IPv4 and 8 for UDP.
   The remaining 800 bytes include a five-byte record header, one byte
   identifying the content and a 16-byte tag. In a real record the
   receiver uses the tag to check integrity. That leaves **778 bytes**.

   An eight-byte CID reduces the limit to **770 bytes**. The sample
   now exceeds it by five bytes. Splitting a large handshake message
   is a DTLS operation. Dividing this sample is up to the application.

So far the controller and sensor have addressed each other directly.
How would the sensor reach ten displays whose addresses it never learns?

Continue with :doc:`MQTT <ch-mqtt>` or test your predictions in
:doc:`lab-dtls`.
