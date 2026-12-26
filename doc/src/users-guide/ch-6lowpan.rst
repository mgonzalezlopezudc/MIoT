IPv6 over low-power radio (6LoWPAN)
===================================

.. figure:: figures/landscapes/6lowpan.png
   :alt: A river gauge sends a fragmented packet across two radio networks via a router at the footbridge.
   :align: center
   :width: 100%

A river gauge sends a 1,280-byte IPv6 packet. Its radio can carry
at most 127 bytes per frame, and some of that space already belongs
to the radio link. What does the router at the footbridge receive?

IPv6 expects the link to carry packets of at least 1,280 bytes.
**IPv6 over Low-Power Wireless Personal Area Networks (6LoWPAN)**
bridges that gap. Its adaptation layer leaves out header fields
the receiver can reconstruct and splits the packet across frames
when it still won't fit. At the footbridge the router puts the
pieces back together before sending the packet over the next link.

Which bytes have to travel?
---------------------------

The **maximum transmission unit (MTU)** is the largest packet the
interface offers to carry for the network layer. Below IPv6, the
medium access control (MAC) layer has to fit addressing, data and
a frame check sequence into each transmission. The adaptation layer
has two ways to make an IPv6 packet fit.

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
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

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

The eleven bytes after these headers still contain the original
MQTT-SN message. The receiver restores **40 + 8 + 11 = 59 bytes**
before delivery to IPv6. This is possible because the two interfaces
already share information about the link. For example, an address
that cannot be inferred may have to travel in full. The saving
depends on header values, even for identical application data.

Where does the next fragment start?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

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
position in the original packet. One missing range prevents delivery.
The basic fragmentation scheme in
`RFC 4944, section 5.3 <https://www.rfc-editor.org/rfc/rfc4944.html#section-5.3>`__
does not ask for that range again.

Who recovers a missing fragment?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Suppose the first frame arrives and the second is lost. A link
retry can still deliver the missing 16 bytes. If that fails, the
receiver holds the first 96 bytes until the incomplete datagram
expires or is discarded. The ping application gets no partial echo.

For a :doc:`confirmable CoAP message <ch-coap>` the sender may
eventually retry the whole message. The new datagram has to cross
the link again, including the bytes that succeeded the first time.
Using smaller CoAP blocks can reduce the amount repeated after
a loss, at the cost of more requests and responses. MIoT also has
a separate :doc:`selective recovery model </developers-guide/ch-6lowpan>`.
The basic ping example uses ordinary fragmentation.

6LoWPAN modeling in MIoT
------------------------

Use :ned:`LowpanIpv6NetworkLayer` for IPv6 and a radio interface
containing :ned:`LowpanLayer` for adaptation. The latter chooses the
header encoding and plans fragments for the selected destination.
A short broadcast address and a 64-bit unicast address use different
amounts of space. The calculation above applies to the unicast frames
in the :doc:`short ping experiment </showcases/lowpan/doc/index>`.

Connect two radios
~~~~~~~~~~~~~~~~~~

:download:`link.inc </examples/lowpan/link.inc>` contains the common
settings. For a fixed pair, start with these choices.

.. code-block:: ini

   *.node[*].hasIpv4 = false
   *.node[*].hasIpv6 = true
   *.node[*].ipv6.typename = "LowpanIpv6NetworkLayer"
   *.node[*].numWlanInterfaces = 1
   *.node[*].wlan[0].typename = "Ieee802154NativeLowpanInterface"
   *.node[*].wlan[0].linkDomainModule = "^.^.domain"

A **personal area network (PAN)** groups the interfaces that share
the link. The ``domain`` module gives this PAN the identifier 4660.
A ``peer`` entry assigns an interface its native radio address.
A ``neighbor`` entry tells that interface which radio address to use
for a particular IPv6 next hop. The example provides both directions.

On this link the peer address ``a223456789abcdef`` corresponds to
the IPv6 next hop ``fe80::a023:4567:89ab:cdef`` on node 0. The
first byte changes from hexadecimal ``a2`` to ``a0``. In this
address format, forming the IPv6 interface identifier flips the
universal/local bit of the 64-bit radio address. Both ends know this
rule. The configured neighbor entry supplies the mapping before
the first ping. These runs do not measure address discovery.

