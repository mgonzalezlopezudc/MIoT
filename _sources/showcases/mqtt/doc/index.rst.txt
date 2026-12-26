Which readings survive a disconnect?
====================================

A sensor keeps publishing while a display is offline. When the
display returns, can it receive the reading it missed without asking
the sensor to send it again?

An MQTT broker receives publications from the sensor. It forwards
a copy to the display when the topic matches the display's
subscription. The broker can keep that subscription after the TCP
connection closes. We will stop the subscriber application for
two seconds and change just one flag
in its connection request. Watch the broker during the outage and
count deliveries after restart.

How the nodes interact
----------------------

.. figure:: network.svg
   :align: center
   :width: 100%
   :alt: The publisher stays connected to the broker while the subscriber goes offline between 2 and 4 seconds.

   The arrows show the two MQTT conversations over the switch.
   The publisher can receive PUBACK while the subscriber is down.

The subscriber asks for ``factory/+/temperature``. The plus sign
matches the level ``line1`` in the publisher's topic. The publisher
sends ``23.5`` and ``24.0`` one and three seconds after its own
connection acknowledgement. Both legs use quality of service (QoS) 1.
Each sender keeps a copy until its peer acknowledges it with PUBACK.
The sensor can therefore finish its exchange while a copy for the
display is still waiting at the broker.

The scenario manager stops ``subscriber.app[0]`` at simulation time
2 s and restarts it at 4 s. The publisher and broker keep running.
In ``CleanSession`` the broker discards the subscription at disconnect.
In ``KeepSession`` the subscriber returns with the same identifier and
:par:`cleanSession` set to false.

.. figure:: reconnect.svg
   :alt: Both subscribers get the first reading. Only the persistent session delivers the second reading after the subscriber returns.
   :align: center
   :width: 100%

   Two runs with the same outage. The shaded interval shows when the
   subscriber is stopped. Times for the readings are approximate.

Results
-------

What did the broker have at 3 seconds?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Both displays have already seen the first four bytes. When the
second publication arrives, the broker needs an existing matching
subscription to queue a copy. Look for an additional four bytes
at the returning subscriber.

.. list-table:: MqttNetwork.subscriber.app[0], eight seconds, run 0
   :header-rows: 1

   * - Configuration
     - cleanSession
     - Messages delivered
     - Payload (B)
   * - CleanSession
     - true
     - 1
     - 4
   * - KeepSession
     - false
     - 2
     - 8

With ``CleanSession`` the old subscription ends when the connection
closes. Recreating it after 4 s cannot recover a publication the broker
has already processed. With ``KeepSession`` the broker keeps the
subscription and queues the second reading for the returning client.

Neither publication sets the retain flag. A retained value is available
to a **new** subscription. The queue here belongs to the **returning**
subscriber. This comparison assumes the broker keeps running throughout.

Run the experiment
------------------

Start at the MIoT root with the environment active.

.. code-block:: bash

   cd showcases/mqtt
   out=$(mktemp -d)
   for c in CleanSession KeepSession; do
       miot --release -u Cmdenv -c "$c" -r 0 --result-dir="$out"
   done
   opp_scavetool query -l -T s -f 'module =~ "**.subscriber.app[*]"' "$out"/*.sca

Read ``deliveredMessages:count`` and ``deliveredBytes:sum``.

The :download:`showcase configuration <../omnetpp.ini>` inherits the
outage from :download:`PersistentReconnect </examples/mqtt/omnetpp.ini>`.

Now compare ``Retained`` in the :doc:`MQTT guide </users-guide/ch-mqtt>`.
There the subscriber arrives for the first time after the publication.
It can still receive the
latest value because the publisher asked the broker to store it
under the topic. That experiment answers a different question from
recovery of an offline session.
