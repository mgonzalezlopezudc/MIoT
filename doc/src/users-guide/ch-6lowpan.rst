IPv6 over low-power radio (6LoWPAN)
===================================

.. figure:: figures/landscapes/6lowpan.webp
   :figclass: chapter-scene
   :alt: A river gauge sends a fragmented packet across two radio networks via a router at the footbridge.
   :align: center
   :width: 100%

   **At the footbridge.** A river gauge sends a packet through a router.
   Which parts must the router receive before it can forward the reading?

The preceding chapter joined a sensor to an IEEE 802.15.4 PAN and sent
a small payload directly through its MAC. Now imagine a river gauge on
such a link that needs to send a 1,280-byte IPv6 packet. A radio frame
holds at most 127 bytes, including link overhead. Even an otherwise
empty frame cannot hold the packet. What reaches the router at the
footbridge?

IPv6 expects the link to carry packets of at least 1,280 bytes.
**IPv6 over Low-Power Wireless Personal Area Networks (6LoWPAN)**
bridges that gap. Its adaptation layer leaves out header fields
the receiver can reconstruct and splits the packet across frames
when it still won't fit. At the footbridge the router puts the
pieces back together before sending the packet over the next link.
IPv6 sees a packet, while the radio sees a sequence of smaller frames.
The adaptation layer translates between those views.

Which bytes have to travel?
---------------------------

The **maximum transmission unit (MTU)** is the largest packet the
interface offers to carry for the network layer. Below IPv6, the
medium access control (MAC) layer has to fit addressing, data and
a frame check sequence into each transmission. That leaves less than
127 bytes for the packet in each frame. The adaptation layer uses two
complementary techniques.

1. With **IP header compression (IPHC)** the sender leaves out
   information that the receiver can reconstruct. A link-local IPv6
   address has a familiar prefix. If its remaining bits follow from
   the radio address, the sender can omit them too. A small field
   tells the receiver which rule to apply.
2. With **fragmentation** the sender places successive parts of one
   datagram in separate frames. The receiver combines these parts
   before handing the result to IPv6. A short packet may need
   compression alone. A long packet often needs both operations.

A **dispatch** identifies the format at the front of the 6LoWPAN
payload. For example, ``0x41`` announces an uncompressed IPv6 header.
In an IPHC packet, the first bits identify the compressed format
and the following fields describe what was omitted. A global prefix
can also be represented by a shared **context**, an agreement about
which prefix a number stands for. The receiver must have the matching
context. See `RFC 6282 <https://www.rfc-editor.org/rfc/rfc6282.html>`__.

How can a receiver recover 48 header bytes from nine?
-----------------------------------------------------

Take the :ref:`temperature publication <reading-on-the-radio>`.
The sender needs 40 bytes for the IPv6 header and eight for UDP
before compression. In ``AssociatedGateway``, run 1, the receiver
gets just nine header bytes.

* **Two bytes of IPHC.** The flags say that the traffic class and
  flow label are zero, the Hop Limit is 64 and both addresses can
  be derived from the link. The packet size determines the payload
  length. A flag tells the receiver that the next header also uses
  compression.
* **Seven bytes for UDP.** The first byte identifies the UDP
  encoding and tells the receiver which fields follow. Both port
  numbers are 1884 and travel in full, two bytes each. The checksum
  uses two more bytes. The receiver can work out the UDP length.

.. figure:: figures/lowpan-header-compression.svg
   :alt: IPv6 and UDP headers of 48 bytes become two bytes of IPHC and seven bytes of UDP encoding. The 11-byte message follows in both views.
   :align: center
   :width: 100%

   The receiver uses the encoding and link information to restore
   the omitted fields. The application message remains unchanged.

The eleven bytes after these headers still contain the original
MQTT-SN message. The receiver restores **40 + 8 + 11 = 59 bytes**
before delivery to IPv6. This is possible because the two interfaces
already share information about the link. The saving depends on header
values, even for identical application data. For example, if the
destination address cannot be reconstructed at the receiver, the
sender must include more address information.

Where does the next fragment start?
-----------------------------------

Consider a ping with 64 bytes of echo data. Add the eight-byte
ICMPv6 echo header and 40-byte IPv6 header. The original datagram
has **112 bytes**. Sending the full header also requires the dispatch
byte. The choice of link addresses now matters.

.. figure:: figures/frame-budget.svg
   :alt: A 127-byte frame leaves 104 bytes. The first fragment covers twelve groups of eight original bytes. Two groups remain.
   :align: center
   :width: 100%

   A counts bytes inside one frame with extended unicast addresses.
   B counts groups of eight in the original IPv6 datagram. Group
   numbers begin at zero.

.. admonition:: Why the second fragment says 12

   * The MAC header uses 21 bytes and the check sequence uses two.
     Each frame has **104 bytes** left.
   * In the first frame the fragment header uses four bytes. Subtract
     one more for the dispatch and 99 remain. The next offset must
     be a multiple of eight bytes. The sender takes **96 bytes**.
   * The second header has an extra byte for the offset. Its value
     is 96 / 8 = **12**. The second frame carries the remaining
     112 − 96 = **16 bytes** after that five-byte header.

The receiver uses the datagram size and a **tag** shared by the
fragments, together with the link addresses, to keep simultaneous
datagrams apart. Even with compression the offset describes a
position in the original packet. One missing range prevents delivery
because IPv6 needs the complete reassembled datagram.
The basic fragmentation scheme in
`RFC 4944, section 5.3 <https://www.rfc-editor.org/rfc/rfc4944.html#section-5.3>`__
does not ask for that range again.

Who recovers a missing fragment?
--------------------------------

Suppose the first frame arrives and the second is lost. A link
retry can still deliver the missing 16 bytes. If that fails, the
receiver holds the first 96 bytes until the incomplete datagram
expires or is discarded. The ping application gets no partial echo.

For a :doc:`confirmable CoAP message <ch-coap>` the sender may
eventually retry the whole message. The new datagram has to cross
the link again, including the bytes that succeeded the first time.
Using smaller CoAP blocks can reduce the amount repeated after
a loss, at the cost of more requests and responses. The link retry,
adaptation-layer reassembly and application retry have different
scopes. A retry at one layer alone cannot establish that the message
reached the application. MIoT also has
a separate :doc:`selective recovery model </developers-guide/ch-6lowpan>`.
The basic ping example uses ordinary fragmentation.

What if a reader only needs a name from a luggage tag passing on a
conveyor? A complete IP path would be more than this exchange needs.

Continue with :doc:`Bluetooth Low Energy <ch-ble>` or test your predictions in
:doc:`lab-6lowpan`.
