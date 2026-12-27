Bluetooth Low Energy
====================

.. figure:: figures/landscapes/ble.webp
   :figclass: chapter-scene
   :alt: A suitcase passes a radio reader beside an airport conveyor.
   :align: center
   :width: 100%

   **On the baggage belt.** A tag is close enough to hear for a
   limited time. Can the reader learn its name as well as its address?

A baggage tag and a bike sensor can both use **Bluetooth Low Energy
(BLE)** without running IP. The bag may pass the reader only once.
A bike computer needs a series of measurements from the same crank
sensor throughout a ride. That difference leads to two ways of using
the radio. The baggage reader can ask for more information as soon
as it hears an announcement. The bike computer can arrange a series
of meetings.

Getting a name in three packets
-------------------------------

An **advertiser** announces its presence on a radio channel. A
**scanner** listens for these announcements. To hear one, the scanner
has to be tuned to the right channel when the packet starts and stay
there through its end. In the baggage example, the reader listens for
39 ms every 40 ms, rotating through channels 37, 38 and 39. A tag
sends a copy on each channel. The copies create several opportunities
to meet, but a reader listening on a different channel cannot receive
a particular copy.

A **passive scan** stops at the announcement. If the advertiser has
put its name in the scan response, as these tags do, the scanner
needs to ask for it. In an **active scan**, the scanner can send a
request addressed to the advertiser. The advertiser replies on the
same channel. Neither device has to maintain a connection afterwards.

Imagine that the tag's advertisement occupies 152 µs. The request
takes 176 µs and the response takes 160 µs. Leave 150 µs for each
change of direction. How much listening time must remain **after**
the advertisement ends?

The scanner still needs 150 + 176 + 150 + 160 = **636 µs**. If the
reader leaves the channel in 500 µs it can learn the address yet
miss the name. These numbers come from a stationary pair with a
two-letter name. A longer name takes more time on the same radio.

.. figure:: figures/ble-scan-budget.svg
   :alt: After an advertisement, two 150-microsecond gaps, a 176-microsecond request and a 160-microsecond response need 636 microseconds. An illustrative window with 500 microseconds remaining ends during the response.
   :align: center
   :width: 100%

   The 500 µs window covers both gaps and the request, but ends before
   the response is complete. See :doc:`lab-ble` for the packet sizes.

Meeting again on a data channel
-------------------------------

To set up a connection, the listening device sends a connection request
(``CONNECT_IND``) after the advertisement. The initiator becomes the
**Central** and the advertiser becomes the **Peripheral**. The request
sets the timing and the map of usable data channels. Both controllers
can now calculate the next meeting without another advertisement.
The resulting schedule gives the pair repeated opportunities to
exchange data. A sensor reading waits until a suitable event can
carry it.

A **connection event** starts at a scheduled time called the anchor.
The Central transmits first. The Peripheral can reply even when it
has no application data.
Both radios can sleep between events if they have no other work.

Who supplies the reading?
-------------------------

The radio role describes who starts the exchange. Either role can
measure a physical quantity or run the application that consumes it.
The **Generic Attribute Profile** (GATT) describes how a client
finds and uses values on a server. A sensor acting as a server
exposes a measurement as a *characteristic*. The client refers to
the stored value by a number called a *handle*.

In the :doc:`bike </showcases/applications/cadence/README>` and
:doc:`espresso </showcases/applications/espresso/README>` runs, the
Central is the client. It discovers the measurement at handle 3 and
writes 1 to the client configuration descriptor at handle 4. This
enables **notifications**. The Peripheral can now send a reading
whenever it has one ready and a connection event gives it a turn.

Reverse the roles. A Central that measures temperature can notify
a Peripheral that subscribes to it. The Central still opens the radio
event. The Peripheral now acts as the application client.

Why did the radio send one reading twice?
-----------------------------------------

The Attribute Protocol (ATT) carries the notification. It requires
no response to that notification. At the lower link layer,
each packet is still acknowledged. Each direction has its own one-bit
**sequence number**
(``SN``). The receiver advertises the next sequence number it
expects (``NESN``) in the header of its return packet. Even a packet
with an empty payload can carry this acknowledgement.

.. figure:: figures/ble-retry.svg
   :alt: The Central sends sample 01 twice. The Peripheral accepts it once. Its first acknowledgement is lost and it acknowledges the duplicate.
   :width: 100%

   In ``LostAck`` the Central misses the reply in connection event 16.
   The next event uses a different channel. The sequence number still
   identifies the repeated packet.

Read across the two events. If the return packet disappears, the
sender still has sequence number 0 outstanding. The receiver has
already moved on to 1. When the packet arrives again the receiver can
acknowledge it without passing another copy to the application.

Predict how many samples the host will see and how many transmissions
the radio will make in :doc:`lab-ble`. Now move the collector from a
nearby phone to a tower across the valley. In :doc:`ch-lorawan` we'll
ask when the sensor can hear a reply from that far away.
