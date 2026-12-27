Refrigeration | Who saw the warm spell?
=======================================

A refrigerator can warm and cool between routine network reports.
`Pause the replay <../replay/index.html#cold>`_ at 11 minutes. One
desk still shows **3.9 °C**. The other shows **9.8 °C** and a warm
alarm. By the next routine update both will show 4.2 °C. Both probes sample the same air temperature. Why does only one desk
learn of the warm spell?

A gap between reports
---------------------

`eEAT's refrigerator logger <https://eeat-haccp.io/en/haccp-functionalities/connected-temperature-data-logger>`_
uses LoRaWAN and describes a default 20-minute recording interval.
Here both loggers sample air temperature every minute, starting at
1 s, and send a routine reading every 20 minutes. The test trace
represents a cabinet opened during restocking. It is a prescribed
air temperature trace with no model of the food or thermostat.

.. figure:: ../replay/packets/periodic-routine.png
   :alt: Six UDP reports in Periodic form three pairs at about 1, 1201 and 2401 seconds.
   :width: 100%

   **Periodic** at 2402 s. Filter the packet view for ``LoRa report``.
   Read the rows in pairs. A and B forward the same sample from
   different source addresses. The desk receives just three
   temperatures, all outside the warm spell.

**LocalAlarm** retains the routine schedule and counts consecutive
samples above 8 °C. The probe measures 8.4 °C at 481 s, 9.2 °C at
541 s and 9.8 °C at 601 s. The third sample triggers a confirmed
uplink. Before following the packets, predict the earliest alarm
time. The rule cannot trigger before 601 s because it needs all three
samples. The two minutes since the first warm sample dominate the
subsequent radio and network delay in this run.

Two copies and one reply
------------------------

.. figure:: alarm.svg
   :alt: The probe sends one alert through two gateways. The desk updates at 601.148 s and gateway A acknowledges the uplink in RX1.
   :width: 100%

   The two reports arrive about three microseconds apart. The server
   collects both before deciding. The desk can act while the probe
   is still waiting for its receive window.

Run **LocalAlarm** to 602.2 s in Fast mode. In **Message/Packet
Traffic** use the regular expression ``60[12][.]``. The original
uplink should produce a report from each gateway and one application
delivery. Read the rows in time order to follow the subsequent reply.

.. figure:: ../replay/packets/localalarm-packets.png
   :alt: Qtenv shows one uplink at event 56, gateway reports at 68 and 73, the return command at 88 and a downlink at 97.
   :width: 100%

   Five distinct sender event numbers appear in the table.
   Use **Name** to distinguish the two radio frames from the three
   packets on the wired links.

* **#56** sends the 23-byte confirmed frame. Six rows show the paths
  into the three radio chains at each gateway.
* **#68 and #73** send 78-byte reports to the two interfaces of the
  same server. It validates one uplink with frame counter 1 and
  delivers **one** reading at 601.148153 s.
* **#88** sends a 67-byte command back to A. The server chooses A
  because it reported the better signal-to-noise ratio. Its command
  carries the 12-byte acknowledgement (ACK) and the transmit time.
* **#97** sends that ACK over the air. The rows to B show other radio
  paths for the same send. The probe is the intended receiver.

.. figure:: localalarm-command.png
   :alt: Qtenv shows the 9.8 °C probe and a command travelling from the server with one active alarm back to gateway A.
   :width: 100%

   Pause at 601.154 s to catch the command on the upper link. The
   server already shows **2 readings** for the startup sample and
   the alert. **1 active** means the desk has raised the alarm.

Why the acknowledgement comes later
-----------------------------------

A Class A device briefly listens after it transmits. The first
receive window, RX1, opens about one second after the **end** of the
uplink in this run. The server uses A's local receive timestamp of
601.113152836315 s. Adding one second gives the scheduled start
602.113152836315 s. The ACK takes another 72.192 ms on air.

.. figure:: localalarm-action.png
   :alt: Two successful radio receptions precede validation, an RX1 reservation, application delivery, gateway transmission and successful downlink reception.
   :width: 100%

   In **Log**, ``copies=2`` is the server's view. The ``ack=0`` on
   that line belongs to the incoming uplink. Look farther down for
   ``Gateway TX`` and the successful reception at 602.185346 s.
   The probe's final ``acknowledged`` scalar is 1.

When the probe cools to 7.5 °C at 841 s, it sends a clearance
without requesting confirmation. The desk clears the alarm at
841.148153 s. The two extra uplinks increase total probe transmit
time from 339.456 to 565.760 ms over the 41-minute run.

The alarm rule determines when the probe acts, and the Class A receive
window determines when it can hear the acknowledgement. The threshold
and sample count are example settings. The simulation tracks cabinet
air and makes no food safety assessment. The radio ACK confirms network
receipt. Whether a member of staff saw the warning remains unknown.
