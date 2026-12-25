Who retries a lost publication?
===============================

A sensor transmits a reading during a short burst of errors. The
observer still receives both readings. Did the radio recover the
packet, did the broker ask for another copy, or did the sensor retry?

How the nodes interact
----------------------

This experiment uses a wired sensor link so we can place the error
burst precisely. The sensor sends MQTT-SN over UDP to a gateway.
The gateway and observer each talk MQTT over TCP to the broker.

The sensor first registers the topic ``sensor/temperature`` and sends
``23.5``. It sends ``24.0`` one second after the connection acknowledgement.
Both publications use QoS 1, so the sensor waits for a reply from
the gateway. The observer also sends a one-byte command back through
the gateway.

In ``ErrorBurst`` the scenario manager sets the bit error rate on the
sensor's outgoing link to one at 1.15 s and restores it to zero at
1.35 s. ``ClearLink`` removes that change and keeps both publication times.

.. figure:: retry.svg
   :alt: The send at 1.212087 s falls in the error burst. The sensor retries 200 ms later and receives its acknowledgement at 1.416119 s.
   :width: 100%

   The second publication in run 0. The timer starts with the send,
   so the retry occurs about 62 ms after the link recovers.

Results
-------

.. list-table:: UDP datagrams and application deliveries in eight seconds, run 0
   :header-rows: 1

   * - Configuration
     - Sensor sends
     - Gateway receptions
     - Observer deliveries
     - Sensor deliveries
   * - ClearLink
     - 7
     - 7
     - 2
     - 1
   * - ErrorBurst
     - 8
     - 7
     - 2
     - 1

Look for two 19-byte sends at 1.21208656 s and 1.41208656 s in the
sensor's UDP vector. The difference is exactly the configured **200 ms**
retry interval. The second send reaches the gateway. The sensor gets
a 15-byte reply at 1.41611904 s.

The UDP counts include connection and topic management. The observer
counts only the two delivered payloads. Losing a reply instead of the
original publication could produce a duplicate under QoS 1.

Run the experiment
------------------

Start at the MIoT root with the environment active.

.. code-block:: bash

   cd showcases/mqttsn
   out=$(mktemp -d)
   for c in ClearLink ErrorBurst; do
       miot --release -u Cmdenv -c "$c" -r 0 --result-dir="$out"
   done
   opp_scavetool export -F CSV-R -f 'module =~ "**.sensor.udp"' \
       -o "$out/sensor.csv" "$out"/*.vec
   opp_scavetool query -l -T s -f 'name =~ "deliveredMessages:count"' "$out"/*.sca

In ``sensor.csv`` compare ``packetSent:vector(packetBytes)`` with
``packetReceived:vector(packetBytes)``. See :doc:`/users-guide/ch-mqtt-sn`
for the retry policy. The :download:`showcase configuration <../omnetpp.ini>`
uses the :download:`MQTT-SN example </examples/mqttsn/omnetpp.ini>`.
