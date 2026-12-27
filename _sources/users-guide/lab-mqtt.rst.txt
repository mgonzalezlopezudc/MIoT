Recover an MQTT subscription
============================

:doc:`MQTT <ch-mqtt>`  ·  :doc:`Lab setup </README>`

A factory adds a second line. Its dashboard subscribes to
``factory/+/temperature``. Before opening the workload, decide which
of ``factory/line2/temperature`` and ``factory/line2/motor/temperature``
will reach it. Only the first has exactly one level between the fixed
parts of the filter.

In the factory model, a publisher, a broker and a subscriber connect
through an Ethernet switch. Put :ned:`MqttBroker` on the broker host
and :ned:`MqttClient` on each other host. The subscriber needs both
connection parameters in ``omnetpp.ini`` and a filter in its workload.
The connection reaches the broker. The filter tells the broker which
publications to forward.

.. code-block:: ini

   *.subscriber.numApps = 1
   *.subscriber.app[0].typename = "MqttClient"
   *.subscriber.app[0].clientIdentifier = "subscriber"
   *.subscriber.app[0].connectAddress = "broker"
   *.subscriber.app[0].startTime = 0.1s

Subscribe to a production line
------------------------------

Start at the repository root with MIoT active.

.. code-block:: bash

   cd examples/mqtt
   miot --release -u Cmdenv -c General -r 0

The publisher sends ``23.5``, ``24.0`` and ``24.5`` to
``factory/line1/temperature``. The subscriber's :par:`workload` on
:ned:`MqttClient` contains one action. Its filter matches this topic
and would also match a temperature from another line.

.. code-block:: xml

   <mqtt>
     <subscribe at="0s" filter="factory/+/temperature"/>
   </mqtt>

If several live filters match, this broker forwards one copy at the
highest matching granted QoS, capped by the incoming publication's QoS.
Here the single filter matches all three readings. Each reading contains
four payload bytes, so expect three deliveries and 12 payload bytes at
``subscriber.app[0]``. The XML writes the first payload as hexadecimal
``32332e35``, the four bytes spelling ``23.5``. MQTT headers and TCP
traffic add bytes on the network beyond the payload count.

Configure a client
------------------

Set :par:`connectAddress` to the broker and :par:`connectPort` to its
listening port, normally 1883. An empty address leaves the client
inactive. Give each client a distinct :par:`clientIdentifier`. The broker
accepts 1 to 23 ASCII letters or digits. A new connection with the same
identifier can displace an existing one.

At :par:`startTime` the client attempts a TCP connection, sends CONNECT
and waits for CONNACK. The first accepted CONNACK starts the workload
clock. A publish action with ``at="1s"`` therefore becomes due one
second **after acceptance**. If connection setup takes longer, the
action also moves later in simulation time.

One client can both publish and subscribe. List ``subscribe``,
``unsubscribe`` and ``publish`` actions in increasing time order,
starting at zero or later. Equal offsets preserve XML order. A subscribe
or unsubscribe waits for its acknowledgement before the next action
proceeds, and the client reports a refused subscription. Actions that
become due while disconnected wait for reconnection, so their actual
execution time may be later than their workload offset.

Try ``General``, ``Qos1`` and ``Qos2`` in
:download:`omnetpp.ini </examples/mqtt/omnetpp.ini>`. The publisher
sends three, two and one readings respectively. Total packet counts
therefore reflect both the QoS exchange and the number of readings.
Account for the different workloads when comparing overhead per reading.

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

A broken connection may leave the broker waiting for traffic that will
never arrive. Set :par:`keepAlive` to a whole number of seconds from 1
to 65535 to make an idle client send PINGREQ. After 1.5 times that
interval without a complete control packet, the broker disconnects it.
Zero disables the idle check. The client measures time at handoff to
TCP, so a TCP backlog can delay what the broker sees.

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
including duplicates. For a payload rate, divide the byte count by the
observation interval and state that interval with the result. Counting
distinct readings needs a sample identifier because two handoffs can
contain the same reading.

This exercise uses MQTT 3.1.1 over plain TCP. The broker accepts anonymous
clients by default. If you set :par:`userName` and :par:`password`, the broker
compares the values directly. Use dummy values. This profile omits TLS,
WebSockets, clustering, durable storage and processor or disk
timing. Keep queues small enough for available host memory.

For session recovery in the code, see :doc:`/developers-guide/ch-mqtt`.
The separate `MQTT 5.0 example <https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/mqtt5>`__
lets a publication expire while its subscription survives.
