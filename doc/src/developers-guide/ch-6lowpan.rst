Fragmentation and reassembly
============================

.. figure:: figures/dev-lowpan.svg
   :width: 100%
   :alt: The sender chooses a 104-byte link budget. The first fragment covers bytes 0 through 95. The second covers bytes 96 through 111.

The :doc:`short ping </showcases/lowpan/doc/index>` has 112 IPv6
bytes. Why does the second fragment carry offset 12 when it begins
at byte 96? The offset counts units of eight in the original datagram.
The radio budget counts bytes in the encoded frame. The fragmenter
works with both.

Plan the ranges
---------------

Start in ``linklayer/lowpan/LowpanLayer.cc`` at
:cpp:`processUpperPacket()`. For the native link,
:cpp:`LowpanNativeMacBase::prepareTransmission()` checks the source,
destination and PAN. It supplies the payload limit and delivery
deadline in :msg:`LowpanTransmissionReq`. The unicast header in
:cpp:`Ieee802154FrameFormat` is longer than the broadcast header.
Compute the budget for the chosen destination.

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

Follow the frame to the queue
-----------------------------

:cpp:`LowpanBoundaryBase` checks that the bounded queue and MAC belong
to the same interface and domain. The prepared request carries a
deadline through queueing. The native MAC and managed bridge share
the completion path. For a terminal result the original packet is
borrowed during the callback. A listener that needs it later must
save its own copy.

The ``Expired`` configuration in :doc:`/users-guide/ch-6lowpan` is a
useful example. Node 0 issues 13 fragments. All 13 fail with the
3 ms lifetime and node 1 receives none. A ``fragmentSent`` event
precedes the lower layer's decision. A successful unicast result
indicates a matching link acknowledgement. For broadcast the result
describes local transmission. Neither counter proves IP delivery.

Reconstruct the IPv6 datagram
-----------------------------

:cpp:`LowpanLayer::processFragment()` removes the fragment header.
For an IPHC first fragment the receiver expands the header before
inserting the range. For later fragments it multiplies the offset
by eight.

:cpp:`LowpanReassemblyTable::Key` combines interface, both PAN IDs,
source, destination, size and tag. Two neighbors can use the same
tag. Including the addresses keeps their data apart. At admission
the table reserves the entire datagram size against the byte limit.

An identical repeat of a range adds no coverage. Different data for
the same range quarantines that key. A partial overlap restarts the
context with the new fragment. After reassembly the layer checks the
IPv6 packet, emits ``reassemblyCompleted`` and calls :cpp:`deliverIpv6()`.
For delivery to the intended socket check the application as well.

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
