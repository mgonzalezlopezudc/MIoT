Who retries a lost publication?
===============================

One publication falls inside a burst of errors. The observer
still gets both readings. Which sender tried again?

The sensor uses MQTT-SN to publish through a gateway. Its UDP
transport sends each datagram once. To detect a missing reply,
the sensor starts an MQTT-SN timer when it sends a publication
that requires acknowledgement.
We will place the burst on one outgoing link, find the two sends
in the sensor's UDP vector and check how many readings the observer
actually received.

How the nodes interact
----------------------

.. figure:: network.svg
   :align: center
   :width: 100%
   :alt: The sensor uses UDP to the gateway. The gateway and observer each use TCP to the MQTT broker.

   The sensor and gateway exchange datagrams over Ethernet. The
   controlled error affects only traffic leaving the sensor.

The sensor registers ``sensor/temperature`` with the gateway. This
gives it a two-byte topic number to send with each reading. A
separate message number lets the gateway say which publication
it received. The sensor keeps both numbers on a retry. Its
first reading, ``23.5``, is due 0.2 s after connection acceptance.
It sends ``24.0`` at an offset of 1 s. The observer also publishes
the byte ``01`` on ``command/sample`` in the reverse direction.

For quality of service (QoS) 1 the sensor waits for PUBACK. Its
:par:`retryInterval` is 200 ms. In ``ErrorBurst`` the scenario
manager sets the outgoing bit error rate to one at 1.15 s and back
to zero at 1.35 s. ``ClearLink`` runs exactly the same application
schedule with an empty scenario script.

.. figure:: retry.svg
   :alt: The send at 1.212087 s falls in the error burst. The sensor retries 200 ms later and receives its acknowledgement at 1.416119 s.
   :align: center
   :width: 100%

   The second publication in run 0. The timer starts with the send,
   so the retry occurs about 62 ms after the link recovers.

Results
-------

Where does the extra datagram appear?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Compare the first two columns of counts. In the clear run the
gateway receives as many datagrams as the sensor sends. During the
burst only the sender's count increases. The gateway never saw the
lost copy and has no reason to repeat it toward the broker.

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
a 15-byte reply at 1.41611904 s. The eight-byte UDP header is
included in both sizes. Removing it leaves an 11-byte PUBLISH
and a seven-byte PUBACK.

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

Subtract the end of the burst from the retry time. The sensor waits
another 62.08656 ms after the link recovers because its timer runs
from the original send. A shorter timer could expire while the link
is still dropping every outgoing packet.
