LoRaWAN in the field
====================

A refrigerator probe has a small battery and a long way to send a
few bytes. In these examples **LoRa** is the radio technology that
carries the bytes. **LoRaWAN** is the network protocol that lets
a device reach a network server through any gateway in range. The
device can send an **uplink** to the network and briefly listen for
a **downlink** in return. This way of arranging receive windows after
an uplink is called **Class A**.

Suppose the probe sends a warm alarm. Two gateways
can hear the same radio transmission and each can forward a report
to the network server. The server combines the copies and delivers
one reading to the operator. A packet view can therefore show several
rows even though the application saw one alarm.

For the underlying protocol and a guided timing experiment, see the
:doc:`LoRaWAN chapter </users-guide/ch-lorawan>` and
:doc:`lab </users-guide/lab-lorawan>`. For carrying IPv6 datagrams over
this path, continue to :doc:`SCHC </users-guide/ch-schc>`.

The three investigations follow this path to answer different questions.
A water meter tests whether a gateway can decode a distant signal. A
refrigerator tests when an alarm reaches the desk and when the device
receives confirmation. A bin survey tests whether synchronized uploads
arrive in time for a collection decision.

.. figure:: path.svg
   :alt: A probe broadcasts one 23-byte frame. Gateways A and B each forward a 78-byte report. The server delivers one 10-byte application reading.
   :width: 100%

   In the refrigerator study both gateways hear the probe. The dashed
   paths show one broadcast. The two solid paths to the server carry
   separate packets. The desk runs on the server host.

Why the network has to wait for the device
------------------------------------------

The probe can switch off its receiver between reports. After sending,
it listens at two agreed times, called **RX1** and **RX2**. A successful
reply in RX1 lets it skip RX2. A gateway needs to know when to start
transmitting, so a command from the server has a deadline even when
the application is willing to wait.

Try the numbers from the :download:`two-window example
</examples/lorawan/omnetpp.ini>`. Measure from the end of the uplink.
The first reply is due one second later. The reports take 10 ms to
reach the server, which spends 20 ms collecting copies and 5 ms
deciding. The gateway needs 10 ms to prepare. Can a command that
spends 1.2 s on the return path arrive in time?

.. figure:: windows.svg
   :alt: The first window allows 955 ms on the return path. The second allows 1,955 ms.
   :width: 100%

   The two bars end at the scheduled transmission starts. Subtract
   the same 45 ms from each deadline to get the return path budget.

A 1.2 s return misses RX1 but fits RX2. In ``FirstWindow`` the return
takes only 10 ms. In ``SecondWindow`` it takes 1.2 s. In ``TooLate``
it takes 2.2 s and the server keeps the reply for a later uplink.
These timings belong to the two-window example. The refrigerator
study below has its own gateway paths and radio settings.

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

A gateway report is evidence that a gateway decoded a frame. A desk
reading requires the subsequent server decision. These stages can
occur at different times. Follow the sample across both stages and
count the delivered readings at the desk. Each caption identifies
the configuration. The line above the packet rows shows the active regular expression. An apostrophe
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

Each pair uses the same local measurements, allowing its radio or
reporting policy to be compared on the same input. The studies start
with provisioned sessions, fixed data rates and three EU868 uplink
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
