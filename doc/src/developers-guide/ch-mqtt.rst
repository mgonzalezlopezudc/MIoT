Following an MQTT publication
=============================

.. figure:: figures/dev-mqtt.svg
   :width: 100%
   :alt: MqttConnection extracts complete packets from TCP. MqttBroker matches subscriptions. MqttSession tracks outgoing exchanges for each client.

A subscriber reconnects while the publisher still has a TCP connection.
To find its missing reading, start at :cpp:`MqttBroker::route()`.
Find the matching subscription, then follow that subscriber's session
to the next send. The publisher's socket cannot tell you whether
the subscriber received anything.

Find a complete control packet
------------------------------

In ``applications/mqtt/``, :cpp:`MqttConnection::extract()` reads
from a :cpp:`ChunkQueue`. TCP may supply part of one MQTT packet or
several packets at once. The function peeks at up to five bytes to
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

Each :cpp:`MqttSession` keeps pending publications and the outgoing
exchanges awaiting acknowledgement. :cpp:`flush()` assigns an available
identifier for QoS 1 or 2. :cpp:`retry()` replays incomplete exchanges
in order. A resumed client can also have an interrupted subscription
change. When the broker has lost the session the client must restore
its desired subscriptions.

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
