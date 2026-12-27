Watch a TSCH retry hop
======================

:doc:`TSCH <ch-tsch>` · :doc:`Lab setup </README>`

A receiver accepts a reading, but its acknowledgement is lost. Predict
whether the sender will repeat the reading and whether the application
will receive it twice. Also calculate the channel at ASN 6 using the
sequence and offset in :doc:`ch-tsch`.

Start at the repository root with a release build.

.. code-block:: bash

   source setenv
   out=$(mktemp -d "$MIOT_ROOT/out/book-tsch-XXXXXXXX")
   cd examples/wireless/tsch
   miot --release -u Cmdenv -f omnetpp.ini -c AckFade -r 0 \
       --result-dir="$out" --cmdenv-express-mode=false > "$out/log" 2>&1
   grep -E 'TSCH ASN|TSCH PHY' "$out/log"
   grep -E 'TSCH DATA attempts|TSCH ACK timeouts|TSCH duplicate frames|packetReceived:count' "$out"/*.sca

Read the appointments
---------------------

Look for the sender's ``TSCH ASN`` entry at ASN 1 and its ``TSCH PHY``
transmission. The slot begins at 10 ms and DATA starts on channel 25
at 12.120 ms. In :download:`omnetpp.ini </examples/wireless/tsch/omnetpp.ini>`
the fade affects transmissions starting between 14 and 16 ms. The
receiver has already accepted the frame when its ACK enters the fade.
The sender tries again 50 ms after its first attempt, at ASN 6 on
channel 11. The receiver's duplicate counter rises. Its delivery count
still reflects one copy of that first reading.

The second reading waits behind the retry and uses ASN 11. Thus a lost
ACK costs more than an extra transmission. It also delays queued work.
Compare the first three appointments with ``Pair`` and notice that the
second reading can use ASN 6 there. A different traffic interval or frame
length could move the ACK outside the configured fade.

Change the rendezvous
---------------------

Repeat the run with ``Pair`` and ``Disjoint``, each in its own directory.
The first removes the fade. The second gives the receiver a different
hopping sequence. Compare the counters at the **sending MAC**, the
**receiving MAC** and the **sink application** separately.

.. list-table:: Release run 0 for each pair
   :header-rows: 1

   * - Configuration
     - DATA attempts
     - ACK timeouts
     - Duplicate frames
     - Sink deliveries
   * - Pair
     - 2
     - 0
     - 0
     - 2
   * - AckFade
     - 3
     - 1
     - 1
     - 2
   * - Disjoint
     - 4
     - 4
     - 0
     - 0

Why are there no duplicates in the last row despite four attempts?
The receiving radio never meets the sender on its channel. The clocks
start aligned in all three cases. This isolates a disagreement about
frequency from one about the time to listen.
