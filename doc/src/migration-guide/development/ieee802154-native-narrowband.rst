Which interface belongs on the host?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Choose the interface from the host's required address and service
contracts. If your host relies on the existing IPv4 queue, 48-bit addresses
and legacy wire format, keep INET 4.8's :ned:`Ieee802154NarrowbandInterface`
or its MIoT alias :ned:`Ieee802154LegacyNarrowbandInterface`.
For a native managed O-QPSK personal area network (PAN), select
the interface explicitly.

.. code-block:: ini

   **.wlan[*].typename = "Ieee802154StandardInterface"

The native MAC has no generic ARP or :cpp:`MacAddress` mapping.
For IPv6, enable :par:`enableLowpan` and configure the link domain,
or select :ned:`Ieee802154NativeLowpanInterface` for a fixed PAN.
See :doc:`/INTEGRATION`. Native and legacy wire formats are incompatible
and differ in timing, frame length, access and acknowledgements.

1. Choose a stable address such as
   ``extendedAddress = "extended:02-01-12-34-56-78-9A-BC"``.
   The default locally administered EUI-64 depends on the component
   ID and may change with the topology. Set :par:`panId` and
   :par:`shortAddress` or obtain them through management.
2. Submit the payload (MSDU) through :cpp:`IIeee802154MacServiceProvider`
   or attach :msg:`Ieee802154MacDataReq` at the upper gate. The adapter
   reports admission, confirmation and indication with native tags.
   Only set :par:`upperProtocol` for a known single protocol. The
   frame carries no ``networkProtocol`` and the receiver cannot rely
   on a tag from the sender.
3. Fit the complete frame, including addresses and the frame check
   sequence (FCS), in 127 bytes. The MAC provides no automatic
   fragmentation. Replace generic queue and retry settings with typed
   requests and MAC attributes such as ``macMinBe``,
   ``macMaxCsmaBackoffs`` and ``macMaxFrameRetries``.
4. For direct MAC service the receiver sleeps by default when idle.
   Use :par:`rxOnWhenIdle` or request receive windows. The 6LoWPAN
   composition defaults to listening while idle.

Set :par:`enableManagement` and bind :par:`managementClientModule`
for START, scanning, association, indirect DATA, POLL, PURGE,
disassociation, orphan recovery, PAN conflict and scheduled reception.
The application selects the PAN and allocates addresses. Follow two
cycles in ``examples/wireless/ieee802154managed``.

The default native profile simulates unsecured packets. Enable
:par:`enableSuperframe` for beacon scheduling and slotted access.
Use :par:`enableEnhancedFrames` for supported version-2 formats.
