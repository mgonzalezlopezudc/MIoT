LoRaWAN in the field
====================

A refrigerator probe sends a single alarm. Qtenv lists six uplink
rows, two reports and a reply. How many times does the operator see
the alarm? **Once.** The rows describe different stages of the same
exchange. Follow one reading from the probe to the desk, then use
the same technique to investigate a silent water meter or a missing
bin report.

.. figure:: path.svg
   :alt: A probe broadcasts one 23-byte frame. Gateways A and B each forward a 78-byte report. The server delivers one 10-byte application reading.
   :width: 100%

   In the refrigerator study both gateways hear the probe. The dashed
   paths show one broadcast. The two solid paths to the server carry
   separate packets. The desk runs on the server host.

Choose an investigation
-----------------------

.. toctree::
   :maxdepth: 1
   :hidden:

   water
   cold
   bins

* :doc:`Water meters <water>` — See how the warning at 47,706 litres
  reaches the utility when the distant meter uses a slower radio rate.
* :doc:`Refrigeration <cold>` — Trace a 9.8 °C alarm through two gateways and
  find out who receives the acknowledgement.
* :doc:`Waste collection <bins>` — Measure the overlap between two transmissions
  and decide which bins the dispatcher should mark for pickup.

`Open the offline replay <../replay/index.html>`_ and select a study.
**Key moment** aligns the two runs at the same instant. Press **Play**
there to start at zero. Use the arrows to step between transmissions
and deliveries. **Radio and delivery events** lets you jump to a
specific reading. Open **Packet exchange in Qtenv** for two fixed
captures and a link to the study guide. The replay shows elapsed time
in hours, minutes and seconds. The packet inspector reports seconds
from the same origin.

Read a Qtenv packet capture
---------------------------

Start with the highlighted times in the individual guides. Select
a capture to read the full-size text. The screenshots use OMNeT++
6.5.0, INET 4.8.0, the MIoT release build, run 0 and seed set 0.
The packet tables are crops of Qtenv's **Message/Packet Traffic**
view. The text strips come from its **Log** view.

#. **Find the sender event.** In these runs a device hands one
   23-byte uplink to the radio medium. Qtenv can show several paths
   for that event. Each gateway has three receive chains. A path to
   another device can appear too, even when its radio is asleep.
#. **Look for a new packet.** A gateway that decodes the uplink sends
   a **LoRa report** to the server over UDP port 1700. Compare
   **Relevant Hops** and **Name**. The report carries the original 23
   bytes, 20 bytes of gateway metadata and 35 bytes of PPP, IPv4 and
   UDP overhead. That explains the 78 bytes in **Length**.
#. **Check delivery.** The server collects copies for 20 ms and spends
   5 ms making its decision. Look for ``Validated`` and then ``Site``
   in **Log**. The latter records what reached the desk. **Sending
   Time** in the table gives the start of a hop.
#. **Follow a reply.** A Class A device listens for a downlink after
   an uplink. Only the refrigerator alert asks for confirmation here.
   A **LoRa command** travels from server to gateway before the
   gateway sends the radio **LoRa downlink**.

Each caption identifies the configuration. The line above the
packet rows shows the active regular expression. An apostrophe
groups digits in Qtenv, so ``86'412.000`` means 86,412 seconds.
In a filter, ``[.]`` matches the decimal point and an unescaped
dot can match a digit separator. Event numbers identify events
within a particular run.

Repeat the captures
-------------------

After building MIoT, run the following from the project root.

.. code-block:: bash

   source setenv
   python3 showcases/lorawan/verify.py --mode release
   cd showcases/lorawan
   miot --release -u Qtenv -c LocalAlarm -r 0

Choose **Run Until**, enter ``602.2`` seconds and select **Fast**.
In the network log inspector select **Message/Packet Traffic**, open
**Filter** with **Ctrl+H**, enable **Regular expression** and enter
``60[12][.]``. Widen the time and hop columns. Switch to **Log** and
filter for ``Site 0 sampled=601`` to see the application delivery.
Use **Fast** while recording the exchange. Express mode can skip the
log entries needed here. A time between events stops the simulation
before the next event, so the clock can still show the previous one.

The :download:`six-case check <../verify.py>` prints its output
directory. Each case produces a log, scalars, vectors and a CSV
export. The replay uses the recorded transmit times and the sensor
and desk vectors, rounded to microseconds. The airtime display
sums time spent transmitting across the indicated devices. Two bins
transmitting together each contribute their full duration.

What the model represents
-------------------------

The :download:`field applications <../FieldApps.ned>` replace the default
sensor and sink in the :download:`two-gateway network <../../../examples/lorawan/LoRaNetwork.ned>`.
The sensor passes ten application bytes to the Class A medium access
control layer (MAC). One byte identifies the site, four give the sample
time in whole seconds, four carry the value and one carries the alarm
flag. Multibyte fields use little-endian order. Ports 10, 11 and 12
carry litres, tenths of a degree Celsius and percent full respectively.
The format is specific to these examples.

Each pair uses the same local measurements. The studies start with
provisioned sessions, fixed data rates and three EU868 uplink
channels. Each device has a 1% transmit budget per modeled band.
Each gateway has a 1% transmit budget. The gateway antennas are
20 m high and the devices are at 1 m.

The :download:`configuration <../omnetpp.ini>` gives the sample sequences
and radio coordinates. Qtenv icon positions are schematic. Changing
them leaves the physical links unchanged. The INET distance-loss
model uses exponent 3.25 and 8 dB of system loss for all links.
The readings, site coordinates, radio conditions and operating rules
are illustrative. The model omits building geometry, fading and
capture of a stronger frame during a collision. Integrity markers
stand in for cryptography.
