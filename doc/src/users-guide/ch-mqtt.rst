MQTT publish and subscribe
==========================

.. figure:: figures/mqtt-delivery.svg
   :alt: The publisher and broker exchange a publication and an acknowledgement. The broker and subscriber have their own exchange.
   :width: 100%

A publisher receives an acknowledgement for a temperature reading.
Can the display still miss that reading? Yes. In MQTT the publisher
talks to the broker over one TCP connection. The broker talks to the
display over another. Either connection can close while the other
continues to carry readings.

Subscribe to a production line
------------------------------

Start at the repository root with MIoT active.

.. code-block:: bash

   cd examples/mqtt
   miot --release -u Cmdenv -c General -r 0

Three hosts share an Ethernet switch. The publisher sends ``23.5``,
``24.0`` and ``24.5`` to ``factory/line1/temperature``. On the subscriber,
the :par:`workload` parameter of :ned:`MqttClient` contains one action.

.. code-block:: xml

   <mqtt>
     <subscribe at="0s" filter="factory/+/temperature"/>
   </mqtt>

The ``+`` matches one level, so the same subscription would also pick
up readings from ``line2``. A trailing ``#`` matches the remaining
levels. If several live filters match, the broker forwards one copy
at the highest matching granted quality of service, capped by the
quality of the incoming publication.

Look at ``subscriber.app[0]``. The three deliveries account for 12
payload bytes. In the XML a payload is hexadecimal. The four bytes
``32332e35`` spell ``23.5``. The MQTT headers and TCP traffic make the
transfer larger than those four bytes.

Configure a client
------------------

Place :ned:`MqttBroker` and the clients in host ``app[]`` slots.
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

Choose a delivery policy
------------------------

**Quality of service (QoS)** determines which MQTT exchanges a sender
keeps until the peer replies. Both legs make this choice independently.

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

Try ``General``, ``Qos1`` and ``Qos2`` in
:download:`omnetpp.ini </examples/mqtt/omnetpp.ini>`. The publisher
sends three, two and one readings respectively. To compare overhead
per reading, account for those different workloads.

Which readings survive?
-----------------------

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
--------------------------------------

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
-----------------------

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
