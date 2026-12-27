Following an MQTT publication
=============================

.. figure:: figures/landscapes/dev-mqtt.webp
   :figclass: chapter-scene
   :alt: A technician checks a receiver beside a dark display on a citrus packing line.
   :align: center
   :width: 100%

   **Behind the packing line.** The display goes offline while the
   sensor keeps publishing. Who keeps the readings for its return?

MQTT is a publish/subscribe protocol. Publishers name a topic, while
subscribers express interest in topics through filters. The broker matches
the two and delivers a separate copy to each eligible subscriber.

The broker has accepted the reading ``24.0`` while the display
is offline. Where can you find that value after the subscriber's
socket has disappeared?

.. figure:: figures/openings/forward.svg
   :alt: The broker queues an eligible publication containing 24.0 in an offline subscriber’s persistent session.
   :align: center
   :width: 100%

   The broker can send the queued copy when the subscriber reconnects.

Look up the display by its client identifier. If the broker kept
the session, the subscription can still match and the reading can
wait in that session's queue. To find out why a value went missing,
follow it from the publisher's TCP stream to the subscriber's queue.
See :doc:`/users-guide/ch-mqtt` for the three delivery policies.

Where does a packet end?
------------------------

TCP preserves the order of bytes. It can deliver half a control packet
in one callback or several in a single callback. MQTT's **Remaining
Length** counts the bytes following the length field. The initial
control byte and the length field itself also occupy space.

.. admonition:: A complete packet and the start of the next

   The broker receives ``C0 00 C0`` from a connected
   client. The first two bytes form a PINGREQ with a Remaining Length
   of zero. The third is the beginning of another PINGREQ. Consume
   the first two bytes and leave the third queued. When ``00`` arrives,
   the parser can return the second packet.

   Deliver all four bytes together, then repeat with three bytes
   followed by one. The number of TCP callbacks changes. The MQTT
   parser should return two packets either way.

.. figure:: figures/dev-mqtt.svg
   :align: center
   :width: 100%
   :alt: MqttConnection extracts complete packets from TCP. MqttBroker matches subscriptions. MqttSession tracks outgoing exchanges for each client.

   The connection owns the incoming byte stream. The outgoing copy
   belongs to the subscriber's session. A broker can reach the last
   box even when there is no socket to send through.

Find a complete control packet
------------------------------

In ``applications/mqtt/``, :cpp:`MqttConnection::extract()` reads
from a :cpp:`ChunkQueue`. The function peeks at up to five bytes to
read the fixed header byte and variable-length Remaining Length.
:cpp:`MqttPacketSerializer::frameLength()` determines the size to wait
for. An incomplete packet stays in the queue. Once the bytes are
available, the function decodes one packet and removes just those bytes.

Follow :cpp:`socketDataArrived()` to see how the client and broker
extract successive packets. Use ``packetReceivedFromLower`` here for
complete MQTT control packets. To count values delivered to a reader,
follow :cpp:`MqttClient::deliverPublication()` to ``packetSentToUpper``.
The NED statistics count the handoffs and sum their payload bytes.

Keep a session across a disconnect
----------------------------------

In the :doc:`reconnect experiment </showcases/mqtt/doc/index>`, the
broker uses the client identifier to find the subscriber's session.
:cpp:`closeConnection()` removes a clean session. A persistent session
keeps its subscription. When a later publication arrives, :cpp:`route()`
can match that subscription and enqueue an eligible copy for the offline
client. Reconnection gives the broker an opportunity to send the copy.

For the second reading, inspect ``granted`` and ``recipient`` in
:cpp:`route()`. A value of −1 for ``granted`` means no filter matched.
Otherwise the broker uses the smaller of the publication QoS and
the highest matching grant. When ``recipient`` is null, only a
positive outgoing QoS qualifies for queueing. For example, a QoS 2 publication matched by a QoS 1 grant goes out
at QoS 1. An offline persistent recipient can queue it. A QoS 0 copy
would not qualify for that offline queue. The copy starts with
a cleared packet identifier, duplicate flag and retain flag. The
broker keeps retained values in a separate map indexed by topic.

Each :cpp:`MqttSession` stores pending publications and outgoing
exchanges awaiting acknowledgement. :cpp:`flush()` gives a QoS 1 or 2
exchange an available identifier, and :cpp:`retry()` replays incomplete
exchanges in order. A disconnect can also interrupt a subscription
change. If the broker has lost the session, the client must restore its
desired subscriptions before future publications can match them.

.. figure:: figures/qos2.svg
   :align: center
   :width: 100%
   :alt: PUBREC changes the broker's retry from PUBLISH to PUBREL. PUBCOMP finally releases packet ID 17.

   At each arrow in A, find the corresponding state in B. If the
   connection breaks after PUBREC, a resumed session continues with
   PUBREL. The broker selects the packet ID on this connection.

For QoS 2, pause in :cpp:`acknowledge()` when PUBREC arrives. The
stored outgoing packet changes from PUBLISH to PUBREL. After this
point a retry must repeat PUBREL. PUBCOMP finally releases the
identifier. At the receiver, :cpp:`acceptPublication()` remembers
the identifier on the first PUBLISH and suppresses repeated handoffs
until PUBREL. This state belongs to one leg of the route.

Cross the MQTT-SN gateway
-------------------------

The files in ``applications/mqttsn/`` add a UDP exchange before the
broker connection. Follow one sensor reading in the
:doc:`error burst </showcases/mqttsn/doc/index>`.

1. :cpp:`MqttSnClient::transmit()` saves the packet, deadline and
   retry count for an exchange that needs a reply. On expiry,
   :cpp:`handleMessageWhenUp()` duplicates the stored packet, marks a
   repeated PUBLISH and sets a new deadline.
2. :cpp:`MqttSnGateway::receiveControlPacket()` resolves a topic using
   the sending peer's session. :cpp:`MqttSnSession::resolveTopic()`
   distinguishes normal bindings, predefined bindings and short names.
3. :cpp:`enqueueBroker()` copies the topic, payload and retain flag
   into an MQTT publication. It maps connectionless QoS −1 to QoS 0.
   The MQTT session assigns its own identifiers. The gateway can
   acknowledge the sensor before the observer receives the value.
4. For the reverse path, start at :cpp:`brokerReceive()`. A sleeping
   peer can have queued data and an incomplete exchange when it polls.

QoS 0 errors carry no publication identifier. The sensor remembers
the last topic representation used for a number in ``qosZeroTopics``.
This separates predefined from normal bindings but leaves late
feedback ambiguous if a number changes meaning.

For encoding changes, compare ``tests/module/mqtt_serializer.test``
and ``tests/module/mqttsn_serializer.test``. To change only the arrival
pattern, edit the XML workloads described in :doc:`/users-guide/lab-mqtt`
and :doc:`/users-guide/lab-mqtt-sn`.

Exercise the parser separately from the broker
----------------------------------------------

Use ``tests/module/mqtt_framing.test`` for TCP boundaries and
``tests/module/mqtt_sessions.test`` for replay. If you change the
gateway, check a stop during an outstanding sensor exchange as well.
A retry after a normal restart and a fresh session after a crash
exercise different paths in :cpp:`MqttSnClient`.

The gateway example crosses a radio link as well as an application
boundary. The next chapter follows that link, where acceptance by the
MAC and reception by another node are also separate events.
