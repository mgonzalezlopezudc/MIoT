MQTT publish and subscribe
==========================

.. figure:: figures/openings/offline.svg
   :alt: A broker keeps the reading 24.0 for a disconnected display and delivers it when the session resumes.
   :align: center
   :width: 100%

A display reads **23.5** when it loses its connection. A moment later
the sensor publishes **24.0** and the broker acknowledges it. How can
the display recover the missing reading when it reconnects?

**MQTT** is a publish/subscribe protocol. A **broker** receives
publications and forwards them to interested clients. We will follow
a topic through the broker, work out what a publication acknowledgement
means and choose which state to keep in an MIoT simulation.

Who receives a publication?
---------------------------

Suppose a factory has two production lines. A temperature sensor
publishes the text ``23.5`` under ``factory/line1/temperature``.
The slashes separate the **topic name** into levels. The publisher
uses a concrete name. A subscriber gives the broker a **topic filter**
that can match many names.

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

What has the broker acknowledged?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The publisher talks to the broker over TCP. The display has a separate
TCP connection to the broker. TCP delivers bytes in order on each
connection. It cannot tell the publisher whether a subscriber exists.
MQTT adds control packets to manage the delivery on each leg.

.. figure:: figures/mqtt-delivery.svg
   :alt: The publisher and broker exchange a publication and an acknowledgement. The broker and subscriber have their own exchange.
   :align: center
   :width: 100%

   At quality of service level 1, find the two PUBACK packets. Only
   the one on the left travels back to the original publisher. Either
   exchange can finish while the other still has work outstanding.

**Quality of service (QoS)** determines which MQTT exchanges a sender
keeps until the peer replies. Track each leg separately.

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
     - A resumed sender can repeat an unacknowledged publication.
       The receiver may see a duplicate.
   * - 2
     - PUBLISH, PUBREC, PUBREL, PUBCOMP
     - The receiver remembers the exchange and hands off the value
       once within the retained session.

A subscription sets an upper limit on the QoS of a forwarded
publication. A publisher can request QoS 2 while a dashboard asks
only for QoS 0. In that case the four-packet exchange finishes at the
broker and a single PUBLISH suffices on the way to the dashboard.

Which state outlives the connection?
------------------------------------

A **session** holds the state that belongs to a client identifier,
including subscriptions and unfinished exchanges. MQTT 3.1.1 uses the
Clean Session flag in CONNECT to choose whether earlier state should
survive. A **retained message** belongs to a topic. It can supply a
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

These rules assume the broker still has the state. See the
`MQTT 3.1.1 specification <https://docs.oasis-open.org/mqtt/mqtt/v3.1.1/os/mqtt-v3.1.1-os.html>`__,
sections 3.1.2, 3.3 and 4.3, for the session, retain and QoS rules.

MQTT modeling in MIoT
---------------------

Use one :ned:`MqttBroker` on the broker host and one :ned:`MqttClient`
on each of the other hosts. In the factory example all three connect
to an Ethernet switch. Set the subscriber's connection parameters in
``omnetpp.ini`` and put the filter in its workload.

.. code-block:: ini

   *.subscriber.numApps = 1
   *.subscriber.app[0].typename = "MqttClient"
   *.subscriber.app[0].clientIdentifier = "subscriber"
   *.subscriber.app[0].connectAddress = "broker"
   *.subscriber.app[0].startTime = 0.1s

Subscribe to a production line
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Start at the repository root with MIoT active.

.. code-block:: bash

   cd examples/mqtt
   miot --release -u Cmdenv -c General -r 0

The publisher sends ``23.5``,
``24.0`` and ``24.5`` to ``factory/line1/temperature``. On the subscriber,
the :par:`workload` parameter of :ned:`MqttClient` contains one action.

.. code-block:: xml

   <mqtt>
     <subscribe at="0s" filter="factory/+/temperature"/>
   </mqtt>

If several live filters match, this broker forwards one copy at the
highest matching granted QoS, capped by the incoming publication's QoS.

