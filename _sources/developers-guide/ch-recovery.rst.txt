Who decides when a route has recovered?
=======================================

.. figure:: figures/landscapes/dev-recovery.webp
   :figclass: chapter-scene
   :alt: An observer holds a stopwatch as a signal from the sunlit relay reaches the gateway across the valley.
   :align: center
   :width: 100%

   **At the gateway.** A reading arrives after the link fails. Could
   it have left the sensor before the failure?

If you want the recovery time for the :doc:`diamond network
</users-guide/lab-rpl>`, where would you put the stopwatch? The
routing process knows the instant it switches from relay A to B.
It has no way to know when the gateway next receives a reading.
The answer we want involves four different modules.

Start with the question in the
`RPL design plan <https://github.com/mgonzalezlopezudc/MIoT/blob/main/doc/project/plans/rpl.md>`__.
Count recovery from the break until the gateway receives a reading
generated at or after the break and forwarded through B. A packet
already on its way when the link broke might arrive safely over the
old route. Counting it would make recovery look faster.

Find the observer
-----------------

Open :download:`RplNetwork.ned </examples/rpl/RplNetwork.ned>`.
Alongside four standard hosts sits a submodule called ``monitor`` of
type :ned:`CollectionMonitor`. It has no packet connections. How does
it see the traffic?

Start at :download:`CollectionMonitor.ned </src/miot/routing/rpl/CollectionMonitor.ned>`.
The declaration enables three choices. Turn the observer on, specify
whether recovery requires the alternate relay and set the application
deadline. The observer defaults to disabled. Follow ``Diamond`` in
:download:`omnetpp.ini </examples/rpl/omnetpp.ini>` to
:download:`collection.inc </examples/rpl/collection.inc>` to find
``*.monitor.enabled = true``. The fault time belongs to the path loss
model, which changes the reachability of the links.

.. only:: api

   Open the `module reference <../ned/miot.routing.rpl.CollectionMonitor.html>`__
   and the `C++ class <../cpp/classinet_1_1rpl_1_1CollectionMonitor.html>`__
   side by side. Find the default deadline in the first. In the second,
   find the two overloads of ``receiveSignal``. Which accepts a Boolean
   and which accepts an object?

In :download:`CollectionMonitor.cc </src/miot/routing/rpl/CollectionMonitor.cc>`,
look at :cpp:`initialize()`. At the last initialization stage the
monitor subscribes to signals that existing modules emit. It can follow
a packet without sitting in the forwarding path.

.. list-table:: Reconstruct reading 17 in the Diamond run
   :header-rows: 1

   * - Observation point
     - Signal
     - What the monitor learns
   * - Node 3 application
     - ``packetSent``
     - The source offered 17 at 7.25 s.
   * - Node 2 adaptation layer
     - ``datagramAccepted``
     - Relay B accepted the datagram for forwarding.
   * - Node 0 application
     - ``packetReceived``
     - The sink received 17 at 7.262256 s.

The monitor extracts 17 from the packet name ``UdpBasicAppData-17``.
A reassembled packet may have a suffix, so the parser reads the numeric
prefix after the application name. Each observation updates the same
entry in a map. When the sink sees the first copy, the entry contains
both the send time and the relay flags. A second copy increments the
duplicate counter and leaves the original delivery time alone.

A separate signal, ``lowpanUnicastAttempt``, carries a Boolean result.
For a failed attempt the monitor checks the destination in the packet
tag. A failure toward A after the break can set the time of the first
missed acknowledgement. A later successful link attempt cannot by
itself stop the recovery clock.

Stop before the answer arrives
------------------------------

The monitor records its scalars in :cpp:`finish()`. Imagine stopping
the run at 7.1 s. The sensor has already tried sending reading 16 four
times. Its 250 ms deadline has yet to pass. Should the observer count
a loss? Predict the counters again just after 7.25 s, when reading 17
has entered the system.

From the repository root with a release build, run both cutoffs.

