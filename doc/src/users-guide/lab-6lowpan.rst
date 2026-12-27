Reassemble a ping and route a reading
=====================================

:doc:`6LoWPAN <ch-6lowpan>`  ·  :doc:`Lab setup </README>`

Header compression saves bytes. Does it always save a transmission?
Start with a 1,280-byte ping and compare the number of frames. Then
look for a size at which the last few bytes force one more frame.

The MIoT stack places :ned:`LowpanLayer` in the radio interface below
:ned:`LowpanIpv6NetworkLayer`. When IPv6 selects a destination, the
adaptation layer chooses an encoding and plans the fragments for that
link. It must account for the actual MAC addresses. A short broadcast
address and a 64-bit unicast address leave different amounts of room
for data. The :doc:`fragment calculation <ch-6lowpan>` uses unicast frames from the
:doc:`short ping experiment </showcases/lowpan/doc/index>`.

Connect two radios
------------------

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
for a particular IPv6 next hop. The example provides both directions,
giving the first experiment a known link on which to study data transfer.

On this link the peer address ``a223456789abcdef`` corresponds to
the IPv6 next hop ``fe80::a023:4567:89ab:cdef`` on node 0. The
first byte changes from hexadecimal ``a2`` to ``a0``. In this
address format, forming the IPv6 interface identifier flips the
universal/local bit of the 64-bit radio address. Both ends know this
rule. The configured neighbor entry supplies the mapping before
the first ping. These runs do not measure address discovery.

The native link places stationary radios on a dedicated medium. When
the link needs serialized bytes, configure computed checksums so the
receiver can check those bytes. The older
:ned:`Ieee802154LowpanInterface` uses 48-bit aliases. Addressing and
interface choices matter when porting a network, so consult
:doc:`/INTEGRATION` for the compatibility details.

Send one echo request
---------------------

With MIoT active, start at the repository root.

.. code-block:: bash

   cd examples/lowpan
   miot --release -u Cmdenv -c General -r 0
   miot --release -u Cmdenv -c Uncompressed -r 0

The ping application supplies 1,232 bytes. Adding the eight-byte
ICMPv6 echo header and the 40-byte IPv6 header gives a 1,280-byte
request. The reply is the same size. Inspect the outgoing request at
``node[0].wlan[0].lowpan`` and its reassembly at
``node[1].wlan[0].lowpan``. The full IPv6 header occupies more space
on the link. At this packet size, will it require an additional frame?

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

Here the full header costs one extra frame. A different packet size
could leave both encodings with the same fragment count. With IPHC, the
receiver can infer parts of these link-local addresses
from the radio addresses. Changing :par:`headerCompression` to
``"none"`` carries the full header. The IPv6 MTU stays at 1,280 bytes.
Try a :doc:`64-byte echo payload </showcases/lowpan/doc/index>` to see
compression remove the need for fragmentation altogether.

The receiver must keep state while fragments arrive. By default it
allows 64 concurrent datagrams (:par:`maxReassemblyDatagrams`) and
131,008 reserved bytes (:par:`maxReassemblyBytes`). A new context
reserves the original datagram size, even before all its fragments
arrive. The default :par:`reassemblyTimeout` is 60 s, so an incomplete
packet may still occupy memory when a half-second run ends. An absent
reassembly count at that point alone does not identify a timeout.

Which part of the link do you want to study?
--------------------------------------------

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
-------------------------

In ``examples/lowpan`` run the following configurations.

.. code-block:: bash

   miot --release -u Cmdenv -f telemetry.ini -c Gateway -r 0
   miot --release -u Cmdenv -f secure.ini -c Associated -r 1

The first command combines CoAP reads with a publication on a fixed
link. The second first joins the PAN, then reads the same resource
over :doc:`modeled DTLS <ch-dtls>` using serialized simulation records
and raw radio frames. Association at ``management[0]`` gives a node
access to the PAN. DTLS establishment at ``node[0].app[0].dtls`` sets
up the protected application conversation. Check both counts when
tracing a read. A successful association alone says nothing about
whether DTLS establishment completed. To combine both workloads on
this managed link, follow :doc:`ch-reading-results`.

Route across two PANs
---------------------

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
Reassembly at each IP router means that a lost fragment can prevent
forwarding of the entire datagram, even if the remaining fragments
arrive. See :doc:`/developers-guide/ch-6lowpan` for the separate
mechanisms that can forward below IPv6.
