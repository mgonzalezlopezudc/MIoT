MQTT publish and subscribe
==========================

.. figure:: figures/landscapes/mqtt.webp
   :figclass: chapter-scene
   :alt: A broker forwards a temperature reading from a packing line to both a wall display and a chart recorder.
   :align: center
   :width: 100%

   **On the packing line.** A display needs the latest temperature.
   A recorder needs the intervening readings too. What should the broker
   save while each is offline?

A greenhouse reading may be useful to a vent controller, a wall
display and a history service at the same time. With the direct CoAP
exchange studied earlier, each interested client can ask the sensor
for its resource. **MQTT** offers another arrangement. The sensor
publishes a reading to an intermediary, the **broker**, and interested
applications subscribe there. Each connects independently, so the
sensor need not know the subscribers.

That indirection raises a question. Suppose a wall display loses its
connection while showing **23.5**. The sensor publishes **24.0** and
receives an acknowledgement from the broker. When the display
reconnects, will it get the reading it missed? To answer, follow
the two connections separately.

Who receives a publication?
---------------------------

The same pattern applies outside the greenhouse. In a factory with two
production lines, a sensor publishes the text ``23.5`` under
``factory/line1/temperature``. The slashes
divide the **topic name** into levels. The sensor always names a
specific topic. A subscriber can use one **topic filter** to ask
for temperatures from both lines.

.. list-table:: Three subscriptions at the same broker
   :header-rows: 1

   * - Filter
     - Matches the first sensor?
     - What else matches?
   * - ``factory/line1/temperature``
     - Yes
     - Only that exact name
   * - ``factory/+/temperature``
     - Yes
     - ``factory/line2/temperature``
   * - ``factory/line2/#``
     - No
     - ``factory/line2`` and all topics below it

The plus sign occupies one level. A final hash can consume any number
of remaining levels. A control room can subscribe to all the temperature
sensors without knowing how many lines there are. Adding a third line
leaves its filter unchanged.

.. figure:: figures/mqtt-topic-tree.svg
   :alt: A factory topic branches into line1 and line2, each followed by temperature. The filter factory slash plus slash temperature matches both.
   :align: center
   :width: 100%

   The plus sign matches the line level in each name.

What happens before the first reading?
--------------------------------------

The display opens a TCP connection and sends **CONNECT**, giving
its client identifier and session preferences. The broker replies
with **CONNACK**. Acceptance lets the display use the broker. The
display still has to tell it what to forward.

The display sends **SUBSCRIBE** with a filter and the maximum
**quality of service (QoS)** it wants for matching messages. This
level determines how the two peers acknowledge a publication.
**SUBACK** reports the level the broker granted or indicates failure
for each filter. The broker can start forwarding as soon as it has
installed the subscription, even before SUBACK reaches the display.

The thermometer connects independently. It sends a **PUBLISH**
packet containing a topic name and a payload. The broker matches
the name against subscriptions. It can forward the bytes ``23.5``
without knowing whether they represent degrees Celsius or a percentage.
The applications have to agree on the meaning and units.

What has the broker acknowledged?
---------------------------------

The publisher talks to the broker over TCP. The display has a separate
TCP connection to the broker. TCP delivers bytes in order on each
connection. It cannot tell the publisher whether a subscriber exists.
MQTT adds control packets to manage the delivery on each leg.

.. figure:: figures/mqtt-delivery.svg
   :alt: After the subscription, the broker acknowledges publication 8. The subscriber acknowledges the forwarded reading with identifier 17.
   :align: center
   :width: 100%

   At QoS 1 each receiver returns a publication acknowledgement
   (PUBACK). The broker chooses its own packet identifier when it
   forwards the reading. The illustrated numbers apply only to the
   connection on which they appear.

Why acknowledge a publication when TCP already acknowledges bytes?
Suppose the broker accepts the reading and the connection breaks
before its PUBACK reaches the sensor. On a new TCP connection the
sensor still needs to decide whether to send the reading again.
MQTT keeps track of that unfinished work separately on each leg.

.. list-table:: One publication on one MQTT connection
   :header-rows: 1

   * - QoS
     - Messages
     - What happens after an interruption?
   * - 0
     - PUBLISH
     - MQTT sends once. A reading can be lost.
   * - 1
     - PUBLISH, PUBACK
     - On resuming a session the sender repeats an unacknowledged
       publication. The receiver may see a duplicate.
   * - 2
     - PUBLISH, PUBREC, PUBREL, PUBCOMP
     - The receiver remembers the exchange and hands off the value
       once within the same session.

At QoS 2 the receiver records the packet identifier and reports
receipt (PUBREC). The sender then releases the publication
(PUBREL). The receiver confirms completion (PUBCOMP), freeing the
identifier for reuse by the sender. If the connection breaks
after the sender processes PUBREC, it can resume
by repeating PUBREL without sending the payload again. The
:doc:`exchange diagram </developers-guide/ch-mqtt>` follows one
identifier through all four packets.

The usual names for the three levels are **at most once**, **at
least once** and **exactly once**. They describe delivery between
MQTT peers with the necessary session state. Two separate publications
of the same sample can still produce two deliveries at QoS 2.

If the broker accepts a QoS 1 reading but its PUBACK is lost, the
publisher may resend the unfinished publication when the session
resumes. The broker may receive the same reading twice. A sample
identifier in the payload lets an application recognize that repetition.

A subscription sets an upper limit on the QoS of a forwarded
publication. A publisher can request QoS 2 while a dashboard asks
only for QoS 0. In that case the four-packet exchange finishes at the
broker and a single PUBLISH suffices on the way to the dashboard.

Which state outlives the connection?
------------------------------------

A TCP connection can end while the application still has unfinished
work. To understand recovery, distinguish the connection from the
state associated with the client. A **session** holds that state,
including subscriptions and unfinished exchanges. MQTT 3.1.1 uses the
Clean Session flag in CONNECT to choose whether earlier state should
survive. With the flag clear, check the **Session Present** bit in
an accepted CONNACK. A value of one means the broker found the
previous session. Zero means the client needs to subscribe again.

A **retained message** belongs to a topic. It can supply a
starting value to a client that has never subscribed before.

.. figure:: figures/mqtt-storage.svg
   :alt: A persistent subscriber can recover two queued publications. A new subscription receives only the latest retained value.
   :align: center
   :width: 100%

   A starts with an existing subscription. B starts with a publisher
   setting the retain flag on both updates. Compare what the broker
   holds immediately before the display connects.

.. admonition:: Recovering the temperature history

   Now suppose the display misses both readings. In A it subscribed
   at QoS 1 before going offline. The broker queues **23.5** and
   **24.0** for its persistent session.
   To resume, the display must return with the same identifier and
   Clean Session clear.

   In B a new display subscribes after both retained updates. The
   second has replaced the first. It receives **24.0**. With neither
   an existing session nor a retained value it must wait for the next
   publication.

A session preserves work for an identified returning client. A retained
message gives a new matching subscription the latest retained value. Neither
is a general archive of all measurements.

These rules assume the broker still has the state. See the
`MQTT 3.1.1 specification <https://docs.oasis-open.org/mqtt/mqtt/v3.1.1/os/mqtt-v3.1.1-os.html>`__,
sections 3.1.2, 3.3 and 4.3, for the session, retain and QoS rules.

A returning gardener wants yesterday's record. A controller needs to
know whether to open the vent *now*. How long should each message
survive? Continue with :doc:`ch-mqtt5` or test subscription matching
in :doc:`lab-mqtt`.
