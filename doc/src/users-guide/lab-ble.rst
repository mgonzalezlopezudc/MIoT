Follow a Bluetooth LE exchange
==============================

:doc:`Bluetooth Low Energy <ch-ble>`  ·  :doc:`Lab setup </README>`

An airport reader must learn a bag's name before the bag leaves.
The tag puts that name in its scan response. Which scanner will
succeed if both scanners hear the advertisement and only one asks
a follow-up question?

Read an advertisement and a name
--------------------------------

.. figure:: /showcases/applications/replay/packets/ble-scan.png
   :alt: Qtenv shows an advertisement from a baggage tag, the reader's scan request and the tag's response.
   :width: 100%

   Follow the direction changes in **Relevant Hops**. The first and
   third packets come from the tag. See the :doc:`baggage guide
   </showcases/applications/baggage/README>` to decode the name BAG-6.

A stationary pair makes the timing easier to inspect than the moving
baggage tags. After :doc:`building MIoT </README>` in release mode,
run the configurations from the project root. The loop gives each run
a separate result directory and captures its event log. The first
search selects the discovery observations from the two scan modes.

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

Both scanners hear the advertisement and report its address at
10.152 ms. The active scanner then asks for the additional data and
reports the name **MI** at 10.788 ms. The passive scanner stops after
the advertisement, so its log has no name from the scan response. The
two-letter name makes that response three bytes shorter than the one
in the baggage capture.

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

The table accounts for the time between the advertisement and the
name. LE 1M sends one bit per microsecond, so the 61 bytes including
radio overhead occupy 488 µs. Each direction change adds a 150 µs gap
measured from the **end** of the previous packet. The two gaps bring
the exchange to 788 µs.

Suppose the advertisement finishes with 500 µs left in the listening
window. The two gaps, request and response in this trace need 636 µs,
so the scanner can hear the address and still lack time for the name.
This calculation uses the sizes and timing in the trace. Other packet
sizes and radio settings change the budget.

Locate a connection event
-------------------------

In ``Connect`` the scanner initiates a connection and becomes the Central.
Find the first six anchors in the Central's
log.

.. code-block:: bash

   grep -F 'scanner[0].controller: BLE event=' "$results/Connect.log" | head -6

Each line contains two useful times. ``anchor`` is the scheduled
transmission time, while the log prefix records when the controller
prepared for it. Event 0 starts at 13.154 ms on data channel 4 and
event 1 starts at 43.154 ms on channel 23. Their difference gives
the 30 ms **connection interval**. The first six selected channels
are 4, 23, 21, 29, 30 and 30. The fixed interval determines *when*
to meet. Channel selection determines *where* to meet, and can choose
the same channel in consecutive events.

Count application handoffs
--------------------------

In ``Notify`` and ``LostAck``, the **Central supplies the reading**.
The module named ``scanner[0]`` runs the sensor. The module named
``advertiser`` runs the subscriber. Their names describe how they met.

.. code-block:: bash

   grep -E 'BLE (host event=16|sample=|duplicate)' "$results"/{Notify,LostAck}.log

The search selects the host event, sample and duplicate messages from
both runs. Start with the subscriber's event 16 payload,
``04 00 04 00 1b 03 00 01``. Its two-byte fields place the low byte
first, so ``04 00`` represents the number four.

* The first ``04 00`` gives the length of the four bytes that follow
  the Logical Link Control and Adaptation Protocol (L2CAP) header.
* The second ``04 00`` selects the fixed channel for the Attribute
  Protocol (ATT), which carries GATT operations.
* ATT opcode ``1b`` announces a notification, ``03 00`` selects
  handle 3 and ``01`` is the sample. The bike and scale attach
  different meanings to their own measurement bytes.

In ``LostAck``, the subscriber receives the reading at 493.298 ms and
its controller changes the expected sequence number to 1. The Central
misses that acknowledgement. With no confirmation, it sends sequence
number 0 again at the next event, 30 ms later. The subscriber recognizes
the old number at 523.298 ms and logs ``BLE duplicate event=17``. It
repeats the acknowledgement and keeps the duplicate away from the host.
Both ``Notify`` and ``LostAck`` therefore contain exactly one
``BLE sample=01`` line, even though the latter repeats the packet.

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

:doc:`ble-study` takes this question further. It repeats all three
experiments with different starting times and interference, and compares
application outcomes with the additional work caused by faster reports.
The simulations use an LE 1M packet model, legacy advertising and one
connection per connected pair. The example services use a small attribute database. The readings and timings are
scenario choices. They do not establish device interoperability or
predict how a physical device will perform in the field.
