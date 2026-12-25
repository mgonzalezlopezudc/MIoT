Native IEEE 802.15.4 Narrowband Interface
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

INET 4.8 retains its existing ``Ieee802154NarrowbandInterface`` with the
48-bit address contract, queue and legacy wire representation. MIoT also
provides the explicit alias ``Ieee802154LegacyNarrowbandInterface``.
Existing IPv4 configurations can continue using either name.

Select the MIoT managed interface explicitly for a native O-QPSK PAN.

.. code-block:: ini

   **.wlan[*].typename = "Ieee802154StandardInterface"

For IPv6 with the adaptation layer, use ``Ieee802154NativeLowpanInterface``
as in ``examples/lowpan``. This interface uses a separate fixed-PAN MAC.

Moving to Native Services
^^^^^^^^^^^^^^^^^^^^^^^^

Each interface defaults to a locally administered EUI-64 derived from its simulator
component ID. For identities stable across topology edits, configure a full EUI-64, for example
``extendedAddress = "extended:02-01-12-34-56-78-9A-BC"``. Configure ``panId`` and
``shortAddress`` at the interface or obtain them through management. The native
interface has no generic ``MacAddress``/ARP adaptation and does not truncate,
widen or silently map addresses. Existing IP applications therefore require an
explicit upper-layer adaptation before selecting the native interface.

Submit opaque MSDUs through ``IIeee802154MacServiceProvider`` or attach an
``Ieee802154MacDataReq`` tag before sending through the upper gate. The adapter
returns explicit native admission/confirmation/indication tags. Set receiver-side
``upperProtocol`` only when a single upper protocol is known; there is no wire
``networkProtocol`` field. No sender protocol tag is trusted on reception.

The complete MPDU, including native addressing and FCS, must fit 127 bytes.
There is no fixed legacy header-size subtraction or automatic fragmentation;
the permissible MSDU length depends on addressing and selected fields. The
native MAC replaces old generic queue/backoff/ACK settings with typed service
requests and PIB attributes such as ``macMinBe``, ``macMaxCsmaBackoffs`` and
``macMaxFrameRetries``. Sleep is the default idle receiver policy; use
``rxOnWhenIdle`` or the management receive-window service deliberately.

Enable ``enableManagement`` and bind ``managementClientModule`` for START, scans,
association, indirect DATA/POLL/PURGE, disassociation, orphan recovery, PAN
conflict and scheduled receiver control. PAN choice and address allocation are
higher-layer policy. ``examples/wireless/ieee802154managed`` demonstrates two
complete discover/join/DATA/sleep/POLL/leave/rejoin cycles with native clients.

The default profile is unsecured and uses packet-level simulation.
Enable ``enableSuperframe`` for beacon scheduling and slotted access, and
``enableEnhancedFrames`` for supported version-2 frames. Native and legacy
frames have incompatible wire formats. The native model changes timing,
MPDU lengths, channel access and ACK exchanges.
