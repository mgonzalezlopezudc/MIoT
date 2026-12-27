How 6TiSCH schedules a route
============================

.. figure:: figures/landscapes/sixtisch.webp
   :figclass: chapter-scene
   :alt: A path climbs through tea terraces past a series of solar-powered radios.
   :align: center
   :width: 100%

   **On the tea terraces.** A reading reaches a relay just after its
   turn to transmit. How long must it wait?

A route says *which neighbor* should forward a reading. A TSCH schedule
says *when and on which channel* those neighbors can exchange it.
**6TiSCH** brings IPv6 and TSCH together and supplies mechanisms for
managing those appointments. A route can exist while a packet waits for
the next cell, so a valid path alone does not guarantee a deadline.

.. figure:: figures/sixtisch-stack.svg
   :alt: A sender and parent exchange a 6P ADD request and response, then install complementary transmit and receive cells at slot offset 75 and channel offset 3.
   :align: center
   :width: 100%

   In the Adaptive example, the peers agree on a cell and install
   complementary roles. This appointment repeats in slotframe 2.

How does a station enter?
-------------------------

A scanning station can learn timing from an enhanced beacon and align
its slot clock. In an enrollment scenario, a **pledge** asks a join proxy
to relay a request to a registrar. The registrar supplies configuration
for the network. The pledge can then use its configured network context.
In the MIoT join example, this is a modeled exchange, not cryptographic
security. Message contents remain visible and deterministic markers stand
in for protection.

How is capacity added?
----------------------

An autonomous cell is derived from a receiver's identity, providing a
known initial rendezvous. A scheduling function can observe use and
request extra dedicated cells. The Minimal Scheduling Function (MSF)
uses the 6top Protocol (6P) for a pair of neighbors to agree on a change.
Both must install compatible transmit and receive cells. Negotiation
itself consumes frames and listening time. Capacity can later be removed.

In the routed example, RPL chooses the preferred parent while MSF obtains
cells for that neighbor. A new parent may require new cells. A failed old
neighbor may be unable to confirm removal of its old cells. The time
source and routing parent are separate configuration choices. See
`RFC 9033 <https://www.rfc-editor.org/rfc/rfc9033.html>`__ for MSF and
`RFC 8480 <https://www.rfc-editor.org/rfc/rfc8480.html>`__ for 6P.

From enrollment to the first reading
------------------------------------

Follow the example's pledge, proxy and registrar. First the pledge hears
a beacon from the named proxy and aligns its slot clock. This is
provisional synchronization, not yet proof that enrollment has succeeded.
It sends a CoAP POST using an autonomous cell. The proxy forwards the
request to the registrar and returns the response. The pledge checks the
modeled context, accepts the supplied key indices and completes enrollment.

Next the pledge requests a transmit cell with 6P ADD. The peer replies and
both update their own schedules. Only then does the enrollment application
send its first reading. A missing registrar response prevents that
progression. A beacon alone does not grant application access. The
experiment uses a single provisioned pledge and proxy, configured address
bindings and simulated protection markers. It cannot demonstrate selection
among several proxies or real cryptographic enrollment.

Where can a multihop reading wait?
----------------------------------

With three radio hops, each forwarding node receives, processes and queues
the reading for its own next transmit opportunity. A poor alignment of
cells can make a packet wait a full slotframe at each hop even if every
radio transmission succeeds. Additional cells offer more opportunities,
but their negotiation costs control traffic and the receivers must listen.

Try a three-hop thought experiment. Give each hop one cell in a
ten-slot cycle. The first hop uses slot 2, the second slot 5 and the
third slot 8. If each relay is ready by the next slot, a reading sent
in slot 2 can reach the root before the cycle ends. Swap the last two
cells. The second relay now receives in slot 8, after its slot 5 has
passed. It waits until slot 5 of the next cycle. Both designs reserve
exactly three cells. Their order changes the delay.

Which will matter more if the stations need to discover a time source
before they can transmit? Test your prediction in :doc:`lab-sixtisch`.
Then use :doc:`lab-energy` to put a price on the extra listening time.

We've been following a station that has a route to a parent. What if
the station is still looking for one? :doc:`ch-thread` follows a
different mesh protocol through that first exchange.