The native link uses stationary radios on a dedicated medium. Use
computed checksums when the link needs serialized bytes. The older
:ned:`Ieee802154LowpanInterface` uses 48-bit aliases.
See :doc:`/INTEGRATION` before porting a network.

Send one echo request
~~~~~~~~~~~~~~~~~~~~~

With MIoT active, start at the repository root.

.. code-block:: bash

   cd examples/lowpan
   miot --release -u Cmdenv -c General -r 0
   miot --release -u Cmdenv -c Uncompressed -r 0

The ping application supplies 1,232 bytes. The eight-byte ICMPv6
echo header and the 40-byte IPv6 header bring the total to 1,280.
The reply has the same size. Look first at ``node[0].wlan[0].lowpan``
for the outgoing request and then at ``node[1].wlan[0].lowpan`` for
its reassembly.

.. list-table:: One echo request, run 0
   :header-rows: 1

   * - Configuration
     - Header on the link
     - Fragments sent by node 0
     - Reassemblies on node 1
   * - General
     - IP header compression (IPHC)
     - 13
     - 1
   * - Uncompressed
     - Full IPv6 header
     - 14
     - 1

With IPHC, the receiver can infer parts of these link-local addresses
from the radio addresses. Changing :par:`headerCompression` to
``"none"`` carries the full header. The IPv6 MTU stays at 1,280 bytes.
Try a :doc:`64-byte echo payload </showcases/lowpan/doc/index>` to see
compression remove the need for fragmentation altogether.

At the receiver :par:`maxReassemblyDatagrams` defaults to 64 and
:par:`maxReassemblyBytes` to 131,008 bytes. A new context reserves
the entire original datagram size. The default :par:`reassemblyTimeout`
is 60 s. A half-second run can therefore end with incomplete packets
still held in memory.

Which part of the link do you want to study?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

* ``General`` starts with fixed peers. Use it to compare compression
  and packet sizes without a network joining procedure.
* ``Managed`` sends data through the IEEE 802.15.4 MAC service on a
  configured PAN. ``Associated`` first runs a scan and association.
  The ping starts at 200 ms in that configuration. For the individual
  management exchanges, see :doc:`ch-ieee802154`.
* In ``Expired`` the bridge allows only 3 ms for delivery. Compare
  ``fragmentSent:count`` with ``nativeFrameTransmissionFailed:count``
  and the peer's ``fragmentReceived:count``. A fragment can leave the
  adaptation layer and still fail before reaching the receiver.

Carry application traffic
~~~~~~~~~~~~~~~~~~~~~~~~~

In ``examples/lowpan`` run the following configurations.

.. code-block:: bash

   miot --release -u Cmdenv -f telemetry.ini -c Gateway -r 0
   miot --release -u Cmdenv -f secure.ini -c Associated -r 1

The first command combines CoAP reads with a publication on a fixed
link. The second joins the PAN and reads the same resource
over :doc:`modeled DTLS <ch-dtls>`. It uses serialized simulation
records and raw radio frames. Compare the number of associations at
``management[0]`` with the establishment count at
``node[0].app[0].dtls``. One gives access to the PAN. The other sets up
the conversation between the applications. To combine both workloads
on this managed link, follow :doc:`ch-reading-results`.

Route across two PANs
~~~~~~~~~~~~~~~~~~~~~

Run ``miot --release -u Cmdenv -f route.ini -c General -r 0`` from the
same directory. This time a UDP source sends 1,232 bytes from node 0
to node 2. The two PANs have separate radio media. Only node 1 has
an interface on both. :download:`route.xml </examples/lowpan/route.xml>`
supplies addresses and routes.

.. figure:: figures/lowpan-route.svg
   :alt: A router reassembles fourteen incoming fragments into one IPv6 datagram and fragments it again for a second radio network.
   :align: center
   :width: 100%

   Follow node 1 across the figure. It receives on PAN 4660 and
   transmits on PAN 9029. Both links happen to use the same fragment
   count in this configuration.

Node 1 reassembles 14 fragments on ``wlan[0]``. IPv6 decrements the
Hop Limit and selects ``wlan[1]``. The next link carries 14 new
fragments. Node 2 records one reception at its UDP sink. This is
**route-over** forwarding. It crosses the IP layer at the router.
See :doc:`/developers-guide/ch-6lowpan` for the separate mechanisms
that can forward below IPv6.
