IPv6 over low-power radio (6LoWPAN)
===================================

.. figure:: figures/lowpan-route.svg
   :alt: A router reassembles fourteen incoming fragments into one IPv6 datagram and fragments it again for a second radio network.
   :width: 100%

A radio frame can carry at most 127 bytes here, including its link
header and frame check sequence. How does a 1,280-byte IPv6 datagram
get through?

**6LoWPAN** adapts IPv6 to low-power wireless personal area networks.
It can omit header fields the receiver can reconstruct, then divide a
datagram into fragments if it still needs several frames. IPv6 sees
the complete datagram at the receiving interface.

Send one echo request
---------------------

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
for a particular IPv6 next hop. The example provides both directions.

The native link uses stationary radios on a dedicated medium. Use
computed checksums for the traffic you send when the link needs
serialized bytes. The older :ned:`Ieee802154LowpanInterface` uses
48-bit aliases. See :doc:`/INTEGRATION` before porting a network.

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
link. The second joins the PAN and reads the same resource
over :doc:`modeled DTLS <ch-dtls>`. It uses serialized simulation
records and raw radio frames. Compare the number of associations at
``management[0]`` with the establishment count at
``node[0].app[0].dtls``. One gives access to the PAN. The other sets up
the conversation between the applications. To combine both workloads
on this managed link, follow :doc:`ch-reading-results`.

Route across two PANs
---------------------

Run ``miot --release -u Cmdenv -f route.ini -c General -r 0`` from the
same directory. This time a UDP source sends 1,232 bytes from node 0
to node 2. The two PANs have separate radio media. Only node 1 has
an interface on both. :download:`route.xml </examples/lowpan/route.xml>`
supplies addresses and routes.

Node 1 reassembles 14 fragments on ``wlan[0]``. IPv6 decrements the
Hop Limit and selects ``wlan[1]``. The next link carries 14 new
fragments. Node 2 records one reception at its UDP sink. This is
**route-over** forwarding. It crosses the IP layer at the router.
See :doc:`/developers-guide/ch-6lowpan` for the separate mechanisms
that can forward below IPv6.
