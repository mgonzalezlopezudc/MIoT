Water meters | Did the leak warning arrive?
===========================================

A water meter can detect a possible leak locally while the utility
desk remains unaware of it. The distant meter in this study displays
**47,706 litres** and a warning triangle. The nearby meter continues
to report every three hours, confirming that the desk receives some
traffic. The question is whether a gateway can decode the distant
meter's signal.

`Compare the two runs <../replay/index.html#water>`_ at 24 h 13 s.
**FastMeters** uses DR5 at both devices. **EdgeMeter** changes the
distant meter to the slower DR2. The two rates give the receiver
different sensitivity thresholds and occupy the channel for different
durations. The warning reaches the utility in the DR2 run.

How the meter decides
---------------------

The `OY1310 water meter manual <https://arcobel.com/media/datasheets/Manual%20OY1310.pdf>`_
describes three-hour reporting and a latched leak alarm after sustained
flow. Here each meter adds an hourly volume to a running total and
sends the total every third hour. At the near site several hours have
zero consumption. At the distant site, **24 successive nonzero hourly
increments** set a flag. The final three hours have no consumption,
but the flag remains set. This approximation cannot distinguish
continuous flow from intermittent draws in every hour. A technician
would need to investigate.

Can the gateway decode it?
--------------------------

Gateway A is 1.6 km from the distant meter horizontally. At the
alarm transmission its received power is **−127.35 dBm**. A value
closer to zero means more power. Compare this received power with the
threshold for each data rate. A signal below the threshold is too weak
for the modeled receiver, even when the channel is otherwise clear.

.. figure:: meter.svg
   :alt: At −127.35 dBm the alarm falls 4.35 dB short at DR5 and clears the DR2 threshold by 4.65 dB.
   :width: 100%

   The signal follows the same path. The lower rate uses a larger
   spreading factor (SF), which increases the duration of a symbol.
   The modeled receiver can then decode a weaker signal.

Find the first difference in Qtenv
----------------------------------

The figure predicts failure at DR5 and reception at DR2 for gateway A.
Run each configuration to **86413 s** in Fast mode to check the
prediction. In **Message/Packet Traffic** filter for ``86.412[.]``
with regular expressions enabled. Compare sender event numbers to
separate the original uplink from any gateway report.

.. figure:: ../replay/packets/fastmeters-packets.png
   :alt: FastMeters shows seven radio paths at sender event 500 and no gateway report.
   :width: 100%

   **FastMeters.** All seven rows belong to event #500. One signal
   reaches the simulated radios at the other device and the two
   gateways. Neither gateway sends a report. The other meter has
   no forwarding role.

.. figure:: ../replay/packets/edgemeter-packets.png
   :alt: EdgeMeter shows the seven paths of event 584 followed by a 78-byte report from gateway A at event 597.
   :width: 100%

   **EdgeMeter.** Event #584 starts one uplink at 86,412 s. Look
   at the last row. Event #597 sends a new 78-byte packet from
   gateway A to the server. Gateway B is 2.9 km away and still
   misses the frame.

.. figure:: edgemeter-forward.png
   :alt: The distant meter displays its warning. Gateway A has sent the report and the desk still shows zero active alarms.
   :width: 100%

   Pause **EdgeMeter** at 86412.375 s. The report is on the upper
   link. The server still says **0 active**. The orange triangle
   belongs to the meter, which detected the condition locally.

Read the application bytes
--------------------------

Gateway reception is one step on the way to the desk. Switch to
**Log** and follow ``LoRa TX``, ``Forward`` and ``Site`` for the
same reading. The forwarder's ``wire`` field records the radio frame
in hexadecimal. The ten bytes after port ``0a`` carry the sample.
Decoding them connects the delivered value to the meter that sent it.

.. figure:: edgemeter-action.png
   :alt: The EdgeMeter log shows a DR2 transmission, gateway 0 receiving at −127.35 dBm and the desk marking site 1 for action.
   :width: 100%

   The desk records ``action=1`` at 86412.405693 s. Of the 405.693 ms
   since sampling, 370.688 ms went to the uplink.

.. list-table:: Decode the warning, least significant byte first
   :header-rows: 1

   * - Site
     - Sample time
     - Meter register
     - Alarm
   * - ``01``
     - ``8c 51 01 00``
     - ``5a ba 00 00``
     - ``01``
   * - Meter 1
     - 86,412 s
     - 47,706 L
     - Set

What did the extra coverage cost?
---------------------------------

.. list-table:: Distant meter over 27 hours and one minute
   :header-rows: 1

   * - Configuration
     - Radio rate
     - Delivered
     - Uplink airtime
     - First warning at desk
   * - FastMeters
     - DR5 (SF7)
     - 0 of 9
     - 0.555264 s
     - None
   * - EdgeMeter
     - DR2 (SF10)
     - 9 of 9
     - 3.336192 s
     - 24 h 12.406 s

In **EdgeMeter**, both gateways hear each of the nine nearby reports
and gateway A hears each distant report. That produces 18 + 9 = 27
gateway copies for 18 distinct readings. Each distant transmission
uses 308.992 ms more airtime at DR2. The slower rate improves reception
in this scenario while increasing transmit time. Battery life also
depends on the receiver, sleep current and sensor workload.

Try shortening the link while keeping DR5. From ``showcases/lorawan``
run the following with the MIoT environment active.

.. code-block:: bash

   miot --release -u Cmdenv -c FastMeters -r 0 \
       '--*.device[1].mobility.initialX=800m' --result-dir="$(mktemp -d)"

The desk now receives all 18 readings, and gateway A's three ``weak``
counters are zero. The shorter configured path provides enough signal
at DR5 in this run. Physical position comes from the configuration.
Moving the Qtenv icon changes the diagram alone.
