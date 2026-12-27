Can one ping fit in a frame?
============================

A radio frame has a finite byte budget. An IPv6 ping may fit after
its headers are compressed, while the same ping with a full header
needs multiple frames. What should the sender's counters show in
each case?

A ping sends an IPv6 echo request and waits for a reply. 6LoWPAN can
shorten the headers by omitting fields the receiver can reconstruct.
If the result still exceeds the frame budget, it splits the datagram
into **fragments** carried in separate frames. This experiment holds
the ping size fixed and changes header encoding, so the byte budget
gives a prediction to check against frame and reassembly counts.

How the nodes interact
----------------------

.. figure:: network.svg
   :align: center
   :width: 100%
   :alt: An echo request and reply cross the same fixed radio link. Both carry 64 bytes of echo data.

   Count the request at node 0 and its reassembly at node 1. The
   ping timer also covers the return trip.

The two stationary nodes use extended IEEE 802.15.4 addresses. At
10 ms node 0 sends one ping. In ``Compressed`` the receiver can infer
parts of the link-local IPv6 addresses from the frame. ``FullHeader``
sets :par:`headerCompression` to ``"none"``.

How much room does the request need?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

The link allows 127 bytes per frame. A 21-byte header and two-byte
frame check sequence leave **104 bytes**. Add the IPv6 header
(40 bytes), ICMPv6 echo header (8 bytes) and data (64 bytes).
The uncompressed packet needs 112 bytes, plus a one-byte dispatch
that identifies the encoding. It exceeds the budget by nine bytes
even before the fragment headers are added.

.. figure:: frames.svg
   :alt: A compressed request fits in one frame. The full header requires two fragments covering 96 and 16 bytes of the original IPv6 datagram.
   :align: center
   :width: 100%

   The bars measure how many of the original 112 bytes the receiver
   can reconstruct. In the top row it reconstructs the whole packet
   from fewer bytes on the link. The lower row needs two frames.

Results
-------

One frame or two?
~~~~~~~~~~~~~~~~~

The compressed request fits in one frame, so expect one successful
data frame and zero fragments. The full header exceeds the budget, so
expect two fragments and a completed reassembly at the receiver.
Compare ``fragmentSent:count`` and
``nativeFrameTransmissionSucceeded:count`` at
``node[0].wlan[0].lowpan`` to test the first part of that prediction.

.. list-table:: One request and one reply in 500 ms, run 0
   :header-rows: 1

   * - Configuration
     - Node 0 fragments sent
     - Node 0 successful data frames
     - Node 1 reassemblies
     - Round trip (ms)
   * - Compressed
     - 0
     - 1
     - 0
     - 9.760
   * - FullHeader
     - 2
     - 2
     - 1
     - 19.872

The counts match the budget. In ``Compressed`` the receiver
reconstructs omitted IPv6 fields from the one frame. In ``FullHeader``
the first fragment needs four bytes for its fragment header and one
for the dispatch. Of the 99 bytes left, the sender uses 96 so that
the next offset is a multiple of eight. The second fragment carries
the last 16 bytes, completing the original 112-byte datagram.

The return trip uses the same number of frames. The measured
round-trip times include channel access and both directions. Their
difference describes these runs, including their particular waits for
the channel.

Run the experiment
------------------

Start at the MIoT root with the environment active.

.. code-block:: bash

   cd showcases/lowpan
   out=$(mktemp -d)
   for c in Compressed FullHeader; do
       miot --release -u Cmdenv -c "$c" -r 0 --result-dir="$out"
   done
   opp_scavetool query -l -T s \
       -f 'name =~ "fragmentSent:count" OR name =~ "reassemblyCompleted:count"
           OR name =~ "nativeFrameTransmissionSucceeded:count"' \
       "$out"/*.sca

Read the round-trip time in the ping output. Use the
:download:`showcase configuration <../omnetpp.ini>` with the
:download:`echo example </examples/lowpan/omnetpp.ini>` and its
:download:`link parameters </examples/lowpan/link.inc>`. For a packet
that needs fragmentation in both runs, see :doc:`/users-guide/lab-6lowpan`.

Find the boundary
-----------------

With the same uncompressed headers, an echo payload of 55 bytes
occupies 40 + 8 + 55 + 1 = **104 bytes**. From the same directory,
add just one byte and compare the two runs.

.. code-block:: bash

   for size in 55 56; do
       miot --release -u Cmdenv -c FullHeader -r 0 --result-dir="$out/$size" \
           "--*.node[0].app[0].packetSize=${size}B"
       opp_scavetool query -l -T s -f 'name =~ "fragmentSent:count"' "$out/$size"/*.sca
   done

The first echo fits exactly. Both endpoints report zero fragments.
Add one byte and both endpoints need two frames. As soon as
the packet exceeds the limit, the sender has to make room for
fragment headers too.
