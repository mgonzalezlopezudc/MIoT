SCHC carries a datagram in a small frame
========================================

.. figure:: figures/landscapes/schc.webp
   :figclass: chapter-scene
   :alt: A technician looks from a water meter beside the pump house to the utility station across the valley.
   :align: center
   :width: 100%

   **At the pump house.** The meter always sends readings to the same
   station. Does every message need to carry the full address?

The :doc:`LoRaWAN <ch-lorawan>` meter sends a small native reading.
Now suppose the application needs an IPv6 datagram instead. A sensor has
twelve bytes of measurements but an IPv6 packet with UDP
adds 48 bytes of headers. On a constrained radio link those headers can
be larger than the reading itself. How can the receiver recover them if
the sender does not transmit all 48 bytes?

**Static Context Header Compression (SCHC)** uses rules shared in advance
by the compressor and decompressor. A rule describes expected fields,
how to match them and how to reconstruct omitted information. Both ends
must use compatible rules. It is an adaptation technique, not a radio
or an application protocol. Like :doc:`6LoWPAN <ch-6lowpan>`, it can
compress headers. Its shared rules make different assumptions about what
the endpoints already know.

.. figure:: figures/schc-rule.svg
   :alt: A 60-byte IPv6 UDP datagram becomes a 27-byte radio frame. Port 30 selects the rule. The two-byte checksum and 12-byte reading form the application payload.
   :align: center
   :width: 100%

   The fixed rule supplies fields already known at both ends. The
   checksum and reading still travel. The rule identifier selects the
   reconstruction. This diagram shows the MIoT uplink example. The
   field widths are schematic, not proportional to their byte counts.

Follow one reading
------------------

In the MIoT example the packet contains a 40-byte IPv6 header, an 8-byte
UDP header and a 12-byte reading. The configured rule matches specific
addresses, ports and header fields. Its compressed representation keeps
the two-byte UDP checksum and the reading. The LoRaWAN application port
identifies the rule, so it does not add another byte inside this payload.
The receiver reconstructs the headers and checks the complete datagram
against the configured bytes, including the checksum.

.. list-table:: One reading at each stage of the example
   :header-rows: 1

   * - Representation
     - Bytes
     - What is included?
   * - Original datagram
     - 60
     - IPv6 header 40, UDP header 8, reading 12
   * - Compressed LoRaWAN application payload
     - 14
     - UDP checksum 2, reading 12
   * - LoRaWAN radio frame
     - 27
     - Application payload 14, LoRaWAN fields 13

These are different boundaries around the same reading. The 14-byte
payload is 46 bytes smaller than the original datagram, but the complete
radio frame is not 14 bytes. Nor is the 60-byte original transmitted on
the air in this matching case. In the :doc:`lab <lab-schc>` the sink
compares the reconstructed 60 bytes with the configured original. The
check is stronger than counting a packet at the network server.

Change the UDP source port and this rule no longer matches. The example
sends the complete IPv6 packet on another port instead. That fallback
still has to fit in the radio frame. Compression cannot guarantee that
an arbitrary packet fits, and a rule mismatch must not silently produce a
plausible but incorrect header.

What if it still does not fit?
-------------------------------

SCHC also specifies **fragmentation**, splitting a packet into smaller
pieces and reassembling it. The MIoT example does **not** implement
fragmentation. At DR0 its fixed MAC budget allows 51 application payload
bytes in the demonstrated no-options case. A 49-byte reading plus the
two-byte checksum fits exactly. A 50-byte reading plus two is rejected.
Now reserve two bytes of the frame for MAC options. Only 49 payload
bytes remain. With the checksum still present, the largest reading
shrinks to **47 bytes**. Always check the chosen rate and the options
before quoting a size limit.

In the five lab cases we use a single IPv6/UDP uplink rule and an
uncompressed fallback. We leave application downlinks, IPv6 extension
headers, CoAP and dynamic rule exchange outside this experiment. See `RFC 8724 <https://www.rfc-editor.org/rfc/rfc8724.html>`__
for SCHC and :doc:`lab-schc` to observe matching, fallback and the size
boundary. Next, :doc:`TSCH <ch-tsch>` returns to IEEE 802.15.4 and asks a
different question. How can two sleeping radios agree when and on which
channel to meet?
