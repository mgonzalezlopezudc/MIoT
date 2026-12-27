Test a SCHC rule and its size limit
===================================

:doc:`SCHC <ch-schc>` · :doc:`LoRaWAN <ch-lorawan>` · :doc:`Lab setup </README>`

A rule matches a sensor's IPv6 addresses and UDP ports. Predict what
happens if only the source port changes. Then compare a 49-byte reading
with a 50-byte reading. The compressed payload includes a two-byte UDP
checksum, and this DR0 case accepts at most 51 payload bytes. Which fits?

Run the cases
-------------

With MIoT built and active, start at the repository root.

.. code-block:: bash

   source setenv
   results=$(mktemp -d "$MIOT_ROOT/out/schc-lab-XXXXXXXX")
   cd examples/schc
   for cfg in Native Udp NoMatch ExactFit SchcTooLarge; do
       mkdir "$results/$cfg"
       miot --release -u Cmdenv -f omnetpp.ini -c "$cfg" -r 0 \
           --result-dir="$results/$cfg" > "$results/$cfg/log" 2>&1 || break
   done
   echo "$results"

In the ``Udp`` log find ``SCHC input``, gateway ``Report`` and sink
``Verified IPv6 UDP delivery``. The native case instead uses an ordinary
sink and a ``Delivery`` line. The oversize case stops before transmission. Read ``verifiedDatagrams`` in the sink scalar file.
A server count by itself does not establish that the reconstructed
packet reached the sink intact.

``Udp`` carries the checksum and 12-byte reading on port 30. The sink
verifies one reconstructed datagram. ``NoMatch`` changes the source port
from 61616 to 61618 and sends the complete 51-byte IPv6 packet on port
22. Its reading is only three bytes, so this fallback still fits. Do not
compare its total bytes with ``Udp`` as if their readings had equal size.

Compare the same reading with and without IPv6
-----------------------------------------------

Before inspecting the output, predict whether ``Native`` or ``Udp`` sends
more radio bytes for the same 12-byte reading. Both configurations are
already in the loop. ``Native`` delivers the reading directly on port 10.
``Udp`` reconstructs an IPv6/UDP datagram at the SCHC sink. The two cases
provide different services, so the comparison shows the cost of retaining
the datagram, not a compression ratio between equal network packets.

Find the device's ``LoRa TX`` line in each log and subtract start from end.
``Native`` sends a 25-byte radio frame in 1.482752 s. ``Udp`` sends 27
bytes in 1.646592 s. The two extra payload bytes are the UDP checksum.
At DR0 in this radio model they add 163.84 ms of airtime. The difference
need not scale linearly for every packet length because radio encoding
uses whole symbols. Compare the sink lines too. ``Delivery`` reports the
native reading, while ``Verified IPv6 UDP delivery`` reports the full
reconstructed datagram. Both paths begin with the same reading bytes.

Check the boundary
------------------

``ExactFit`` carries 49 reading bytes and two checksum bytes. It fits and
the sink verifies one datagram. ``SchcTooLarge`` adds one reading byte.
The resulting 52 payload bytes exceed the limit. Find ``oversized = 1`` in the device
MAC scalar file and confirm there is no verified sink delivery. The MAC,
not SCHC fragmentation, enforces this limit.

As a further prediction, would a 49-byte nonmatching reading fit if sent
uncompressed? Its 48 header bytes would give 97 bytes before LoRaWAN
framing, well above this case's 51-byte allowance. The provided ``NoMatch``
case tests fallback at a smaller size. It does not test that prediction.
The five cases above exercise the built-in uplink rule without SCHC
fragmentation or a live IPv6 stack. To test your understanding, imagine
changing the rule at just the sink. Which check would catch a perfectly
delivered frame that rebuilt the wrong addresses? Find the independent
expected bytes for each configured datagram in
:download:`omnetpp.ini </examples/schc/omnetpp.ini>`.
