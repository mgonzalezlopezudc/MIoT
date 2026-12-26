Following an MQTT publication
=============================

.. figure:: figures/openings/forward.svg
   :alt: The broker routes a publication to a persistent session. Its queued value reaches the subscriber on reconnect.
   :align: center
   :width: 100%

The broker has accepted the reading ``24.0`` while the display
is offline. Where can you find that value after the subscriber's
socket has disappeared?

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

The broker looks up a session by client identifier. In the
:doc:`reconnect experiment </showcases/mqtt/doc/index>`,
:cpp:`closeConnection()` removes a clean session. A persistent session
keeps the subscription. :cpp:`route()` matches the next publication
against that subscription and can enqueue the value while the client
is offline.

For the second reading, inspect ``granted`` and ``recipient`` in
:cpp:`route()`. A value of −1 for ``granted`` means no filter matched.
Otherwise the broker uses the smaller of the publication QoS and
the highest matching grant. When ``recipient`` is null, only a
positive outgoing QoS qualifies for queueing. The copy starts with
a cleared packet identifier, duplicate flag and retain flag. The
broker keeps retained values in a separate map indexed by topic.

Each :cpp:`MqttSession` keeps pending publications and the outgoing
exchanges awaiting acknowledgement. :cpp:`flush()` assigns an available
identifier for QoS 1 or 2. :cpp:`retry()` replays incomplete exchanges
in order. A resumed client can also have an interrupted subscription
change. When the broker has lost the session the client must restore
its desired subscriptions.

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
pattern, edit the XML workloads described in :doc:`/users-guide/ch-mqtt`
and :doc:`/users-guide/ch-mqtt-sn`.

Exercise the parser separately from the broker
----------------------------------------------

Use ``tests/module/mqtt_framing.test`` for TCP boundaries and
``tests/module/mqtt_sessions.test`` for replay. If you change the
gateway, check a stop during an outstanding sensor exchange as well.
A retry after a normal restart and a fresh session after a crash
exercise different paths in :cpp:`MqttSnClient`.
