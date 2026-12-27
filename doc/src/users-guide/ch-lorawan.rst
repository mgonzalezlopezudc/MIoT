LoRaWAN carries a reading across a wide area
============================================

.. figure:: figures/landscapes/lorawan.webp
   :figclass: chapter-scene
   :alt: A water meter in a stone basement lies within reach of two hilltop gateways.
   :align: center
   :width: 100%

   **Above the village.** Both gateways hear one transmission from the
   meter. How can the utility avoid counting the reading twice?

In :doc:`BLE <ch-ble>`, nearby devices meet at connection events.
A water meter in a basement sends a few bytes once a day. It can save
energy by sleeping between transmissions, but then the utility cannot
send a command whenever it wants. How does a reply reach a sleeping meter?

**LoRa** is the radio modulation used here. **LoRaWAN** is the protocol
that organizes devices, gateways and a network server around that radio.
An **uplink** goes from device to network. A **downlink** travels in the
other direction. LoRaWAN uses a star-of-stars topology. A device broadcasts
to any gateway in range, and gateways forward received copies to a server
over another network. The gateways are not IP routers for the radio frame.

.. figure:: figures/lorawan-path.svg
   :alt: One meter broadcasts a frame to two gateways. Both forward a report to the network server, which delivers one reading and schedules a reply through one gateway.
   :align: center
   :width: 100%

   One radio transmission can produce two gateway reports and one
   application reading. A downlink uses a selected gateway.

Why do two reports not mean two readings?
-----------------------------------------

Suppose gateways A and B hear the same meter. Each reports its received
frame and radio measurements to the server. The server groups copies
of the transmission and delivers the reading once. A later transmission
with a new frame counter is a different reading, even if its payload
bytes are identical. Confirmed traffic can also be retransmitted. Its
copies need handling without turning one reading into several.

Count the bytes in the example
------------------------------

The meter in :doc:`lab-lorawan` sends the 12-byte sequence ``00`` through
``0b`` on application port 10. Its radio transmission has 25 bytes. The
other 13 bytes are the LoRaWAN header, address and control fields, frame
counter, port and four-byte message integrity marker. The gateway reports
the entire radio frame, adding information about reception. It does not
construct a new 12-byte sensor reading for each gateway.

The server receives two reports, recognizes one transmission and hands the
12-byte value to its application. Three counts therefore answer three
different questions. The radio transmitted once, the server received two
reports, and the application received one reading. None alone measures
how many physical devices heard the signal.

The frame counter helps track session traffic. A message integrity check
helps a real LoRaWAN receiver detect unauthorized changes. Devices can
start with a provisioned session, called **activation by personalization**
(ABP), or obtain one by **over-the-air activation** (OTAA). The simulation
models these procedures but uses a simulation integrity marker and leaves
payloads visible. It is not a cryptographic interoperability test.

When can the server reply?
--------------------------

A **Class A** device opens two receive opportunities after an uplink,
called RX1 and RX2. Their timing starts at the end of the transmission.
If it receives a suitable downlink in RX1 it need not open RX2. A gateway
must receive the server's command early enough to prepare and transmit
at the scheduled time. If both opportunities are missed, a queued reply
must wait for another uplink. The network cannot wake the device on demand.

In the :doc:`lab <lab-lorawan>`, the meter's uplink ends at 1.061696 s.
RX1 starts one second later and RX2 two seconds later. The server needs
time to collect and choose between gateway reports. A long return path
can therefore miss RX1 even though the reading arrived successfully.
Join exchanges have different receive delays. Do not apply these two
numbers to every Class A exchange.

How does the radio rate change the trade-off?
---------------------------------------------

A LoRa **data rate** selects radio parameters, including a spreading
factor and bandwidth. Increasing the spreading factor by one doubles
the symbol duration at a fixed bandwidth. In the example's European
profile DR5 uses spreading factor 7 and DR0 uses 12, both at 125 kHz.
A symbol lasts 1.024 ms at DR5 and 32.768 ms at DR0. Would a frame
then take 32 times as long to transmit? That depends on how many
symbols it takes to encode the frame at each rate.

Consider the same 25-byte uplink in the two supplied examples. At DR5 it
occupies the radio for 61.696 ms. At DR0 it occupies it for 1,482.752 ms.
Dividing each airtime by the symbol duration gives 60.25 and 45.25
symbol periods respectively, including the preamble. The slower frame
takes about **24 times** as long. It can be decoded at a weaker signal
under this model's sensitivity thresholds, but the longer airtime also
gives interfering traffic more opportunity to overlap it. Range and
battery life depend on more than the chosen rate.

Regional parameters define available channels, rates and payload limits.
A real deployment also has to respect applicable spectrum rules. This
model uses simplified accounting and radio assumptions. Consult
`LoRaWAN L2 1.0.4 <https://resources.lora-alliance.org/getting-started-with-lorawan/ts001-1-0-4-lorawan-l2-1-0-4-specification>`__
and `regional parameters RP002-1.0.4 <https://resources.lora-alliance.org/technical-specifications/rp002-1-0-4-regional-parameters>`__
for the protocol and regional definitions.

Try the :doc:`timed reply lab <lab-lorawan>`, then see how a constrained
frame can carry IPv6 using :doc:`SCHC <ch-schc>`. The
:doc:`field studies </showcases/lorawan/doc/index>` apply these ideas to
water meters, refrigeration and waste collection.