.. code-block:: bash

   source setenv
   out=$(mktemp -d "$MIOT_ROOT/out/stop-XXXXXXXX")
   cd examples/rpl
   for stop in 7.1 7.251; do
       mkdir "$out/$stop"
       miot --release -u Cmdenv -c Diamond -r 0 --sim-time-limit="${stop}s" \
           --result-dir="$out/$stop" > "$out/$stop/log" 2>&1 || exit 1
       grep 'scalar RplNetwork.monitor' "$out/$stop"/*.sca
   done

.. figure:: figures/recovery-cutoff.svg
   :alt: At 7.1 seconds reading 16 is pending. At 7.251 it counts as lost and reading 17 is pending. At 7.262256 reading 17 arrives.
   :width: 100%

   Reading 16 never arrives. The stop time determines whether the
   observer has waited long enough to call it lost. The second row
   magnifies the short interval after 7.25 s.

At **7.1 s** the monitor reports 17 offers, zero losses and one pending
reading. At **7.251 s** it reports 18 offers, one loss and one pending
reading. The count of pending readings stayed at one, but the identity
of that reading changed. Both runs leave the outage open. There is no
``recovery time`` scalar to average into the completed runs.

At the ordinary 14 s cutoff, the monitor records 0.262256 s of recovery.
A delivery exactly on its deadline counts as timely. At the end of the
run an undelivered reading whose deadline has been reached counts as
lost. An earlier cutoff leaves it **censored**, meaning that the run
ended before we could classify the outcome.

Follow the same evidence in the API
-----------------------------------

The monitor can tell us when delivery resumed. To find out *why* the
sensor chose B, switch from the observer to the routing module. Use
the same technique whenever an experiment has two plausible outcomes.
Start with the configured module, then find the method that decides
between them.

.. only:: api

   .. list-table:: Pairs of reference pages to open together
      :header-rows: 1

      * - Experiment
        - Module or interface
        - Implementing class
      * - :doc:`/users-guide/lab-rpl`
        - `RPL configuration <../ned/miot.routing.rpl.Rpl.html>`__
        - `Rpl <../cpp/classinet_1_1rpl_1_1Rpl.html>`__
      * - :doc:`/users-guide/lab-sixtisch`
        - `Radio interface <../ned/miot.linklayer.ieee802154.Ieee802154StandardInterface.html>`__
        - `Ieee802154Tsch <../cpp/classinet_1_1Ieee802154Tsch.html>`__
      * - :doc:`/users-guide/lab-mqtt5`
        - `Broker parameters <../ned/miot.applications.mqtt.MqttBroker.html>`__
        - `MqttBroker <../cpp/classinet_1_1mqtt_1_1MqttBroker.html>`__
      * - :doc:`/users-guide/lab-lwm2m`
        - `Management server <../ned/miot.applications.lwm2m.LwM2mServer.html>`__
        - `LwM2mServer <../cpp/classinet_1_1lwm2m_1_1LwM2mServer.html>`__

**Can a better route lose?** In :cpp:`Rpl::selectParent()`, find
:par:`switchThreshold`. With the cost-based objective in Diamond,
an eligible current parent can survive a small improvement in cost.
Test your reading of the comparison by considering two equal candidates.
Which one wins if one of them is the current parent?

**Can an unenrolled device send anything?** In
:cpp:`Ieee802154Tsch::admit()`, start with ``requireJoin`` true and
``admitted`` false. The join transaction can still reach the selected
proxy under the conditions in the return expression. An ordinary
application datagram fails the same check. That gives the sender
and receiver counters in ``Withhold`` different meanings.

**What did expiry remove?** In :cpp:`MqttBroker::expireSessions()`,
find the loop over ``pendingPublications``. An individual message can
expire while its session survives. Compare that with
:cpp:`LwM2mServer::retire()`, where the server counts all commands
still queued for the retiring registration as discarded. In both labs,
work appears to vanish. The methods tell you which object owned it
and what else disappeared at the same time.

Extend the measurement
----------------------

Now add a second sensor in a design sketch. Each one can generate
a reading numbered 17. Where could the current monitor silently join
unrelated events? Its map key contains only the sequence number. It also
subscribes to just one sender. A multi-source observer would need a stable
source identity paired with each sequence number, observations from every
sender and a rule for numbering after a restart. Sketch a run in which
both sensors publish 17 and only one arrives. Decide which observation
would expose an incorrect match.

A useful check starts with a way the measurement could deceive us.
In :doc:`ch-evidence` we'll look at real cases where a passing check
left two explanations possible.
