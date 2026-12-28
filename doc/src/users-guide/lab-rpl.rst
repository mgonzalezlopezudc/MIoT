Follow a reading around a failed link
=====================================

:doc:`RPL <ch-rpl>` · :doc:`Lab setup </README>`

The sensor sends a reading every 250 ms, starting at 3 s. At exactly
7 s, as it offers reading 16, the link to relay A breaks. Relay B can
still reach the gateway. Suppose the sensor changes parent in 20 ms.
Will the gardener see a new reading 20 ms after the break?

Trace the last good reading and the first new one
-------------------------------------------------

Start at the repository root with a release build. The
:download:`configuration </examples/rpl/omnetpp.ini>` puts the gateway
at node 0, the relays at 1 and 2, and the sensor at 3. The 11 m range
excludes both diagonals of the diamond, including a direct path from
sensor to gateway. The source sends 32 bytes per reading.

.. code-block:: bash

   source setenv
   out=$(mktemp -d "$MIOT_ROOT/out/book-rpl-XXXXXXXX")
   cd examples/rpl
   miot --release -u Cmdenv -f omnetpp.ini -c Diamond -r 0 \
       --result-dir="$out" --cmdenv-express-mode=false \
       '--cmdenv-log-prefix=[%l] event=%e time=%t module=%M ' > "$out/log" 2>&1
   grep -E 'RPL parent|RPL route|Delivered reading=1[567] ' "$out/log"
   grep 'scalar RplNetwork.monitor' "$out"/*.sca

Follow the events in order. At which step can the **sensor** say it has
a new route? At which step can the **gateway** say that route worked?

.. raw:: html

   <div id="route-replay" hidden>
     <svg viewBox="0 -42 640 332" role="img" aria-label="Sensor at left, gateway at right. Relay A above, B below. The highlighted path changes with the selected event.">
       <path d="M92 122L320 40 548 122 320 204Z" stroke="#bbcfdf" stroke-width="4" fill="none"/>
       <path id="route-path" stroke="#00796b" stroke-width="7" stroke-linecap="round" fill="none" pathLength="1"/>
       <g id="route-break">
         <circle cx="206" cy="81" r="20" fill="#ffefdb" stroke="#b03f0e" stroke-width="2"/>
         <path d="M197 72l18 18m0-18-18 18" stroke="#b03f0e" stroke-linecap="round" stroke-width="5"/>
       </g>
       <g stroke="white" stroke-width="4">
         <circle cx="92" cy="122" r="51" fill="#e1efff"/>
         <circle cx="548" cy="122" r="51" fill="#ebe4fc"/>
         <circle cx="320" cy="40" r="46" fill="#e1efff"/>
         <circle cx="320" cy="204" r="46" fill="#d9f6ec"/>
       </g>
       <image href="../_static/icons/radio.svg" x="55" y="85" width="74" height="74"/>
       <image href="../_static/icons/gateway.svg" x="511" y="85" width="74" height="74"/>
       <image href="../_static/icons/router.svg" x="285" y="5" width="70" height="70"/>
       <image href="../_static/icons/router.svg" x="285" y="169" width="70" height="70"/>
       <g font-size="23" font-weight="bold" text-anchor="middle" fill="#193956">
         <text x="92" y="202">Sensor</text><text x="548" y="202">Gateway</text>
         <text x="320" y="-15">Relay A</text><text x="320" y="278">Relay B</text>
       </g>
     </svg>
     <div class="route-controls">
       <button id="route-back" type="button">Previous</button>
       <button id="route-play" type="button">Play</button>
       <button id="route-next" type="button">Next</button>
     </div>
     <p id="route-event" aria-live="polite"></p>
   </div>
   <script src="../_static/route-replay.js"></script>

The replay follows selected events in release run 0, seed set 0.
Each step gets equal screen time. Use the timestamps to measure delays.

#. At **6.761616 s** the gateway receives reading 15 via A. The log shows
   ``relayA=1 relayB=0``. This establishes the initial working path.
#. The sensor sends reading 16 toward A four times. Find the first
   missed acknowledgement at **7.005296 s** in the monitor scalars.
   The gateway never reports delivery of 16.
#. At **7.020144 s** the sensor's parent changes from the address ending
   in ``6602`` to the one ending in ``6603``. The sensor has selected B.
   No fresh reading has crossed the new path yet.
#. At **7.25 s** the sensor generates reading 17. It arrives via B at
   **7.262256 s**. Its own trip took about 12.256 ms. Recovery measured
   from the break took **262.256 ms**. Most of that time elapsed
   before the sensor generated the reading.

The monitor reports 44 offers, 16 deliveries via A, 27 via B, one loss
and no duplicates. The number of late readings is zero. How can that be
if recovery took more than 250 ms? The deadline starts at each reading's
send time and only a delivery can be late. The lost reading has its own
category. :doc:`/developers-guide/ch-recovery` shows how to follow these
decisions into the simulator.

Remove one way out
------------------

Predict which cases leave the outage open at 14 s. Keep the traffic
fixed. In ``Fixed`` the route always uses A. In ``Partition`` the sensor
loses **both** links from 7 to 10 s and the monitor accepts recovery
through either relay.

.. code-block:: bash

   for cfg in Fixed Partition; do
       mkdir "$out/$cfg"
       miot --release -u Cmdenv -c "$cfg" -r 0 --result-dir="$out/$cfg"
       grep 'scalar RplNetwork.monitor' "$out/$cfg"/*.sca
   done

In ``Fixed``, 28 readings disappear and the outage stays open. In
``Partition``, 13 disappear and the first qualifying delivery comes
through A about 3.262 s after the break. Requiring a switch to B in this
second case would hide a real recovery. The fault schedule and geometry
were chosen to expose these differences. A prediction about a particular
deployment would need evidence for how its links actually fail.

For a different question, reverse the traffic. Run ``Storing`` and
``NonStoring`` on the chain in the
`RPL example <https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/rpl>`__.
Both complete four reads in run 0. Look for downward route entries at
the relays in the first case and a source route carried by the request
in the second. Equal read counts can conceal different router memory
and packet space requirements.
