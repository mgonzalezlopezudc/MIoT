From synchronization to scheduled delivery
==========================================

:doc:`6TiSCH <ch-sixtisch>` · :doc:`Lab setup </README>`

A packet is ready just after a station begins scanning. Predict whether it
can transmit before synchronizing. Can a packet with a one-second
lifetime stay in the queue until an opportunity 1.01 s after startup?

Start at the repository root with a release build.

.. code-block:: bash

   source setenv
   out=$(mktemp -d "$MIOT_ROOT/out/book-sixtisch-XXXXXXXX")
   cd examples/sixtisch
   for cfg in Bootstrap Expiry Adaptive; do
       mkdir "$out/$cfg"
       miot --release -u Cmdenv -f omnetpp.ini -c "$cfg" -r 0 \
           --result-dir="$out/$cfg" --cmdenv-express-mode=false > "$out/$cfg/log" 2>&1 || exit 1
   done
   grep -E 'TSCH synchronized|6P committed' "$out"/*/log
   grep -E 'packetReceived:count|TSCH DATA attempts' "$out"/*/*.sca

``Bootstrap`` scans for a configured time source. With a six-second
lifetime, both UDP readings reach the sink. In ``Expiry`` only the first
reading is offered and its lifetime falls to one second. It arrives
in the queue at 5 ms and expires at 1.005 s. In **both** configurations
the slotframe repeats every 101 slots, or 1.01 s. The packet in
``Expiry`` misses the opportunity by 5 ms. The MAC makes zero DATA
attempts.

``Adaptive`` starts traffic later and negotiates dedicated cells.
Compare both peers' commit events. This case uses a short four-cell
observation window to make changes visible within the run.

Separate a send from a delivery
-------------------------------

The join scenario has two ways to offer traffic. The first reading
depends on successful enrollment. A second application tries to send
at 47 s regardless of the outcome. Predict which readings will reach
the proxy if the registrar withholds its reply.

.. code-block:: bash

   for cfg in Join Withhold; do
       mkdir "$out/$cfg"
       miot --release -u Cmdenv -f join.ini -c "$cfg" -r 0 \
           --result-dir="$out/$cfg" --cmdenv-express-mode=false \
           '--cmdenv-log-prefix=[%l] event=%e time=%t module=%M ' > "$out/$cfg/log" 2>&1 || exit 1
       grep -E '6P committed|enrollment|MCPS-DATA.indication.*UdpSink' "$out/$cfg/log"
       grep -E 'CoJP ordinary readings submitted|app.*packet(Sent|Received):count' "$out/$cfg"/*.sca
   done

The pledge synchronizes provisionally, sends a CoAP request through a
proxy and, after verifying the modeled response, negotiates a transmit
cell. In the documented seed-0 run, enrollment completes at 2.138 s,
both peers commit the ADD at 3.146 s and the first reading reaches
``node[1].app[1]`` on port 9999 at 3.156 s. Look for the data indication
at that sink and compare its count with ``CoJP ordinary readings
submitted`` at the pledge.

On port 9998, check ``packetSent:count`` at ``node[0].app[1]`` and
``packetReceived:count`` at ``node[1].app[2]``. Both runs show one
application send. Only ``Join`` delivers it. In ``Withhold`` neither
sink receives anything. A zero at the receiver alone would have hidden
the second application's attempt. These profiles use static bindings
and simulated security markers. They leave cryptographic protection
outside the experiment.

Follow a reading over three hops
--------------------------------

Predict whether a valid RPL route is enough to get every offered reading
to the root by the end of the run. Then compare a shared schedule with
negotiated cells and with stations that must first acquire time.

.. code-block:: bash

   for cfg in Routed Negotiated TimedMesh; do
       mkdir "$out/$cfg"
       miot --release -u Cmdenv -f routed.ini -c "$cfg" -r 0 \
           --result-dir="$out/$cfg" --cmdenv-express-mode=false > "$out/$cfg/log" 2>&1 || exit 1
   done
   grep -E 'TSCH synchronized|6P committed|RPL parent' "$out"/{Routed,Negotiated,TimedMesh}/log
   grep -E 'packetSent:count|packetReceived:count|TSCH ACK timeouts' "$out"/{Routed,Negotiated,TimedMesh}/*.sca

Look at the leaf application's sent count and the root application's
received count. In the documented seed-0 runs the leaf offered 17 readings.
The root received 9 in ``Routed``, 17 in ``Negotiated`` and 15 in
``TimedMesh`` by 25 s. The last case includes scanning for an upstream
time source, and the leaf first synchronized after traffic had started.
The route, cell availability and formation time all affect the result.
The runs use the same workload but one seed and a fixed observation cutoff.

Compare a deadline under interference
-------------------------------------

Finally predict which helps a 250 ms deadline more, hopping alone or
additional cells. Run the comparison from the same directory.

.. code-block:: bash

   for cfg in Fixed Hopping Adaptive; do
       for run in 0 1 2 3 4; do
           dir="$out/comparison-$cfg-$run"
           mkdir "$dir"
           miot --release -u Cmdenv -f comparison.ini -c "$cfg" -r "$run" \
               --result-dir="$dir" > "$dir/log" 2>&1 || exit 1
       done
   done
   python3 compare.py "$out"/comparison-*/ > "$out/summary.csv"
   cat "$out/summary.csv"

The `comparison experiment <https://github.com/mgonzalezlopezudc/MIoT/blob/main/examples/sixtisch/comparison.md>`__
explains the measurements. It reports all
40 readings delivered with hopping, but only one within 250 ms. With MSF
all 40 met the deadline in those runs. The interferer targets the shared
cell, and MSF changes both capacity and exposure to interference. The
radio durations reported there are not energy. Continue to :doc:`lab-energy`.
