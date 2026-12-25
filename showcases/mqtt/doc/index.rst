Which readings survive a disconnect?
====================================

A display goes offline at 2 s and returns at 4 s. The sensor publishes
a new value in the meantime. Can the display recover it without asking
the sensor to send it again?

How the nodes interact
----------------------

A publisher and subscriber connect to a broker through one Ethernet
switch. The subscriber asks for ``factory/+/temperature``. The publisher
sends ``23.5`` and ``24.0`` one and three seconds after its connection
acknowledgement. Both sides use quality of service level 1.

The scenario manager stops only the subscriber application. The
publisher, broker and network stay up. The publisher's second reading
arrives at the broker during the two-second outage.

.. figure:: reconnect.svg
   :alt: Both subscribers get the first reading. Only the persistent session delivers the second reading after the subscriber returns.
   :width: 100%

   Two runs with the same outage. The shaded interval shows when the
   subscriber is stopped. Times for the readings are approximate.

Results
-------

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

Read ``deliveredMessages:count`` and ``deliveredBytes:sum``. For a late
subscriber, try ``Retained`` in the :doc:`MQTT guide </users-guide/ch-mqtt>`.

The :download:`showcase configuration <../omnetpp.ini>` inherits the
outage from :download:`PersistentReconnect </examples/mqtt/omnetpp.ini>`.
