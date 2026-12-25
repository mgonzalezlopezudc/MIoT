Can one ping fit in a frame?
============================

Both pings succeed. In one run the sender records two fragments.
In the other it records **zero**. Where did the packet go?

How the nodes interact
----------------------

Two stationary nodes share one IEEE 802.15.4 link. At 10 ms node 0
sends an echo request with 64 bytes of data. Node 1 replies with
the same payload. Both configurations use the native interface and
the same extended addresses.

Start with 127 bytes per frame. The 21-byte link header and two-byte
frame check sequence leave **104 bytes** for 6LoWPAN. The uncompressed
datagram needs 40 bytes for IPv6, eight for ICMPv6 and 64 for the
payload. A one-byte dispatch identifies the uncompressed format.
That makes 113 bytes before fragmentation.

.. figure:: frames.svg
   :alt: A compressed request fits in one frame. The full header requires two fragments covering 96 and 16 bytes of the original IPv6 datagram.
   :width: 100%

   Coverage of the original 112-byte datagram in one direction.
   Fragment headers take additional space on the link.

Results
-------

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

In ``Compressed`` the receiver reconstructs omitted IPv6 fields.
The request fits in a single frame and never enters the fragmentation
path. In ``FullHeader`` the first fragment needs four bytes for its
fragment header and one for the dispatch. Of the 99 bytes left, the
sender uses 96 so that the next offset is a multiple of eight. The
second fragment carries the last 16 bytes.

The return trip uses the same number of frames. The round-trip times
include channel access and both directions, so do not use their
difference as a fixed cost per extra frame.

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
that needs fragmentation in both runs, see :doc:`/users-guide/ch-6lowpan`.