Look at ``subscriber.app[0]``. The three deliveries account for 12
payload bytes. In the XML a payload is hexadecimal. The four bytes
``32332e35`` spell ``23.5``. The MQTT headers and TCP traffic make the
transfer larger than those four bytes.

Configure a client
~~~~~~~~~~~~~~~~~~

Set :par:`connectAddress` to the broker and :par:`connectPort` to its
listening port, normally 1883. An empty address leaves the client
inactive. Give each client a distinct :par:`clientIdentifier`. The broker
accepts 1 to 23 ASCII letters or digits. A new connection with the same
identifier can displace an existing one.

At :par:`startTime` the client attempts a TCP connection. It sends
CONNECT and waits for the broker's reply, CONNACK. The first accepted
CONNACK starts the workload clock. For example, a publish action with
``at="1s"`` becomes due one second **after acceptance**.

The same client can publish and subscribe. List ``subscribe``,
``unsubscribe`` and ``publish`` actions in order of increasing time,
starting at zero or later. Equal offsets preserve XML order.
A subscribe or unsubscribe waits for its acknowledgement before the
next action proceeds. The client reports a refused subscription.
Work that becomes due while disconnected waits for reconnection.

Try ``General``, ``Qos1`` and ``Qos2`` in
:download:`omnetpp.ini </examples/mqtt/omnetpp.ini>`. The publisher
sends three, two and one readings respectively. To compare overhead
per reading, account for those different workloads.

Which readings survive?
~~~~~~~~~~~~~~~~~~~~~~~

* **A late subscriber** can receive the latest value for a topic.
  In ``Retained`` the publisher sets ``retain="true"`` and the subscriber
  starts at 2 s. A retained publication with an empty payload removes
  the stored value and still reaches current matching subscribers.
* **A returning subscriber** can recover queued readings. In
  ``PersistentReconnect`` it sets ``cleanSession = false``. The broker
  keeps eligible QoS 1 and 2 publications while the client is offline.
  Offline QoS 0 storage is disabled. Compare this with the
  :doc:`clean session </showcases/mqtt/doc/index>`.
* **A crashed subscriber** loses its local state and first reconnects
  with a clean session. An orderly stop and restart can preserve it.
  The broker stores sessions and retained records in memory. A broker
  crash loses both.

When does the broker detect a failure?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Set :par:`keepAlive` to a whole number of seconds from 1 to 65535.
An idle client sends PINGREQ. The broker disconnects a client after
1.5 times the interval without a complete control packet. Zero disables
the idle check. The client measures time at the handoff to TCP, so a
backlog in TCP can delay what the broker sees.

The client waits up to 5 s for a ping reply (:par:`pingResponseTimeout`).
A separate 5 s timeout covers TCP setup and CONNACK (:par:`connectTimeout`).
After a failure it waits 1 s before trying again (:par:`reconnectInterval`).

A **Will** is a publication the broker makes on detecting an abnormal
disconnect, including a keepalive expiry or an identifier takeover.
Configure ``willTopic``, hexadecimal ``willPayload``, ``willQos`` and
``willRetain``. An orderly DISCONNECT cancels the Will. A partition
can precede detection by several seconds.

What the counts include
~~~~~~~~~~~~~~~~~~~~~~~

``deliveredMessages`` and ``deliveredBytes`` count application handoffs,
including duplicates. Divide the payload bytes by an explicit observation
interval to obtain bytes per second. To count distinct readings, supply
a sample identifier.

The model encodes MQTT 3.1.1 over plain TCP. The broker accepts anonymous
clients by default. If you set :par:`userName` and :par:`password`, the broker
compares the values directly. Use dummy values. The model omits TLS,
MQTT 5.0, WebSockets, clustering, durable storage and processor or disk
timing. Keep queues small enough for available host memory. For UDP
sensors, see :doc:`ch-mqtt-sn`. For session recovery in the code, see
:doc:`/developers-guide/ch-mqtt`.
