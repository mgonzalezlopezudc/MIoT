How RPL chooses a path to the gateway
=====================================

.. figure:: figures/landscapes/rpl.webp
   :figclass: chapter-scene
   :alt: Two relay stations on opposite banks give a sensor two routes to the hilltop gateway.
   :align: center
   :width: 100%

   **Up the valley.** The sensor hears both relays. What would make it
   switch from one bank to the other?

A sensor beyond the gateway's radio range can send through a relay. If
that relay fails, another neighbor may provide a path. **RPL**, the IPv6
Routing Protocol for Low-Power and Lossy Networks, organizes routers
around a root, often the gateway. It makes a routing decision. The radio
still has to deliver each individual hop.

.. figure:: figures/rpl-paths.svg
   :alt: A sensor reaches a gateway via either relay A or relay B. The link to A fails and the sensor switches to B.
   :align: center
   :width: 100%

   In the diamond, a working route needs both a usable first hop and a
   relay with a path to the gateway.

How does a sensor choose a parent?
----------------------------------

Routers advertise a destination-oriented directed acyclic graph, or
**DODAG**. Its root has the lowest **rank**. A node selects a preferred
parent closer to the root according to an objective function, which
combines advertised information with its own view of the link. A reading
then travels toward the root one parent at a time. Rank orders the graph.
It is not necessarily a physical distance or a direct measure of latency.
The objective can retain a usable parent to avoid switching on every small
change in link quality.

Picture a root that advertises rank 128. Two neighboring relays
advertise rank 256. A sensor farther out hears both advertisements
in **DODAG Information Objects (DIOs)**. Which neighbor should it
choose? A tie in advertised rank says nothing about the reliability
of the last hop to the sensor. An objective function can also consider
the cost of reaching each neighbor. For example, a link requiring two
transmission attempts on average costs more radio time than one that
succeeds on the first attempt, all else being equal.

A brief change in cost need not justify a route change. With
**hysteresis** the new route has to improve on the old one by a margin
before the node switches. In :doc:`lab-rpl`, separate two events in the
logs. A missed acknowledgement tells the sensor something about its
current link. Changing parent tells us it found an alternative.

Follow a repair in the diamond
------------------------------

Suppose the sensor has selected A. Each reading travels sensor → A →
gateway. The sensor also hears advertisements from B, whose own path
leads to the gateway. When the sensor stops getting acknowledgements from
A, its link estimate changes. A different usable candidate can become the
preferred parent. Subsequent readings go sensor → B → gateway.

There are two clocks in this story. One measures how quickly routing
changes its choice. The other measures when a reading offered after the
fault actually arrives. A sensor that reports every 250 ms may switch
parents quickly but wait for the next measurement before an observer can
see a successful post-fault delivery. Conversely, seeing a parent change
without a later arrival leaves open whether the new path works end to end.
The lab's monitor records the relay traversed and the reading's identity,
so it can distinguish these events.

What information moves downward?
--------------------------------

Upward routes alone give the gateway no directions for sending a
request back. Nodes use **Destination Advertisement Objects (DAOs)**
to advertise destinations. Consider a chain of a root, two relays
and a sensor. In **storing mode** the sensor advertises its destination
upward. Each relay installs a route that points back toward the sensor
and sends a new advertisement toward its own parent. Each relay looks
up the destination of a request from the root. If the sensor
changes parent, the affected downward state must change too.

In **non-storing mode** the root learns parent relationships. It sends a
request with a list of hops in a routing header. Each relay advances the
list until the packet reaches the sensor. An incomplete parent chain
prevents the root from constructing a usable route. The reply can follow
preferred parents upward. Neither mode removes the need for the links to
work, and each extra header or fragmentation step can affect the radio
traffic described in :doc:`ch-6lowpan`.

RPL's graph and repairs are specified in `RFC 6550 <https://www.rfc-editor.org/rfc/rfc6550.html>`__.
A route does not reserve radio capacity. Continue to :doc:`ch-sixtisch`
to see how a schedule and a path interact.
