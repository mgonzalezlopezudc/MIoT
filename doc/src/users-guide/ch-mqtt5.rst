MQTT 5 gives messages a lifetime
================================

.. figure:: figures/landscapes/mqtt5.webp
   :figclass: chapter-scene
   :alt: A dockworker checks a brief temperature spike recorded in a refrigerated container.
   :align: center
   :width: 100%

   **At the container terminal.** The cargo is cool again. Will a
   monitor that reconnects now still learn about the spike?

:doc:`MQTT <ch-mqtt>` gave the broker a session for each returning
client and a retained value for a new subscription. MQTT 5 adds controls
that make the lifetime and context of that work more explicit. Consider
a refrigerated container. A monitor disconnects just before a short
warm spike. When it returns and sees a normal temperature, did the spike
never occur, expire in the queue, or get lost with the session?

Two independent clocks
----------------------

**Session Expiry Interval** controls how long the broker keeps a session
after disconnection. **Message Expiry Interval** limits the useful life
of a publication. The latter can run out while the former is still
valid. A long-lived subscription can therefore resume with only the
freshest queued readings. Clean Start chooses whether to discard an
existing session at connection. Expiry determines how long the resulting
session can survive a later disconnect. Check Session Present in CONNACK
to learn whether the broker resumed it.

.. figure:: figures/mqtt5-expiry.svg
   :alt: The monitor resumes at 7.01 seconds. The spike expired at 6.11 seconds. The recovery can still be forwarded.
   :align: center
   :width: 100%

   Both clocks use simulation time. If the monitor stayed offline,
   the broker would discard its session around 32 s. Resuming at
   7.01 s cancels that timer. The next disconnect starts a new one.

If the session has expired, a returning client needs a new subscription.
A retained publication may then supply the latest value. The same final
reading can thus arrive from a surviving queue or as a retained value on
a new subscription. Inspect Session Present, SUBSCRIBE and the RETAIN
flag together. The payload alone cannot reveal which happened. Neither
mechanism is an archive.

Follow one spike through the broker
-----------------------------------

Suppose a broker receives the spike at 3.11 s with a three-second
Message Expiry Interval. If still waiting at 6.11 s, it is no longer
eligible for onward delivery. A recovery received at 5.11 s has not
expired when the monitor reconnects around 7.01 s. The broker can send
that recovery if the subscription is still present. The precise arrival
times matter. The interval starts when the broker receives the message,
not at the beginning of the simulation or when the subscriber disconnects.

The broker forwards a reduced remaining interval so that time spent
waiting is not added back to the publication's life. MIoT rounds this
remaining value down to whole seconds. A message that has already entered
an exchange has separate QoS recovery state. This example demonstrates
the queue check before onward delivery, not a deadline imposed on every
step of a completed exchange.

Properties carry context
------------------------

MQTT 5 packets can carry **properties**, typed fields alongside the
packet's ordinary content. A Message Expiry Interval is one example.
A User Property is a name and value supplied by an application. A sensor
can attach a sequence number so a monitor can detect a gap. It must still
know what the number means and how the publisher handles restart and
wraparound. A missing number is evidence of a gap, not its cause.

Other properties control how much work peers accept. Receive Maximum
limits simultaneous unacknowledged QoS 1 and 2 publications. A Topic
Alias maps a short number to a topic name on one connection. The mapping
must be established again on a new connection. These controls answer
different questions. One bounds in-flight work, the other saves repeated
topic bytes. MQTT 5 also provides reason codes and request/response
properties. They add context but do not by themselves guarantee a reply.

The `MQTT 5.0 specification <https://docs.oasis-open.org/mqtt/mqtt/v5.0/os/mqtt-v5.0-os.html>`__
defines these mechanisms. MIoT implements a selected profile. Its
`MQTT 5 example README <https://github.com/mgonzalezlopezudc/MIoT/blob/main/examples/mqtt5/README.md>`__ documents the
supported experiments and limits. Try the three recovery outcomes in
:doc:`lab-mqtt5`, then follow a sleeping device to :doc:`ch-mqtt-sn`.
