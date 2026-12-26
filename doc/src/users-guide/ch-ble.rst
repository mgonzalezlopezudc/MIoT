Bluetooth Low Energy
====================

.. figure:: figures/landscapes/ble.png
   :alt: A suitcase passes a radio reader beside an airport conveyor.
   :align: center
   :width: 100%

A baggage reader hears a tag as a suitcase approaches. The first
packet tells it the tag's address. The sorting system needs the tag's
name. Can the reader get it before the suitcase goes by?

In this Bluetooth Low Energy (BLE) example, one question and one
reply are enough. A bike computer has a different job. It needs a
series of readings from the same crank sensor throughout a ride.
The two devices can agree on when and where to meet again.

Getting a name in three packets
-------------------------------

An **advertiser** announces its presence on a radio channel. A
**scanner** listens for these announcements. To hear one, the scanner
has to be tuned to the right channel when the packet starts and stay
there through its end. In the baggage example, the reader listens for
39 ms every 40 ms, rotating through channels 37, 38 and 39. A tag
sends a copy on each channel.

A **passive scan** stops at the announcement. If the advertiser has
put its name in the scan response, as these tags do, the scanner
needs to ask for it. In an **active scan**, the scanner can send a
request addressed to the advertiser. The advertiser replies on the
same channel. Neither device has to maintain a connection afterwards.

.. figure:: /showcases/applications/replay/packets/ble-scan.png
   :alt: Qtenv shows an advertisement from a baggage tag, the reader's scan request and the tag's response.
   :width: 100%

   Follow the direction changes in **Relevant Hops**. The first and
   third packets come from the tag. See the :doc:`baggage guide
   </showcases/applications/baggage/README>` to decode the name BAG-6.

Try the exchange with two stationary devices. After :doc:`building
MIoT </README>` in release mode, run these commands from the project
root. Each configuration writes to a separate directory.

.. code-block:: bash

   source setenv
   cd examples/ble
   results=$(mktemp -d)
   for config in Passive Active Connect Notify LostAck
   do
       miot --release -u Cmdenv -c "$config" -r 0 --result-dir="$results/$config" \
           --cmdenv-express-mode=false --cmdenv-event-banners=false \
           '--cmdenv-log-prefix=[%l] event=%e time=%t module=%M: ' > "$results/$config.log" 2>&1
   done
   grep -E 'BLE (air|report|name)' "$results"/{Passive,Active}.log

Both scanners report an address at 10.152 ms. Only the active scanner
reports the name **MI**, at 10.788 ms. The two letters make the reply
three bytes shorter than the one in the baggage capture.

.. list-table:: Active scan on channel 37 in the stationary example
   :header-rows: 1

   * - Packet
     - Bytes
     - Start (ms)
     - End (ms)
   * - ``ADV_IND``
     - 19
     - 10.000
     - 10.152
   * - ``SCAN_REQ``
     - 22
     - 10.302
     - 10.478
   * - ``SCAN_RSP``
     - 20
     - 10.628
     - 10.788

The LE 1M radio sends one bit per microsecond. The 61 bytes, including
radio overhead, occupy 488 µs. Each change of direction adds a 150 µs
gap measured from the **end** of the previous packet. Those gaps bring
the total to 788 µs. A scanner near the end of its listening window
can hear the address and still have too little time left to ask for
the name.

Meeting again on a data channel
-------------------------------

In ``Connect``, the listening device sends a connection request
(``CONNECT_IND``) after the advertisement. The initiator becomes the
**Central** and the advertiser becomes the **Peripheral**. The request
sets the timing and the map of usable data channels. Both controllers
can now calculate the next meeting without another advertisement.

A **connection event** starts at a scheduled time called the anchor.
The Central transmits first. The Peripheral can reply even when it
has no application data. Find the first six anchors in the Central's
log.

.. code-block:: bash

   grep -F 'scanner[0].controller: BLE event=' "$results/Connect.log" | head -6

Read ``anchor`` for the scheduled transmission time. The timestamp at
the start of the line tells you when the controller prepared for it.
Event 0 starts at 13.154 ms on data channel 4. Event 1 starts at
43.154 ms on channel 23. The 30 ms **connection interval** stays
constant while the channel selection algorithm chooses 4, 23, 21,
29, 30 and 30. Hopping can select the same channel twice in a row.

Who supplies the reading?
-------------------------

The Central starts each event. Either device can hold the data.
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

In ``Notify`` and ``LostAck``, the **Central supplies the reading**.
The module named ``scanner[0]`` runs the sensor. The module named
``advertiser`` runs the subscriber. Their names describe how they met.

.. code-block:: bash

   grep -E 'BLE (host event=16|sample=|duplicate)' "$results"/{Notify,LostAck}.log

The subscriber receives ``04 00 04 00 1b 03 00 01`` in event 16.
Read the two-byte fields low byte first.

* The first ``04 00`` gives the length of the four bytes that follow
  the Logical Link Control and Adaptation Protocol (L2CAP) header.
* The second ``04 00`` selects the fixed channel for the Attribute
  Protocol (ATT), which carries GATT operations.
* ATT opcode ``1b`` announces a notification, ``03 00`` selects
  handle 3 and ``01`` is the sample. The bike and scale attach
  different meanings to their own measurement bytes.

Why did the radio send one reading twice?
-----------------------------------------

A notification needs no ATT response. The link still acknowledges
packets. Each direction has its own one-bit **sequence number**
(``SN``). The receiver advertises the next sequence number it
expects (``NESN``) in the header of its return packet. Even a packet
with an empty payload can carry this acknowledgement.

.. figure:: figures/ble-retry.svg
   :alt: The Central sends sample 01 twice. The Peripheral accepts it once, loses the first acknowledgement on the return path and acknowledges the duplicate.
   :width: 100%

   In ``LostAck`` the Central misses the reply in connection event 16.
   The next event uses a different channel. The sequence number still
   identifies the repeated packet.

At 493.298 ms the subscriber has the reading. Its controller now
expects sequence number 1. The Central misses that information, so
30 ms later it sends sequence number 0 again. At 523.298 ms the
receiver logs ``BLE duplicate event=17``. It repeats its acknowledgement
and keeps the duplicate away from the host. Both logs contain exactly
one ``BLE sample=01`` line.

The number after ``BLE event=`` counts connection events. The number
in the log prefix counts simulation events across the whole network.
Use the former to compare the two controllers.

Choosing what to measure
------------------------

A crank reading can arrive quickly and still average over an entire
sprint. A valve keeps moving after the scale reports the target
weight. A baggage reader can receive several packets from one bag
while missing another entirely. Count the outcome the application
needs, then use the packet trace to explain it.

:doc:`ble-study` repeats all three experiments with different starting
times and interference. The simulations use an LE 1M packet model,
legacy advertising and one connection per connected pair. The example
services use a small attribute database. The readings and timings are
scenario choices. They do not establish device interoperability or
predict how a physical device will perform in the field.

.. toctree::
   :hidden:

   ble-study
