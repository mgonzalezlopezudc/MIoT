# MIoT verification depth

The [individual decisions](decisions.md) apply to the roles and conditions
in their linked reviews. Assign a profile level only after checking all
the obligations needed for that level.

Start with CoAP and the two MQTT versions. CoAP has a historical Edge
assessment to revisit, MQTT 3.1.1 has a complete list of printed rule
identifiers, and MQTT 5.0 has a large gap between field checks and peer
behavior. The [targets](depth.csv) apply separately to the live profiles
below. See the [first campaign](campaigns/2026-12-31/README.md) for the
initial decisions. The [profile assessment](campaigns/assessment-61/README.md)
records the later checks and unresolved evidence gaps. No single depth describes the
whole simulator.

The [feature map](features.md) connects each profile to its implementation.
Each profile starts from the named groups in the [register](../../../../tests/quality/requirements.csv).
Use the [edition index](../standard/index.md) to check the original clauses,
including tables, exclusions and updates. Extend the catalog wherever a
mandatory behavior in the named roles is missing. For Core, assess normal
paths and their boundaries. For Edge, also assess prohibitions, malformed
inputs and recovery. Record each verdict with the stimulus, observation,
build and remaining limits. Leave achievement undeclared until the
[catalog and execution conditions](status.md#verification-depth) are met.

## Application protocols

1. **CoAP over UDP and DTLS · Edge.** Reassess the client and server over
   both transports, with discovery, Observe, blockwise transfers and
   Request-Tag processing. Start with `rfc7252`, `rfc6690`, `rfc7641`,
   `rfc7959` and `rfc9175`. Distinguish proxy forwarding from endpoint
   reassembly. Assess DTLS transport internals separately.
2. **MQTT over TCP · Core for each edition.** In `mqtt311`, separate the
   broker's admission, routing and persistence rules from client behavior.
   Resolve the three unsupported triggers before claiming Core. In `mqtt5`,
   reconcile the [statement inventory](mqtt5.csv) with client and broker
   checks, starting with negotiated limits, quota and session resumption.
   WebSockets and bridges remain outside these profiles.
3. **MQTT-SN and LwM2M · Core for each profile.** Follow discovery,
   registration and delivery across sensor and gateway in `mqtt-sn-v1.2`.
   For `lwm2m122`, compare registration, update and read transactions with
   both the Core and Transport editions, including the SenML payload.

## Transport and network

4. **DTLS · Edge.** Separate 1.2 and 1.3 record and handshake behavior,
   including fragmentation, loss, reordering and association isolation.
   Use `rfc5246`, `rfc6347`, `rfc6520`, `rfc8446`, `rfc8899` and
   `rfc9147`. Keep simulated protection outside cryptographic validation.
5. **IPv6 and 6LoWPAN · Core.** Check compression, fragmentation,
   reassembly, registration and forwarding by role in `rfc4944`,
   `rfc6282`, `rfc6775`, `rfc8025`, `rfc8066`, `rfc8200`, `rfc8505`,
   `rfc8930` and `rfc8931`. Inspect the registration index and tag
   allocator directly where external traces cannot determine the mechanism.
6. **RPL · Core.** For `rpl`, follow control messages through parent
   selection and delivery. Keep a second eligible parent in the original
   graph while the preferred parent changes roots. Distinguish mandatory
   parent membership from the recommended preference to stay.

## Radio and scheduling

7. **IEEE 802.15.4 and TSCH/6TiSCH · Core for each profile.** In
   `ieee802154`, check service primitives, frame fields, access and retries.
   In `tsch` and `sixtisch`, compare peer schedules before and after each
   6P transaction, including completion and sequence handling.
8. **Bluetooth LE and LoRaWAN · Core for each profile.** In `ble54`,
   check channel selection and correlate enhanced setup and reconfiguration
   responses by identifier. In `lorawan104`, compare frame counters,
   acknowledgements and receive windows on both sides of Class A exchanges.
9. **HaLow · Survey.** Map `ieee80211-2024` group membership to the private
   beacon fields. Identify the missing standard schedule encoding before
   planning over-the-air interoperability checks.

## Historical evidence

The [original CoAP assessment](../model/coap/coverage.md#achieved-level)
belongs to its [original branch](../model/coap/results.md). The
[IEEE survey](../model/ieee802154/conformance.md#scope-and-result) mapped
claims without a simulation. The [DTLS ledger](../model/dtls/coverage.md)
and [6LoWPAN map](../protocol/6lowpan/standards.md) describe selected
mechanisms. None of these reports assigns a level to the live port.
