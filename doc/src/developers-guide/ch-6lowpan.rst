Fragmentation and reassembly
============================

.. figure:: figures/landscapes/dev-6lowpan.webp
   :figclass: chapter-scene
   :alt: An engineer fits two unequal strips together beside a receiver above the river.
   :align: center
   :width: 100%

   **At the river station.** The receiver has two pieces of one
   packet. How does it know where the second piece begins?

6LoWPAN adapts IPv6 to links with small frames. It can compress headers
and split a datagram into fragments, which the receiver must put back
together before delivering the IPv6 packet.

A sender has room for 104 bytes. The first fragment covers only
96 bytes of the packet, and the next carries offset 12. Which of
these numbers belongs in the reassembly buffer?

.. figure:: figures/openings/offset.svg
   :alt: A 112-byte datagram is split into bytes 0 through 95 and bytes 96 through 111. Wire offset 12 corresponds to byte 96.
   :align: center
   :width: 100%

   The offset counts eight-byte units in the original datagram. The link
   payload budget also has to accommodate the fragment header.

Place the next 16 bytes at **byte 96**. The offset on the wire
counts groups of eight. The 104-byte limit tells the sender how
much it can transmit in one frame.

Trace the :doc:`short ping </showcases/lowpan/doc/index>` to see
where the code converts between the two units. With compression,
the bytes a frame **covers** in the IPv6 packet can even outnumber
the bytes it **transmits**. See :doc:`/users-guide/ch-6lowpan` for
the header fields.

Where does the interface set the limit?
---------------------------------------

Start in ``linklayer/lowpan/LowpanLayer.cc`` at
:cpp:`processUpperPacket()`. For the native link,
:cpp:`LowpanNativeMacBase::prepareTransmission()` checks the source,
destination and PAN. It supplies the payload limit and delivery
deadline in :msg:`LowpanTransmissionReq`. The unicast header in
:cpp:`Ieee802154FrameFormat` is longer than the broadcast header.
Compute the budget for the chosen destination.

.. figure:: figures/dev-lowpan.svg
   :align: center
   :width: 100%
   :alt: The sender chooses a 104-byte link budget. The first fragment covers bytes 0 through 95. The second covers bytes 96 through 111.

   Subtract the link fields once to get the payload limit. Apply the
   fragment headers within that limit. Only original bytes advance
   the offset.

Plan the ranges
---------------

:cpp:`LowpanFragmenter::plan()` receives the original size, budgets
for the first and later frames, the encoded header length and the
length it replaces.

* If the encoded datagram fits, one range covers everything. The
  sender emits ``datagramAccepted`` without a ``fragmentSent`` event.
* For the full header in the ping example, the first 104-byte budget
  must hold a four-byte fragment header and one dispatch byte. The
  sender rounds the remaining 99 down to 96. The next offset is 12.
  A five-byte header accompanies the final 16 bytes.
* With compression the first range includes the **original** bytes
  represented by the compressed header. Counting only its encoded
  length would move the start of every later range.

Check the arithmetic directly in
:download:`LowpanFragmenter.cc </src/miot/linklayer/lowpan/LowpanFragmenter.cc>`.
For the full header the one-byte dispatch replaces zero original
bytes. A 103-byte datagram just fits. Add one byte and the fragmenter
has to make room for a fragment header as well.

.. code-block:: cpp

   using inet::lowpan::LowpanFragmenter;
   auto exact = LowpanFragmenter::plan(103, 104, 104, 1, 0);
   auto split = LowpanFragmenter::plan(104, 104, 104, 1, 0);
   auto echo = LowpanFragmenter::plan(112, 104, 104, 1, 0);

The first result is a single range ``(0, 103)``. The second gives
``(0, 96)`` and ``(96, 8)``. The third gives ``(0, 96)`` and
``(96, 16)``. Each pair is an offset and a length in **bytes**.
Only the header encoder converts 96 to 12. An empty plan means
the sender could not represent the datagram within these constraints.

Follow the frame to the queue
-----------------------------

:cpp:`LowpanBoundaryBase` checks that the bounded queue and MAC belong
to the same interface and domain. The prepared request carries a
deadline through queueing. The native MAC and managed bridge share
the completion path. For a terminal result the original packet is
borrowed during the callback. A listener that needs it later must
save its own copy.

In ``Expired``, node 0 issues 13 fragments and node 1 receives
none. All 13 exceed their 3 ms lifetime. Check the counters in
:doc:`/users-guide/lab-6lowpan` before diagnosing a radio loss.

The adaptation layer emits ``fragmentSent`` when it hands a fragment
down, before the lower layer decides whether it can send. A successful
unicast result indicates a matching link acknowledgement. A broadcast
result describes local transmission. Inspect the receiver to determine
whether the reconstructed IPv6 packet reached it.

Reconstruct the IPv6 datagram
-----------------------------

:cpp:`LowpanLayer::processFragment()` removes the fragment header.
For an IPHC first fragment the receiver expands the header before
inserting the range. For later fragments it multiplies the offset
by eight.

:cpp:`LowpanReassemblyTable::Key` combines interface, both PAN IDs,
source, destination, size and tag. The tag alone cannot identify a
datagram because two neighbors can choose the same value. The addresses
keep their data apart. For example, two
fragments with equal size and tag but different sources belong to
different contexts. Neither should complete the other's datagram. At admission
the table reserves the entire datagram size against the byte limit.

.. figure:: figures/ranges.svg
   :align: center
   :width: 100%
   :alt: The last sixteen bytes complete the packet. A repeat adds no bytes, a conflict blocks the key and an overlap restarts reassembly.

   Read each row independently. The top strip marks bytes 0–95
   already stored. The lower strip shows the new arrival. The two
   middle rows cover the same positions but carry different data.

In :cpp:`LowpanReassemblyTable::accept()` an identical repeat adds
no coverage. Conflicting data for the same range clears the stored
bytes and quarantines the key until expiry. A partial overlap restarts
the context with the new fragment. In the last row the receiver now
has bytes 88–111 and needs a new first fragment covering bytes 0–87.

After reassembly the layer checks the IPv6 packet, emits
``reassemblyCompleted`` and calls :cpp:`deliverIpv6()`. To verify
delivery to the intended socket, check the application as well.

Select a forwarding path
------------------------

The router in ``route.ini`` reassembles before IPv6 forwarding.
:par:`meshUnder` instead uses configured native next hops below IPv6.
:par:`nativeFragmentForwarding` allows eligible fragments to proceed
without waiting for full reassembly. It requires pacing, a declared
path of at most eight hops and compatible peers. The ingress allowlist
is empty by default.

:par:`nativeSelectiveRecovery` has separate state for retained data,
acknowledgements and missing fragments. It uses native unicast with
IPHC and excludes mesh operation. See
``tests/protocol/6lowpan/LowpanSelectiveRecovery.test`` for a setup
that exercises it. The basic ping uses none of these options.

For a change to the calculation start with
``tests/unit/LowpanFragmentation.test``. The controlled link in
``tests/module/LowpanCompressionBudget.test`` varies the space for
the first encoded header and checks the reconstructed data. Its
small budgets isolate the adaptation layer from radio timing.

An accepted datagram can still disappear on the next hop. In
:doc:`ch-recovery` we'll follow a numbered reading across two radio
links and see how a monitor decides when a route has recovered.
