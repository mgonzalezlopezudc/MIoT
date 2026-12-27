Which readings survive a disconnect?
====================================

At 2 s a factory display goes offline. A sensor publishes a temperature
during the outage and receives an acknowledgement from the MQTT broker.
When the display reconnects at 4 s, can it receive that reading?

Look first at the subscription. If the broker discards it on
disconnect, who would the broker queue a new reading for? If it
survives, a QoS 1 publication can wait for the display. Count how
many readings the display should receive under each policy.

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

Read ``deliveredMessages:count`` and ``deliveredBytes:sum``. Both
runs should deliver the first four-byte reading before the outage.
The persistent run should deliver one additional four-byte reading
after reconnection.

The :download:`showcase configuration <../omnetpp.ini>` inherits the
outage from :download:`PersistentReconnect </examples/mqtt/omnetpp.ini>`.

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


Compare ``Retained`` in the :doc:`MQTT guide </users-guide/lab-mqtt>`.
There a first-time subscriber can receive the latest value stored under
the topic. Here the queue belongs to the returning subscriber.
