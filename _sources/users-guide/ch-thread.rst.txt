How a Thread child finds a router
=================================

.. figure:: figures/landscapes/thread.webp
   :figclass: chapter-scene
   :alt: A small sensor on a garden wall faces a router on the porch.
   :align: center
   :width: 100%

   **At the garden gate.** The sensor has asked twice for a router.
   Which request did the router answer?

A small device may depend on a nearby router to participate in a mesh.
Before relying on that router it must find one. Thread uses IPv6 over
IEEE 802.15.4. Its parent discovery is distinct from the RPL and TSCH
mechanisms described in the preceding chapters.

.. figure:: figures/thread-discovery.svg
   :alt: The child starts search A and then B. A delayed response echoes A during search B and is rejected. A hypothetical response echoing B is marked as not sent in the example.
   :align: center
   :width: 100%

   The delayed response belongs to search A, even though it arrives
   during search B. A matching response for B is shown as a hypothetical
   comparison. The example Leader does not send it.

Why include a challenge?
------------------------

Thread devices use **Mesh Link Establishment (MLE)** messages to
learn about their neighbors. Here the child is looking for a router
that could become its parent. The **Leader** manages information about
routers in its part of the network. In this example it is also the only
router that can answer.

The child sends a Parent Request to the link-local all-routers group.
A router can respond with information about itself and echo the request's
challenge, a value chosen for that search. The response also supplies its
own challenge for a later exchange. If the child has already started a
new search, a delayed answer to the old one must not be mistaken for an
answer to the new request. The child checks the echo while its response
window is open.

Follow two searches
-------------------

Suppose the child starts search A and sends challenge A. Before the
Leader's answer arrives, the child starts search B with a new challenge B.
The old answer can arrive while search B's window is open. Its timing
alone looks plausible, but its echoed A identifies the earlier request.
The child rejects it as stale because B is now the current challenge.
A matching response within the current window can instead be recorded as
a candidate.

The Leader also supplies a challenge for a future Child ID Request. The
two values have different roles. Echoing the child's value associates a
response with a search. The Leader's value is available for a later
exchange. In this example neither value establishes cryptographic identity.
The model uses a fixed simulated context and visible fields.

What has the child learned?
---------------------------

A recorded candidate is a responding router to consider, not evidence that
the child has attached. In the example the Leader advertises its locator,
a short identifier used within the mesh. The value 1024 belongs to the
Leader. The child has not yet been assigned its own short address. The
example has one Leader, so it cannot answer how a real child chooses among
competing parents. Its fixed advertised margin is also not a measurement
of the simulated radio signal.

Try :doc:`lab-thread` to distinguish a stale response from a request
that the Leader rejected outright. Both leave the child without a
candidate. How would you tell them apart from a packet trace?

We now have predictions about what devices will do. In the
:doc:`simulation laboratory </README>` we'll build a network, run it
and locate the events that can settle those predictions.
