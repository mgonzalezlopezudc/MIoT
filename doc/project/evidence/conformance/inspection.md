# Implementation by statement

Each row links a [source decision](../standard/README.md) to a code location and a proposed observation. Read the [assessment terms and limits](README.md#static-inspection) before using these rows. The [reviewed register](status.md) has separate verdicts.

<a name="802-2024"></a>
## IEEE Std 802-2024

| Statement | Assessment | Source | Observation | Next check |
| --- | --- | --- | --- | --- |
| [802-2024-group](../standard/ieee/802-2024/catalog.md#802-2024-group) | Located | [Ieee802154Address.h](../../../../src/miot/linklayer/ieee802154/Ieee802154Address.h) · `EXTENDED_GROUP_MASK` | The extended address predicate tests numeric bit 56 after checking the address mode. | Compare extended addresses 0100000000000000 and 0000000000000001 in hex. Only the first should select the group predicate. |
| [802-2024-broadcast](../standard/ieee/802-2024/catalog.md#802-2024-broadcast) | Located | [Ieee802154Address.h](../../../../src/miot/linklayer/ieee802154/Ieee802154Address.h) · `value == UINT64_MAX` | The extended broadcast branch compares all 64 bits. Short broadcast has its own branch. | Clear the low bit of the final octet of an all-ones extended address. Group membership should remain while broadcast classification clears. |

<a name="rp002-1.0.4"></a>
## RP002-1.0.4

| Statement | Assessment | Source | Observation | Next check |
| --- | --- | --- | --- | --- |
| [rp002-1.0.4-downlink](../standard/lora-alliance/rp002-1.0.4/catalog.md#rp002-1.0.4-downlink) | Located | [NetworkServer.cc](../../../../src/miot/applications/lorawan/NetworkServer.cc) · `command.hz` | Selects the channel from the chosen gateway copy and calls the common rate helper. | Compare the scheduled command to an independent table lookup before the end device receives it. |
| [rp002-1.0.4-channels](../standard/lora-alliance/rp002-1.0.4/catalog.md#rp002-1.0.4-channels) | Located | [LoRaWan.h](../../../../src/miot/linklayer/lorawan/LoRaWan.h) · `868100000` | The initial frequency vector contains all three and the initial mask enables them. | Select each channel in turn and check the transmitted frequency. |
| [rp002-1.0.4-capacity](../standard/lora-alliance/rp002-1.0.4/catalog.md#rp002-1.0.4-capacity) | Scoped | [LoRaWan.h](../../../../src/miot/linklayer/lorawan/LoRaWan.h) · `bitset<80>` | An 80-bit enable mask and frequency vector do not establish per-channel rate handling. | Inspect the rate set and enable state for channel indices 15, 16 and 23. |
| [rp002-1.0.4-gateway](../standard/lora-alliance/rp002-1.0.4/catalog.md#rp002-1.0.4-gateway) | Located | [LoRaNodes.ned](../../../../src/miot/applications/lorawan/LoRaNodes.ned) · `868100000` | The default list contains all three frequencies. | Check reception on a configured default channel and compare a channel omitted from the list. |
| [rp002-1.0.4-rates](../standard/lora-alliance/rp002-1.0.4/catalog.md#rp002-1.0.4-rates) | Choice | [LoRaMode.h](../../../../src/miot/physicallayer/wireless/lora/LoRaMode.h) · `LoRaMode at` | Provides the six minimum modes and rejects higher indices. | Compare the spreading factor for each index with Table 8 and identify the selected option. |
| [rp002-1.0.4-offset](../standard/lora-alliance/rp002-1.0.4/catalog.md#rp002-1.0.4-offset) | Located | [Eu868.cc](../../../../src/miot/linklayer/lorawan/Eu868.cc) · `off <= 5` | Applies the requested receive settings only if all status bits succeed. | Compare offset 5 with 6 and 7 while holding the requested frequency and rate valid. |
| [rp002-1.0.4-mapping](../standard/lora-alliance/rp002-1.0.4/catalog.md#rp002-1.0.4-mapping) | Located | [Eu868.cc](../../../../src/miot/linklayer/lorawan/Eu868.cc) · `Settings::rx1Rate` | Both peers use this subtraction helper. | Compare all 36 rate and offset pairs with Table 14 independently of peer agreement. |
| [rp002-1.0.4-rx1](../standard/lora-alliance/rp002-1.0.4/catalog.md#rp002-1.0.4-rx1) | Located | [ClassAMac.cc](../../../../src/miot/linklayer/lorawan/ClassAMac.cc) · `settings.channels[channel]` | Uses the selected transmit channel and saved rate. | Alternate uplink channels and compare tuning with the server’s command for each frame. |
| [rp002-1.0.4-rx2](../standard/lora-alliance/rp002-1.0.4/catalog.md#rp002-1.0.4-rx2) | Located | [ClassAMac.cc](../../../../src/miot/linklayer/lorawan/ClassAMac.cc) · `869525000` | Uses the defaults before join and the stored settings after join. | Compare startup, successful reconfiguration and rejection of an invalid update. |

<a name="rfc4279"></a>
## RFC 4279

| Statement | Assessment | Source | Observation | Next check |
| --- | --- | --- | --- | --- |
| [rfc4279-psk-identity-vector](../standard/rfc/rfc4279/catalog.md#rfc4279-psk-identity-vector) | Located | [Dtls12PacketSerializer.cc](../../../../src/miot/transportlayer/dtls/Dtls12PacketSerializer.cc) · `dynamicPtrCast<const Dtls12PskClientKeyExchange>` | The legacy serializer length-prefixes the identity in ClientKeyExchange. The flight builder copies the configured identity octets and the receiver compares the entire vector. | Capture ClientKeyExchange in a DTLS 1.2 PSK exchange with a distinct configured identity. Check the two-byte length and the exact octets independently of the model decoder. |
| [rfc4279-no-hint-flight](../standard/rfc/rfc4279/catalog.md#rfc4279-no-hint-flight) | Located | [Dtls12Handshake.cc](../../../../src/miot/transportlayer/dtls/Dtls12Handshake.cc) · `void DtlsAssociation::sendServerFlight12()` | The plain PSK full flight queues ServerHello and ServerHelloDone. Only the certificate branch queues Certificate, ServerKeyExchange or CertificateRequest. | Use the Legacy configuration and inspect every server handshake message of the full exchange after cookie validation. Check the absence of all three message types and confirm client establishment. |
| [rfc4279-default-hint-policy](../standard/rfc/rfc4279/catalog.md#rfc4279-default-hint-policy) | Located | [Dtls12Handshake.cc](../../../../src/miot/transportlayer/dtls/Dtls12Handshake.cc) · `body.popAtFront<Dtls12PskServerKeyExchange>` | The PSK client parses an optional ServerKeyExchange body, then advances to ServerHelloDone without consulting the hint. ClientKeyExchange uses the configured identity. | Compare two otherwise equivalent full handshakes, one without ServerKeyExchange and one with a distinct well-formed PSK hint. Check that the client sends the same identity and both associations establish. |

<a name="rfc4443"></a>
## RFC 4443

| Statement | Assessment | Source | Observation | Next check |
| --- | --- | --- | --- | --- |
| [rfc4443-quote](../standard/rfc/rfc4443/catalog.md#rfc4443-quote) | Scoped | [RplData.cc](../../../../src/miot/routing/rpl/RplData.cc) · `b quoteLimit =` | RPL copies a prefix of the invoking packet and reserves space for the outer IPv6 header, ICMPv6 header and return RPL Packet Information. LowpanIcmpv6 also caps the ICMPv6 message passed to INET. | Send short and oversized invoking datagrams on a known RPL return path. Check the emitted quote byte for byte and account for every outer header in its length. |
| [rfc4443-suppress](../standard/rfc/rfc4443/catalog.md#rfc4443-suppress) | Scoped | [RplData.cc](../../../../src/miot/routing/rpl/RplData.cc) · `void Rpl::reportSourceRouteError` | The three RPL diagnostics share a rate limit and require the global DODAG source. The sender excludes native broadcasts, ICMPv6 errors and Redirects. | Check the rolling rate limit at its boundary and trace the return path separately from submission to IPv6. |
| [rfc4443-pointer](../standard/rfc/rfc4443/catalog.md#rfc4443-pointer) | Located | [RplData.cc](../../../../src/miot/routing/rpl/RplData.cc) · `IPv6_HEADER_BYTES.get() + 8 + problemOffset` | For an excessive Segments Left value the RPL path reports RH3 offset 3 after the fixed eight-octet hop-by-hop header. | Inject an eligible RH3 with Segments Left one above the address count. Check Type 4, Code 0, Pointer 51 and the unchanged offending field in the quote. |
| [rfc4443-hop-limit](../standard/rfc/rfc4443/catalog.md#rfc4443-hop-limit) | Scoped | [RplData.cc](../../../../src/miot/routing/rpl/RplData.cc) · `RouteError::HopLimit` | RPL rejects a transit packet with Hop Limit zero or one and requests Time Exceeded code 0 for eligible sources. | Follow an error back to an identifiable originating socket. At Hop Limit two verify the forwarded packet has one hop left. |

<a name="rfc4861"></a>
## RFC 4861

| Statement | Assessment | Source | Observation | Next check |
| --- | --- | --- | --- | --- |
| [rfc4861-ra-validation](../standard/rfc/rfc4861/catalog.md#rfc4861-ra-validation) | Scoped | [LowpanHostRegistration.cc](../../../../src/miot/linklayer/lowpan/LowpanHostRegistration.cc) · `void LowpanHostRegistration::processAdvertisement` | The host checks code, source, chunk status and length. The native source helper also checks Hop Limit and checksum while imposing the link option and PAN constraints of the selected profile. | Use a valid native advertisement to establish a default route. Mutate the source, Hop Limit, code, checksum, length and option length one at a time and verify that the rejected advertisement cannot refresh the route. |
| [rfc4861-ns-validation](../standard/rfc/rfc4861/catalog.md#rfc4861-ns-validation) | Located | [LowpanIpv6NeighbourDiscovery.cc](../../../../src/miot/linklayer/lowpan/LowpanIpv6NeighbourDiscovery.cc) · `valid &= sourceOptions == 0` | The native solicitation response path without an address registration option checks the target's solicited-node multicast destination and absence of a source link option. | Send a solicitation for an assigned native address with unspecified source. Compare a valid destination without a source option, a unicast destination and a solicited-node multicast destination carrying that option. Check whether each elicits a Neighbor Advertisement. |
| [rfc4861-router-lifetime](../standard/rfc/rfc4861/catalog.md#rfc4861-router-lifetime) | Located | [LowpanHostRegistration.cc](../../../../src/miot/linklayer/lowpan/LowpanHostRegistration.cc) · `if (message->getRouterLifetime() == 0)` | The host keys routers by interface and IPv6 source. A zero lifetime removes the matching entry and a positive lifetime sets the expiry of a default route through that source. | Establish two default routers. Refresh one before its original deadline, then withdraw it with lifetime zero and check that the other route retains its original expiry. |
| [rfc4861-ra-unspecified-parameters](../standard/rfc/rfc4861/catalog.md#rfc4861-ra-unspecified-parameters) | Located | [LowpanHostRegistration.cc](../../../../src/miot/linklayer/lowpan/LowpanHostRegistration.cc) · `if (message->getRetransTimer() != 0)` | The host guards Retrans Timer and Cur Hop Limit assignments with separate nonzero checks. The hop limit assignment occurs after the positive router lifetime path. | Establish distinct nondefault values with a positive-lifetime advertisement. Send a second positive-lifetime advertisement with one field zero and the other changed. Repeat with the fields reversed and inspect both interface parameters. |

<a name="rfc4862"></a>
## RFC 4862

| Statement | Assessment | Source | Observation | Next check |
| --- | --- | --- | --- | --- |
| [rfc4862-autonomous-address](../standard/rfc/rfc4862/catalog.md#rfc4862-autonomous-address) | Scoped | [LowpanHostRegistration.cc](../../../../src/miot/linklayer/lowpan/LowpanHostRegistration.cc) · `void LowpanHostRegistration::processPrefixes` | The native host combines a /64 prefix with the lower 64 bits of its link-local address and initializes the deadlines. It also requires the 6LoWPAN profile's clear on-link flag. | Send an eligible off-link /64 prefix with finite unequal lifetimes and verify the resulting address and both deadlines. In separate advertisements clear the Autonomous flag, vary prefix length, use a link-local prefix or set valid lifetime to zero and check that no new address appears. |
| [rfc4862-valid-lifetime-update](../standard/rfc/rfc4862/catalog.md#rfc4862-valid-lifetime-update) | Located | [LowpanHostRegistration.cc](../../../../src/miot/linklayer/lowpan/LowpanHostRegistration.cc) · `prefix->getValidLifetime() <= 7200` | The native prefix handler applies the two-hour rule to valid lifetime independently from the preferred lifetime refresh. | With an existing address, advertise a shorter valid lifetime first while more than two hours remain and then while less than two hours remain. Add cases with an advertised lifetime just above two hours and a value above the remaining lifetime. Check both resulting deadlines. |
| [rfc4862-address-expiry](../standard/rfc/rfc4862/catalog.md#rfc4862-address-expiry) | Scoped | [LowpanHostRegistration.cc](../../../../src/miot/linklayer/lowpan/LowpanHostRegistration.cc) · `void LowpanHostRegistration::expireAddresses` | The native host removes expired assignments and their registration state. Deprecation uses INET interface address deadlines and the validity check for native data is separate from preferred lifetime. | Keep the router advertisement and registration live across distinct preferred and valid deadlines. Observe directed inbound delivery after deprecation, then verify both local reception and source use cease at valid expiry. |
| [rfc4862-base-dad](../standard/rfc/rfc4862/catalog.md#rfc4862-base-dad) | Outside | [LowpanIpv6NeighbourDiscovery.cc](../../../../src/miot/linklayer/lowpan/LowpanIpv6NeighbourDiscovery.cc) · `void LowpanIpv6NeighbourDiscovery::initiateDad` | The ordinary procedure is delegated to INET on non-6LoWPAN interfaces. The native 6LoWPAN path clears the tentative state directly and uses profile-specific registration and duplicate handling. | For a future ordinary DAD assessment, use a non-6LoWPAN interface with nonzero transmit count and inject a matching conflicting Neighbor Advertisement while the address is tentative. Compare its eventual assignment with a control without conflict. |

<a name="rfc5077"></a>
## RFC 5077

| Statement | Assessment | Source | Observation | Next check |
| --- | --- | --- | --- | --- |
| [rfc5077-legacy-ticket-extension](../standard/rfc/rfc5077/catalog.md#rfc5077-legacy-ticket-extension) | Located | [Dtls12Session.cc](../../../../src/miot/transportlayer/dtls/Dtls12Session.cc) · `bool issueTicket = ticket != extensions.end()` | The ticket-enabled client puts an empty extension 35 in its initial offer and a cached ticket in its reconnect offer. The server requires the offer and its local enablement before it sets the flag that adds an empty extension 35 to ServerHello. | Compare fresh and resumed ClientHellos with a no-offer control. Decode both Hello extension vectors and check the presence or absence of the empty server extension. |
| [rfc5077-legacy-ticket-order](../standard/rfc/rfc5077/catalog.md#rfc5077-legacy-ticket-order) | Scoped | [Dtls12Handshake.cc](../../../../src/miot/transportlayer/dtls/Dtls12Handshake.cc) · `void DtlsAssociation::sendFinalFlight12()` | The full server final flight follows modeled acceptance of the client Finished and queues the ticket before ChangeCipherSpec. The abbreviated server flight also queues a renewed ticket before ChangeCipherSpec. The client stages a ticket and caches it on establishment after modeled acceptance of the server Finished. | In full and abbreviated exchanges capture NewSessionTicket and the server ChangeCipherSpec in order. Withhold the client Finished in a full exchange and check that no ticket is sent. Withhold the server Finished and check that the next client association offers no newly issued ticket. |
| [rfc5077-legacy-ticket-session-id](../standard/rfc/rfc5077/catalog.md#rfc5077-legacy-ticket-session-id) | Located | [Dtls12Session.cc](../../../../src/miot/transportlayer/dtls/Dtls12Session.cc) · `legacyHandshake->sessionId = sessionId;` | A recognized, compatible ticket keeps the ClientHello Session ID for the ServerHello. When the ticket extension carries a nonempty value the server takes the ticket lookup branch and does not fall back to Session ID lookup. | Reconnect with a valid ticket and a distinct nonempty Session ID and compare both Hello fields. Separately offer an unknown ticket with a known valid Session ID and check from the full flight that stateful resumption did not occur. |

<a name="rfc5288"></a>
## RFC 5288

| Statement | Assessment | Source | Observation | Next check |
| --- | --- | --- | --- | --- |
| [rfc5288-suite-identifiers](../standard/rfc/rfc5288/catalog.md#rfc5288-suite-identifiers) | Outside | [Dtls12Handshake.cc](../../../../src/miot/transportlayer/dtls/Dtls12Handshake.cc) · `selection.cipherSuite = certificate ?` | When 1.2 is enabled the model selects the PSK suite 0x00a8 or the ECDHE_ECDSA suite 0xc02b. Their assignments come from RFC 5487 and RFC 5289 respectively. | Decode the suite bytes in both Hello messages for each 1.2 authentication profile and distinguish the fixed codes from the RFC 5288 range. |
| [rfc5288-explicit-nonce](../standard/rfc/rfc5288/catalog.md#rfc5288-explicit-nonce) | Located | [Dtls12RecordProtection.cc](../../../../src/miot/transportlayer/dtls/Dtls12RecordProtection.cc) · `Dtls12RecordProtection::explicitNonce` | The modeled nonce prefix encodes the record epoch and sequence in eight octets. Record construction does not carry a salt. | Decode the bytes immediately after an ordinary record header for epoch zero and for two epoch-one sequence numbers including one above 255. Check that the plaintext record has no prefix. |
| [rfc5288-tag-length](../standard/rfc/rfc5288/catalog.md#rfc5288-tag-length) | Located | [Dtls12RecordProtection.cc](../../../../src/miot/transportlayer/dtls/Dtls12RecordProtection.cc) · `B(TAG_BYTES)` | The chunk representation reserves 16 octets and the byte representation appends a 16-octet simulation tag. | Compare the record fragment length for the same application payload in both representations and verify 24 octets of overhead from the tag and nonce with CID disabled. |

<a name="rfc5487"></a>
## RFC 5487

| Statement | Assessment | Source | Observation | Next check |
| --- | --- | --- | --- | --- |
| [rfc5487-psk-aes128-gcm-code](../standard/rfc/rfc5487/catalog.md#rfc5487-psk-aes128-gcm-code) | Located | [Dtls12Handshake.cc](../../../../src/miot/transportlayer/dtls/Dtls12Handshake.cc) · `selection.cipherSuite = certificate ?` | Legacy PSK uses the fixed suite value 0x00a8 in both Hellos. The certificate setting selects 0xc02b, and cipherSuites preferences select among DTLS 1.3 values. | Decode the two suite octets from ClientHello and ServerHello in a legacy PSK exchange, then compare the same fields in a legacy certificate exchange. |

<a name="rfc5746"></a>
## RFC 5746

| Statement | Assessment | Source | Observation | Next check |
| --- | --- | --- | --- | --- |
| [rfc5746-initial-client-signal](../standard/rfc/rfc5746/catalog.md#rfc5746-initial-client-signal) | Located | [Dtls12Handshake.cc](../../../../src/miot/transportlayer/dtls/Dtls12Handshake.cc) · `extension12(extensions, 0xff01, {0});` | The DTLS 1.2 and mixed-version builders include an empty renegotiation_info extension independently of ticket and session ID settings. | Inspect the second ClientHello after a cookie challenge and the opening offer on ticket resumption. |
| [rfc5746-initial-server-signal](../standard/rfc/rfc5746/catalog.md#rfc5746-initial-server-signal) | Located | [Dtls12Session.cc](../../../../src/miot/transportlayer/dtls/Dtls12Session.cc) · `if (signalsRenegotiationInfo(offer))` | The server returns the empty field when it receives the extension or the signaling cipher suite value. Without either signal the server omits the extension. | Check the extension and the selected suite on an abbreviated handshake. |
| [rfc5746-initial-server-length](../standard/rfc/rfc5746/catalog.md#rfc5746-initial-server-length) | Located | [Dtls12Negotiation.cc](../../../../src/miot/transportlayer/dtls/Dtls12Negotiation.cc) · `if (offer.hasRenegotiationInfo)` | After version selection the 1.2 server distinguishes a malformed vector (alert 50) from a nonempty field (alert 40). | Check teardown after an invalid offer that follows a cookie challenge. |
| [rfc5746-initial-client-length](../standard/rfc/rfc5746/catalog.md#rfc5746-initial-client-length) | Located | [Dtls12Session.cc](../../../../src/miot/transportlayer/dtls/Dtls12Session.cc) · `Nonempty DTLS 1.2 renegotiation info` | The client rejects a nonempty field with alert 40 and a malformed length with alert 50. It permits a missing extension. | Check client state and pending data after an invalid response to a resumed offer. |

<a name="rfc6206"></a>
## RFC 6206

| Statement | Assessment | Source | Observation | Next check |
| --- | --- | --- | --- | --- |
| [rfc6206-start](../standard/rfc/rfc6206/catalog.md#rfc6206-start) | Choice | [Rpl.cc](../../../../src/miot/routing/rpl/Rpl.cc) · `handleMessageWhenUp` | Starts at the minimum. | Compare the first interval with both configured bounds. |
| [rfc6206-schedule](../standard/rfc/rfc6206/catalog.md#rfc6206-schedule) | Located | [Rpl.cc](../../../../src/miot/routing/rpl/Rpl.cc) · `beginInterval` | Schedules two events and clears the counter. | Check the sampled time after simulation clock rounding and after a reset. |
| [rfc6206-count](../standard/rfc/rfc6206/catalog.md#rfc6206-count) | Scoped | [Rpl.cc](../../../../src/miot/routing/rpl/Rpl.cc) · `consistent++` | Counts a known lower-rank neighbor with stable parent and rank. The root returns earlier. | Trace repeated advertisements at the root and a non-root under the RPL consistency rules. |
| [rfc6206-suppress](../standard/rfc/rfc6206/catalog.md#rfc6206-suppress) | Located | [Rpl.cc](../../../../src/miot/routing/rpl/Rpl.cc) · `handleMessageWhenUp` | An attached node compares the count with redundancy. Zero disables suppression in this profile. | Compare k−1 and k with an attached node and a fixed interval. |
| [rfc6206-double](../standard/rfc/rfc6206/catalog.md#rfc6206-double) | Located | [Rpl.cc](../../../../src/miot/routing/rpl/Rpl.cc) · `handleMessageWhenUp` | The end event caps the doubled length. | Observe the last growth step and two saturated intervals. |
| [rfc6206-reset](../standard/rfc/rfc6206/catalog.md#rfc6206-reset) | Located | [Rpl.cc](../../../../src/miot/routing/rpl/Rpl.cc) · `inconsistent` | Reschedules only above the minimum. | Compare pending transmission deadlines before and after the same inconsistency at both lengths. |

<a name="rfc6552"></a>
## RFC 6552

| Statement | Assessment | Source | Observation | Next check |
| --- | --- | --- | --- | --- |
| [rfc6552-step](../standard/rfc/rfc6552/catalog.md#rfc6552-step) | Scoped | [Rpl.cc](../../../../src/miot/routing/rpl/Rpl.cc) · `Neighbor::cost` | Clamps the link step to 1–9 with no additional stretch. | Separate clamp behavior from exclusion at the link cost limit. |
| [rfc6552-rank](../standard/rfc/rfc6552/catalog.md#rfc6552-rank) | Choice | [Rpl.cc](../../../../src/miot/routing/rpl/Rpl.cc) · `Neighbor::cost` | Multiplies the step by the configured factor and 256 with zero stretch. The sum saturates at infinite rank. | Vary link estimates at fixed parent rank and repeat near saturation. |
| [rfc6552-factor](../standard/rfc/rfc6552/catalog.md#rfc6552-factor) | Located | [Rpl.cc](../../../../src/miot/routing/rpl/Rpl.cc) · `rankFactor = parameter` | Accepts an OF0 factor from 1 through 4 for all neighbors of the instance. MRHOF uses its own link cost. | Compare parent choice with two eligible neighbors at different costs. |
| [rfc6552-eligible](../standard/rfc/rfc6552/catalog.md#rfc6552-eligible) | Scoped | [Rpl.cc](../../../../src/miot/routing/rpl/Rpl.cc) · `getEligibleParents` | Checks lower integer rank and finite cost. Version handling occurs on DIO reception. | Track a version change and a rank increase against the permitted rank ceiling. |
| [rfc6552-tie](../standard/rfc/rfc6552/catalog.md#rfc6552-tie) | Choice | [Rpl.cc](../../../../src/miot/routing/rpl/Rpl.cc) · `selectParent` | Equal cost favors the current parent. No recency comparison appears in this loop. | Compare equal-cost new parents with arrival order reversed. |
| [rfc6552-backup](../standard/rfc/rfc6552/catalog.md#rfc6552-backup) | Scoped | [Rpl.cc](../../../../src/miot/routing/rpl/Rpl.cc) · `getEligibleParents` | Lists candidates for recomputation without designating a backup in this function. | Follow loss of the preferred parent with one eligible and one stale candidate. Distinguish reselection from a preselected backup. |

<a name="rfc6553"></a>
## RFC 6553

| Statement | Assessment | Source | Observation | Next check |
| --- | --- | --- | --- | --- |
| [rfc6553-header](../standard/rfc/rfc6553/catalog.md#rfc6553-header) | Scoped | [RplData.cc](../../../../src/miot/routing/rpl/RplData.cc) · `ext[3] != 4` | The parser checks length and instance and admits original type 0x63 and updated type 0x23. | Compare the option at consecutive hops in both directions. Vary length and instance independently of the type. |
| [rfc6553-rank](../standard/rfc/rfc6553/catalog.md#rfc6553-rank) | Scoped | [RplData.cc](../../../../src/miot/routing/rpl/RplData.cc) · `if (ext[4] & RANK_ERROR)` | A contradictory finite sender rank calls inconsistent before testing the flag. An existing flag causes rejection. | Hold direction and ranks fixed and toggle Rank-Error. Inspect forwarding, the outgoing flag and the interval restart above the minimum. |

<a name="rfc6554"></a>
## RFC 6554

| Statement | Assessment | Source | Observation | Next check |
| --- | --- | --- | --- | --- |
| [rfc6554-vector](../standard/rfc/rfc6554/catalog.md#rfc6554-vector) | Located | [RplData.cc](../../../../src/miot/routing/rpl/RplData.cc) · `sourceRoute` | Uses the first path element as destination and encodes the suffix. | Compare every address on a path with two distinct intermediate hops. |
| [rfc6554-compression](../standard/rfc/rfc6554/catalog.md#rfc6554-compression) | Located | [RplData.cc](../../../../src/miot/routing/rpl/RplData.cc) · `cmprI` | Uses separate widths and falls back to full addresses if the common prefix check fails. | Use unequal widths and a non-aligned suffix, then change the shared prefix. |
| [rfc6554-advance](../standard/rfc/rfc6554/catalog.md#rfc6554-advance) | Located | [RplData.cc](../../../../src/miot/routing/rpl/RplData.cc) · `advanceSegment` | Reconstructs the selected suffix and writes the old destination into its slot. | Compare the consumed entry, destination and count at every hop, including zero on entry. |
| [rfc6554-count](../standard/rfc/rfc6554/catalog.md#rfc6554-count) | Scoped | [RplData.cc](../../../../src/miot/routing/rpl/RplData.cc) · `bytes[3] > count` | Rejects an excessive count and reports offset 3 in the routing header for eligible root traffic. | Repeat with unequal suffix widths and an oversized quote. Check the return path at the root. |
| [rfc6554-loop](../standard/rfc/rfc6554/catalog.md#rfc6554-loop) | Located | [RplData.cc](../../../../src/miot/routing/rpl/RplData.cc) · `localTable->isLocalAddress` | Checks the reconstructed vector for two local addresses separated by a nonlocal address before committing the swap. | Place local addresses on different interfaces and compare a literal repeat with distinct aliases. |

<a name="rfc6719"></a>
## RFC 6719

| Statement | Assessment | Source | Observation | Next check |
| --- | --- | --- | --- | --- |
| [rfc6719-limit](../standard/rfc/rfc6719/catalog.md#rfc6719-limit) | Choice | [Rpl.cc](../../../../src/miot/routing/rpl/Rpl.cc) · `Neighbor::cost` | Rejects estimated transmission cost above 512 in units of 1/128. Reachability is checked separately. | Compare costs at and above the limit with a recent acknowledgement. |
| [rfc6719-minimum](../standard/rfc/rfc6719/catalog.md#rfc6719-minimum) | Located | [Rpl.cc](../../../../src/miot/routing/rpl/Rpl.cc) · `selectParent` | Scans eligible neighbors and favors the incumbent on ties. | Compare a tie and a unique minimum with the incumbent ineligible. |
| [rfc6719-retain](../standard/rfc/rfc6719/catalog.md#rfc6719-retain) | Choice | [Rpl.cc](../../../../src/miot/routing/rpl/Rpl.cc) · `selectParent` | Retains a finite lower-rank incumbent on a strictly smaller improvement. | Compare the selected next hop one cost unit below, at and above the threshold. |
| [rfc6719-empty](../standard/rfc/rfc6719/catalog.md#rfc6719-empty) | Scoped | [Rpl.cc](../../../../src/miot/routing/rpl/Rpl.cc) · `selectParent` | Starts selection with an unspecified address and infinite rank. The mapping to MAX_PATH_COST needs confirmation. | Empty the neighbor set and inspect preferred address, rank and advertised cost separately. |

<a name="rfc6762"></a>
## RFC 6762

| Statement | Assessment | Source | Observation | Next check |
| --- | --- | --- | --- | --- |
| [rfc6762-query](../standard/rfc/rfc6762/catalog.md#rfc6762-query) | Located | [ThreadService.cc](../../../../src/miot/routing/thread/ThreadService.cc) · `Bytes makeQuery()` | The browser generates a single PTR question with a zero flags word. | Capture the query to ff02::fb port 5353 and decode all three fields independently. |
| [rfc6762-id](../standard/rfc/rfc6762/catalog.md#rfc6762-id) | Located | [ThreadService.cc](../../../../src/miot/routing/thread/ThreadService.cc) · `!multicastAnswer && id !=` | The registrar sends ID zero. The browser ignores both ID bytes for the supported multicast response while retaining the question count and record checks. Unicast traffic still requires ID one. | Vary the ID in a unicast reply and compare it with a matching unicast control. |

<a name="rfc6763"></a>
## RFC 6763

| Statement | Assessment | Source | Observation | Next check |
| --- | --- | --- | --- | --- |
| [rfc6763-browse](../standard/rfc/rfc6763/catalog.md#rfc6763-browse) | Scoped | [ThreadService.cc](../../../../src/miot/routing/thread/ThreadService.cc) · `question(b, service, 12)` | The browser asks for PTR and expects one configured instance in a successful response. | Compare one and two PTR answers and an empty directory. Separate absence of a match from rejection of a multi-instance answer. |
| [rfc6763-resolve](../standard/rfc/rfc6763/catalog.md#rfc6763-resolve) | Scoped | [ThreadService.cc](../../../../src/miot/routing/thread/ThreadService.cc) · `Invalid DNS SRV` | The answer bundles SRV, TXT and AAAA. The browser checks the expected instance and an empty TXT string. | Change just the SRV port or target, then vary the TXT contents. Trace the endpoint reported to the consumer. |

<a name="rfc7390"></a>
## RFC 7390

| Statement | Assessment | Source | Observation | Next check |
| --- | --- | --- | --- | --- |
| [rfc7390-non](../standard/rfc/rfc7390/catalog.md#rfc7390-non) | Located | [CoapGroup.cc](../../../../src/miot/applications/coap/CoapGroup.cc) · `header->setMessageType(COAP_TYPE_NON)` | The group client chooses NON before submitting the multicast request. | Capture the first GroupGet and GroupPut datagrams. Compare destination, method and type with a unicast confirmable control. |
| [rfc7390-suppression](../standard/rfc/rfc7390/catalog.md#rfc7390-suppression) | Scoped | [CoapGroup.cc](../../../../src/miot/applications/coap/CoapGroup.cc) · `it == resources.end()` | A missing resource returns silently. The handler uses fixed checks for supported options and methods. | Request an absent resource and a present resource on the same servers. Confirm ingress and watch each source over the full response interval. |
| [rfc7390-leisure](../standard/rfc/rfc7390/catalog.md#rfc7390-leisure) | Located | [CoapGroup.cc](../../../../src/miot/applications/coap/CoapGroup.cc) · `uniform(0, leisure.dbl())` | The group handler temporarily sets a sampled delay before passing the request to the ordinary server. | Measure time from reception to response submission separately at each server across seeds. Exclude network delay. |

<a name="rfc7668"></a>
## RFC 7668

| Statement | Assessment | Source | Observation | Next check |
| --- | --- | --- | --- | --- |
| [rfc7668-setup](../standard/rfc/rfc7668/catalog.md#rfc7668-setup) | Scoped | [BleCredit.cc](../../../../src/miot/applications/ble/BleCredit.cc) · `networkReady()` | The credit channel signals readiness after setup. The selected service depends on configuration. | Check the requested service and block channel acceptance while observing queued IPv6 traffic. Discovery needs separate evidence. |
| [rfc7668-mtu](../standard/rfc/rfc7668/catalog.md#rfc7668-mtu) | Choice | [BleNetworkAdapter.cc](../../../../src/miot/linklayer/ble/BleNetworkAdapter.cc) · `setMtu` | Sets 1280 and checks uncompressed size before encoding. | Compare 1280 and 1281 octets on an established channel and distinguish link segmentation from IPv6 packet size. |
| [rfc7668-iid](../standard/rfc/rfc7668/catalog.md#rfc7668-iid) | Located | [BleNetworkAdapter.cc](../../../../src/miot/linklayer/ble/BleNetworkAdapter.cc) · `iid(` | Builds an interface token and compensates for the shared codec’s bit inversion. | Use peer addresses with opposite universal/local bits and compare reconstructed addresses with the channel endpoints. |
| [rfc7668-register](../standard/rfc/rfc7668/catalog.md#rfc7668-register) | Gap | [BleNetworkAdapter.cc](../../../../src/miot/linklayer/ble/BleNetworkAdapter.cc) · `configureNetworkInterface` | The adapter configures a static peer pair. The BLE path inspected here has no registration exchange. | Trace a new global address through the connected IPv6 stack and verify whether registration occurs there. |
| [rfc7668-context](../standard/rfc/rfc7668/catalog.md#rfc7668-context) | Scoped | [BleNetworkAdapter.cc](../../../../src/miot/linklayer/ble/BleNetworkAdapter.cc) · `LowpanNhcCodec::encode` | Passes a null context table for encoding. Router advertisement generation lies outside this adapter. | Inspect advertisements for two prefixes and subsequent context selection. |
| [rfc7668-order](../standard/rfc/rfc7668/catalog.md#rfc7668-order) | Located | [BleIpv6.cc](../../../../src/miot/applications/ble/BleIpv6.cc) · `be16` | The UDP example writes ports in big-endian order. | Read asymmetric port bytes before the receiving helper reconstructs the header. |
| [rfc7668-elide](../standard/rfc/rfc7668/catalog.md#rfc7668-elide) | Scoped | [BleIpv6.cc](../../../../src/miot/applications/ble/BleIpv6.cc) · `encodeIpv6Udp` | The UDP example elides both link-local addresses in one fixed encoding. | Decode source mode on the channel and compare against the separate network adapter path. |

<a name="rfc768"></a>
## RFC 768

| Statement | Assessment | Source | Observation | Next check |
| --- | --- | --- | --- | --- |
| [rfc768-ports](../standard/rfc/rfc768/catalog.md#rfc768-ports) | Scoped | [CoapEndpointBase.cc](../../../../src/miot/applications/coap/CoapEndpointBase.cc) · `socket.sendTo(packet, destAddr, destPort)` | Plain CoAP binds a local address and port and supplies the destination pair per send. Receive indications supply the source pair and the destination address. INET implements UDP demultiplexing. | With two destination addresses sharing a port and two sending ports, compare each socket indication and reply destination with the independently selected address and port pairs. |
| [rfc768-datagrams](../standard/rfc/rfc768/catalog.md#rfc768-datagrams) | Scoped | [CoapEndpointBase.cc](../../../../src/miot/applications/coap/CoapEndpointBase.cc) · `CoapEndpointBase::socketDataArrived` | Each plain UDP callback passes its Packet to the CoAP datagram parser. INET is responsible for preserving the datagram at delivery. | Send two datagrams back to back with different payloads and lengths. Compare the number of receive indications and the full bytes and source pair on each. |
| [rfc768-length](../standard/rfc/rfc768/catalog.md#rfc768-length) | Located | [LowpanUdpNhcCodec.cc](../../../../src/miot/linklayer/lowpan/LowpanUdpNhcCodec.cc) · `LowpanUdpNhcCodec::decode` | UDP NHC checks the original length against the UDP extent on encode and reconstructs the length from the supplied extent on decode. | Inspect the restored header for empty and three-octet payloads with an IPv6 extension header before UDP. Expect lengths 8 and 11. Compare with a separately built datagram whose UDP length is inconsistent. |
| [rfc768-checksum](../standard/rfc/rfc768/catalog.md#rfc768-checksum) | Scoped | [LowpanUdpNhcCodec.cc](../../../../src/miot/linklayer/lowpan/LowpanUdpNhcCodec.cc) · `header->setChecksum(int(bytes[6]) << 8` | UDP NHC copies and restores the carried checksum and rejects an elided checksum on decode. IPv6 checksum computation and receive validation are separate from carrying the field. | Use an independently calculated IPv6 UDP checksum for an odd-length payload and inspect the compressed and restored checksum. Change one payload octet without updating the checksum and observe delivery separately. |

<a name="rfc7685"></a>
## RFC 7685

| Statement | Assessment | Source | Observation | Next check |
| --- | --- | --- | --- | --- |
| [rfc7685-padding-no-echo](../standard/rfc/rfc7685/catalog.md#rfc7685-padding-no-echo) | Located | [DtlsAssociation.cc](../../../../src/miot/transportlayer/dtls/DtlsAssociation.cc) · `void DtlsAssociation::sendServerFlight()` | Rfc9147AmplificationIsolation and Rfc9147HalfOpenLimit inject zero-filled type 21 at the tap of a certificate exchange. The server decoder skips the payload and its explicit reply extension lists omit type 21. The fixtures exercise resource limits, and production does not generate ClientHello padding. | Confirm the injected extension at the server input, then decode the complete server Hello and EncryptedExtensions vectors for the correlated association and check that type 21 is absent. |

<a name="rfc7731"></a>
## RFC 7731

| Statement | Assessment | Source | Observation | Next check |
| --- | --- | --- | --- | --- |
| [rfc7731-seed](../standard/rfc/rfc7731/catalog.md#rfc7731-seed) | Scoped | [LowpanIpv6.cc](../../../../src/miot/linklayer/lowpan/LowpanIpv6.cc) · `options.findByType(0x6d)` | The RPL decoder selects a two-byte option with a zero flags octet and reads the second byte as sequence. | Keep the sequence fixed and alternate two global sources. Check independent admission before repeating the first source. |
| [rfc7731-duplicates](../standard/rfc/rfc7731/catalog.md#rfc7731-duplicates) | Scoped | [LowpanIpv6.cc](../../../../src/miot/linklayer/lowpan/LowpanIpv6.cc) · `rplMplSeen.count(key)` | The RPL path remembers source and sequence pairs for 60 seconds with a 256-entry bound. This cache alone does not establish MinSequence processing. | Replay a buffered pair, an unseen older number and a wrapped sequence. Inspect local delivery and forwarding before and after cache expiry. |

<a name="rfc7925"></a>
## RFC 7925

| Statement | Assessment | Source | Observation | Next check |
| --- | --- | --- | --- | --- |
| [rfc7925-psk-suite](../standard/rfc/rfc7925/catalog.md#rfc7925-psk-suite) | Outside | [Dtls12Negotiation.cc](../../../../src/miot/transportlayer/dtls/Dtls12Negotiation.cc) · `Association::PSK_AES_128_GCM_SHA256` | The DTLS 1.2 PSK branch admits the local GCM suite. The constrained profile's CCM_8 option is absent from that branch. | Offer only the CCM_8 PSK suite and compare selection or alert with a control offering the modeled GCM suite. |
| [rfc7925-certificate-suite](../standard/rfc/rfc7925/catalog.md#rfc7925-certificate-suite) | Outside | [Dtls12Negotiation.cc](../../../../src/miot/transportlayer/dtls/Dtls12Negotiation.cc) · `Association::ECDHE_ECDSA_AES_128_GCM_SHA256` | The certificate branch uses ECDHE_ECDSA with AES-128-GCM. | Keep the group and signature lists fixed and compare a certificate ClientHello offering only CCM_8 with one offering the modeled GCM suite. |
| [rfc7925-sha256-option](../standard/rfc/rfc7925/catalog.md#rfc7925-sha256-option) | Located | [Dtls12Handshake.cc](../../../../src/miot/transportlayer/dtls/Dtls12Handshake.cc) · `extension12(extensions, 13, {0,2,4,3})` | A 1.2-only certificate client sends the SHA-256/ECDSA pair. The mixed certificate offer also includes that pair, and the 1.2 server requires it for this suite. | Decode type 13 from emitted certificate and PSK 1.2-only offers. Compare the certificate path with the pair removed and observe whether it selects the suite. |

<a name="rfc8085"></a>
## RFC 8085

| Statement | Assessment | Source | Observation | Next check |
| --- | --- | --- | --- | --- |
| [rfc8085-aggregate](../standard/rfc/rfc8085/catalog.md#rfc8085-aggregate) | Scoped | [CoapEndpointBase.cc](../../../../src/miot/applications/coap/CoapEndpointBase.cc) · `peerCongestion[item.peer]` | CoAP tracks a confirmable exchange limit and post-timeout pacing per peer endpoint. The port and session contribute to the key, so this queue alone does not establish a host-wide aggregate. | Queue confirmable exchanges to two listening ports at one IP address under induced loss. Measure combined UDP output and compare with the same workload targeting one port. |
| [rfc8085-low-volume-backoff](../standard/rfc/rfc8085/catalog.md#rfc8085-low-volume-backoff) | Choice | [CoapEndpointBase.cc](../../../../src/miot/applications/coap/CoapEndpointBase.cc) · `ex.currentTimeout *= 2.0` | Confirmable CoAP retries double a timer drawn from the configured ACK timeout and random factor. The default initial timer is based on 2 seconds. This describes the CoAP retry path. | Lose the first two confirmable datagrams to one reachable peer and record both retry intervals. In a control, deliver the matching acknowledgement before the first retry and check that retries end. |
| [rfc8085-size](../standard/rfc/rfc8085/catalog.md#rfc8085-size) | Scoped | [DtlsPathMtu.cc](../../../../src/miot/transportlayer/dtls/DtlsPathMtu.cc) · `DtlsAssociation::udpPayloadBudget` | DTLS uses a discovered UDP budget when the feature is enabled and a configured payload limit otherwise. The fixed budget depends on the scenario path, and plain CoAP sends through its own UDP path. | Lower the path MTU below the configured fixed payload plus headers. Compare ordinary DTLS data output after convergence with discovery enabled and disabled, including total IP size and fragmentation. |
| [rfc8085-headers](../standard/rfc/rfc8085/catalog.md#rfc8085-headers) | Scoped | [DtlsPathMtu.cc](../../../../src/miot/transportlayer/dtls/DtlsPathMtu.cc) · `auto hint = size_t(mtu - consumed)` | For a matching Packet Too Big quote, DTLS subtracts the quote’s consumed front offset from the reported MTU. The result depends on the UDP/IP handoff offset covering all stripped headers. | Quote an active DTLS probe over IPv6 with and without an extension header while holding the reported MTU fixed. Compare the resulting hint with the MTU less the actual IP and UDP header lengths. |

<a name="rfc8180"></a>
## RFC 8180

| Statement | Assessment | Source | Observation | Next check |
| --- | --- | --- | --- | --- |
| [rfc8180-cell](../standard/rfc/rfc8180/catalog.md#rfc8180-cell) | Choice | [Ieee802154Tsch.cc](../../../../src/miot/linklayer/ieee802154/Ieee802154Tsch.cc) · `Ieee802154Tsch::linkDescriptor` | The beacon descriptor encodes four option bits and both offsets zero. The bootstrap check requires those offsets locally. | Decode the slotframe length, cell count, offsets and options from an enhanced beacon. Compare the receiver schedule after joining. |
| [rfc8180-timing](../standard/rfc/rfc8180/catalog.md#rfc8180-timing) | Scoped | [Ieee802154Tsch.cc](../../../../src/miot/linklayer/ieee802154/Ieee802154Tsch.cc) · `Ieee802154Tsch::createBeacon` | The beacon advertises template 0 and hopping identifier 1 for a preconfigured sequence. The identifier alone does not verify physical timing or channel order. | Compare both elements with the receiver configuration. Measure consecutive slot start times and channels across a hopping cycle. |

<a name="rfc8422"></a>
## RFC 8422

| Statement | Assessment | Source | Observation | Next check |
| --- | --- | --- | --- | --- |
| [rfc8422-offered-group](../standard/rfc/rfc8422/catalog.md#rfc8422-offered-group) | Scoped | [Dtls12Negotiation.cc](../../../../src/miot/transportlayer/dtls/Dtls12Negotiation.cc) · `contains(offer.groups` | The legacy certificate branch requires group 23 in the offer. Certificate bytes are opaque, so the certificate key's curve is outside this observation. | Hold the suite and signature list fixed. Compare offers containing only 23, only 29 and no group list. Inspect the selected group in any resulting ServerKeyExchange. |
| [rfc8422-point-formats](../standard/rfc/rfc8422/catalog.md#rfc8422-point-formats) | Located | [Dtls12Negotiation.cc](../../../../src/miot/transportlayer/dtls/Dtls12Negotiation.cc) · `if (offer.hasPointFormats)` | The legacy path checks the list length and rejects a list without zero for a defined curve. Dtls12Session returns uncompressed format 0 for an offered list on the certificate path. | Compare omission, a mixed list and a list without zero. Extend the check to malformed lengths, abbreviated handshakes and the client response to a malformed ServerHello. |
| [rfc8422-p256-key-exchange](../standard/rfc/rfc8422/catalog.md#rfc8422-p256-key-exchange) | Located | [Dtls12PacketSerializer.cc](../../../../src/miot/transportlayer/dtls/Dtls12PacketSerializer.cc) · `Unsupported DTLS 1.2 curve type` | The server field codec uses named_curve (3) and both key exchange vectors have one-octet lengths. The handshake checks group 23 on the client and point length and format on both sides. | Decode the two key exchange messages independently and check the lengths and point prefixes. Vary the server group, point length or point prefix one at a time and observe handshake rejection. |

<a name="rfc8610"></a>
## RFC 8610

| Statement | Assessment | Source | Observation | Next check |
| --- | --- | --- | --- | --- |
| [rfc8610-array](../standard/rfc/rfc8610/catalog.md#rfc8610-array) | Scoped | [Senml.cc](../../../../src/miot/applications/lwm2m/Senml.cc) · `if (count < 1)` | The decoder requires a nonempty pack. The encoder writes the supplied count directly. This comparison uses the informative schema only. | Compare zero and one record at the decoder and trace whether a Read can pass an empty collection to the encoder. |
| [rfc8610-map](../standard/rfc/rfc8610/catalog.md#rfc8610-map) | Scoped | [Senml.cc](../../../../src/miot/applications/lwm2m/Senml.cc) · `int label = read(0)` | The decoder dispatches by label in either position within a two-pair record. It implements a fixed subset of SenML. | Exchange the positions of the name and integer pairs and compare the decoded path and value. |

<a name="rfc8613"></a>
## RFC 8613

| Statement | Assessment | Source | Observation | Next check |
| --- | --- | --- | --- | --- |
| [rfc8613-fields](../standard/rfc/rfc8613/catalog.md#rfc8613-fields) | Scoped | [JoinContext.cc](../../../../src/miot/applications/cojp/JoinContext.cc) · `option.push_back(8)` | The join option places an eight-byte identity after the Partial IV and context length. The kid is empty. | Capture join options at sequences 255 and 256. Decode each field independently and verify the context survives the width change. |
| [rfc8613-reserved](../standard/rfc/rfc8613/catalog.md#rfc8613-reserved) | Scoped | [JoinContext.cc](../../../../src/miot/applications/cojp/JoinContext.cc) · `option != optionFor(identity, sequence)` | The receiver compares the entire option with a locally generated encoding, including flags. | Set one reserved bit on an otherwise accepted fresh request. Compare parsing and admission with a fresh unmodified control. |

<a name="rfc8724"></a>
## RFC 8724

| Statement | Assessment | Source | Observation | Next check |
| --- | --- | --- | --- | --- |
| [rfc8724-match](../standard/rfc/rfc8724/catalog.md#rfc8724-match) | Scoped | [Rule30.cc](../../../../src/miot/linklayer/schc/Rule30.cc) · `Context::compress` | Validates descriptors at provisioning and scans rules in port order for the selected IPv6/UDP direction. | Change only the device port and then reverse direction with two eligible rules. |
| [rfc8724-fallback](../standard/rfc/rfc8724/catalog.md#rfc8724-fallback) | Located | [Rule30.cc](../../../../src/miot/linklayer/schc/Rule30.cc) · `Encoded{22, p}` | Returns port 22 with the original packet after exhausting rules. | Compare one mismatched target with an invalid packet rejected before matching. |
| [rfc8724-residue](../standard/rfc/rfc8724/catalog.md#rfc8724-residue) | Located | [Rule30.cc](../../../../src/miot/linklayer/schc/Rule30.cc) · `Action::ValueSent` | Appends the selected field bits before copying the payload. | Reverse two unequal descriptors and inspect the transmitted bits independently of decompression. |
| [rfc8724-padding](../standard/rfc/rfc8724/catalog.md#rfc8724-padding) | Located | [DownlinkFragment.h](../../../../src/miot/linklayer/schc/DownlinkFragment.h) · `uplinkRcs` | The downlink builder adds the last fragment’s padding before packing the check input. | Compare a byte-aligned end with a non-aligned end using independently derived check inputs. |
| [rfc8724-noack-feedback](../standard/rfc/rfc8724/catalog.md#rfc8724-noack-feedback) | Located | [SchcLive.cc](../../../../src/miot/linklayer/schc/SchcLive.cc) · `receiveMulticast` | The group input has no path to ACK or Receiver-Abort. | Watch every device output during success and failure with a unicast control. |
| [rfc8724-noack-rcs](../standard/rfc/rfc8724/catalog.md#rfc8724-noack-rcs) | Located | [MulticastReceiver.h](../../../../src/miot/linklayer/schc/MulticastReceiver.h) · `uplinkRcs` | The receiver checks the packet including final padding and resets after All-1. | Flip only the final checksum bit and verify reuse after rejection. |
| [rfc8724-noack-timer](../standard/rfc/rfc8724/catalog.md#rfc8724-noack-timer) | Located | [SchcLive.cc](../../../../src/miot/linklayer/schc/SchcLive.cc) · `multicastExpiry` | Regular tiles refresh a timer that discards the partial packet without sending feedback. | Compare gaps just below and above expiry and then try two short gaps with a longer total duration. |
| [rfc8724-tiles](../standard/rfc/rfc8724/catalog.md#rfc8724-tiles) | Located | [UplinkFragment.cc](../../../../src/miot/linklayer/schc/UplinkFragment.cc) · `fragmentUplink` | Groups contiguous tiles and sends tile zero separately. | Cross a window boundary with a budget permitting multiple tiles. |
| [rfc8724-retry](../standard/rfc/rfc8724/catalog.md#rfc8724-retry) | Located | [SchcLive.cc](../../../../src/miot/linklayer/schc/SchcLive.cc) · `void retry` | Retries All-1 for the last window and queues sender abort at the limit. | Lose the final response and observe the last retry and the next timeout separately. |
| [rfc8724-repair](../standard/rfc/rfc8724/catalog.md#rfc8724-repair) | Scoped | [SchcLive.cc](../../../../src/miot/linklayer/schc/SchcLive.cc) · `missingLast` | Selects missing regular tiles and distinguishes a missing All-1 from a request for feedback. | Compare loss of one regular tile with loss of the final tile and decode the subsequent control message. |
| [rfc8724-window](../standard/rfc/rfc8724/catalog.md#rfc8724-window) | Located | [SchcLive.cc](../../../../src/miot/linklayer/schc/SchcLive.cc) · `void feedback` | Scans earlier windows before reporting the last one. | Omit tiles in two windows, repair only the first and compare the next bitmap. |
| [rfc8724-integrity](../standard/rfc/rfc8724/catalog.md#rfc8724-integrity) | Located | [SchcLive.cc](../../../../src/miot/linklayer/schc/SchcLive.cc) · `uplinkRcs(candidate)` | Checks contiguous tiles and the reassembly sequence before delivery. | Compare identical tile coverage with two different check sequences. |
| [rfc8724-expire](../standard/rfc/rfc8724/catalog.md#rfc8724-expire) | Located | [SchcLive.cc](../../../../src/miot/linklayer/schc/SchcLive.cc) · `SCHC inactivity expired` | Queues an abort for an undelivered assembly and removes its state. | Observe both the control frame and later reuse of the session after expiry. |

<a name="rfc8949"></a>
## RFC 8949

| Statement | Assessment | Source | Observation | Next check |
| --- | --- | --- | --- | --- |
| [rfc8949-argument](../standard/rfc/rfc8949/catalog.md#rfc8949-argument) | Scoped | [Senml.cc](../../../../src/miot/applications/lwm2m/Senml.cc) · `if (info > 26)` | The decoder accepts up to four argument bytes and bounds the result by INT_MAX. Eight-byte forms are outside this profile. | Compare independent encodings of 23 and 24 and of 255 and 256. Include an eight-byte encoding of 24 as a valid form outside the profile. |
| [rfc8949-strings](../standard/rfc/rfc8949/catalog.md#rfc8949-strings) | Scoped | [Senml.cc](../../../../src/miot/applications/lwm2m/Senml.cc) · `return major == 2` | Binary resources accept arbitrary bytes. Text is restricted to printable ASCII. | Compare a two-byte UTF-8 character under the text label with the same bytes under the binary label. Separate the local text restriction from CBOR validity. |
| [rfc8949-containers](../standard/rfc/rfc8949/catalog.md#rfc8949-containers) | Located | [Senml.cc](../../../../src/miot/applications/lwm2m/Senml.cc) · `append(result, 4, records.size())` | The encoder counts records in the array and opens each record with 0xa2 for two pairs. | Inspect a two-record pack independently. Expect 0x82 followed by two complete maps with two pairs each. |
| [rfc8949-incomplete](../standard/rfc/rfc8949/catalog.md#rfc8949-incomplete) | Located | [Senml.cc](../../../../src/miot/applications/lwm2m/Senml.cc) · `size_t(n) > data.size() - cursor` | The string reader rejects a short body. The decoder publishes the temporary collection only after consuming the entire pack. | Truncate the last byte of a second string record and verify failure without publishing the first record. Restore the byte as a control. |

<a name="rfc9011"></a>
## RFC 9011

| Statement | Assessment | Source | Observation | Next check |
| --- | --- | --- | --- | --- |
| [rfc9011-ports](../standard/rfc/rfc9011/catalog.md#rfc9011-ports) | Scoped | [Rule30.cc](../../../../src/miot/linklayer/schc/Rule30.cc) · `conflicting SCHC port` | The context reserves control ports and forbids duplicate compression identifiers. Matching peer configurations are provisioned separately. | Compare asymmetric rule tables and inspect both FPort and the selected local rule. |
| [rfc9011-numbers](../standard/rfc/rfc9011/catalog.md#rfc9011-numbers) | Choice | [Rule30.cc](../../../../src/miot/linklayer/schc/Rule30.cc) · `Encoded{22, p}` | Reserves these values and emits 22 on fallback. | Read all three ports on the channel, including reverse-direction feedback. |
| [rfc9011-support](../standard/rfc/rfc9011/catalog.md#rfc9011-support) | Located | [Rule30.cc](../../../../src/miot/linklayer/schc/Rule30.cc) · `EVP_Q_mac` | Rule 30 uses the first eight AES-128 CMAC octets as its device target in both directions. The live adapter can switch to a second provisioned key after activation. | Compare the targets against Figure 6 and vary each input separately. |
| [rfc9011-use](../standard/rfc/rfc9011/catalog.md#rfc9011-use) | Choice | [SchcContext.h](../../../../src/miot/linklayer/schc/SchcContext.h) · `sessionRule` | Paired inputs select the computation in LiveEchoSessionIid. With neither input the built-in rule retains IID 1 unless a custom table is supplied. | Compare the uplink source and echo destination across both configurations. |
| [rfc9011-shared](../standard/rfc/rfc9011/catalog.md#rfc9011-shared) | Scoped | [Rule30.cc](../../../../src/miot/linklayer/schc/Rule30.cc) · `defaultRule` | The default rule uses IID 1 in both directions. Users must provision matching identifiers when supplying custom rule tables. | Vary only the peer’s static identifier and inspect the reconstructed address. |
| [rfc9011-zero](../standard/rfc/rfc9011/catalog.md#rfc9011-zero) | Located | [Rule30.cc](../../../../src/miot/linklayer/schc/Rule30.cc) · `void append` | Allocates zero-filled bytes when appending compression residue bits. | Use a non-octet residue and inspect its unused bits separately from the fragmentation header. |
| [rfc9011-uplink](../standard/rfc/rfc9011/catalog.md#rfc9011-uplink) | Located | [UplinkFragment.cc](../../../../src/miot/linklayer/schc/UplinkFragment.cc) · `fragmentUplink` | Computes window and counter from the tile index and limits the packet including its inner identifier to 2520 octets. | Compare 630 and 631 octets and then 2520 and 2521. |
| [rfc9011-last](../standard/rfc/rfc9011/catalog.md#rfc9011-last) | Choice | [UplinkFragment.cc](../../../../src/miot/linklayer/schc/UplinkFragment.cc) · `fragmentUplink` | Reserves the tail for All-1 and checks the available bytes. | Change the budget between fragments and inspect any retransmission of the tail. |
| [rfc9011-policy](../standard/rfc/rfc9011/catalog.md#rfc9011-policy) | Located | [SchcLive.cc](../../../../src/miot/linklayer/schc/SchcLive.cc) · `ackEachWindow` | Both sending and receiving paths consult the per-window setting. | Compare the first full window with the setting enabled and disabled on both peers. |
| [rfc9011-unicast](../standard/rfc/rfc9011/catalog.md#rfc9011-unicast) | Located | [SchcLive.cc](../../../../src/miot/linklayer/schc/SchcLive.cc) · `downlinkAck` | Progress is tied to feedback for the outstanding tile. | Delay feedback for one tile across a window transition and inspect the next transmission. |
| [rfc9011-device](../standard/rfc/rfc9011/catalog.md#rfc9011-device) | Scoped | [SchcLive.cc](../../../../src/miot/linklayer/schc/SchcLive.cc) · `receiveMulticast` | The device accepts port 21 fragments on provisioned multicast group inputs without sending feedback. One assembly occupies the port. | Connect an accepted group payload to the device through a scheduled radio reception. |
| [rfc9011-gateway](../standard/rfc/rfc9011/catalog.md#rfc9011-gateway) | Outside | [SchcLive.cc](../../../../src/miot/linklayer/schc/SchcLive.cc) · `startDownlink` | The gateway starts a unicast transfer keyed by a device session. | Keep optional gateway support separate from the device obligation. |
| [rfc9011-regular](../standard/rfc/rfc9011/catalog.md#rfc9011-regular) | Located | [SchcLive.cc](../../../../src/miot/linklayer/schc/SchcLive.cc) · `void acknowledge` | Tracks the acknowledgment request identifier and limits attempts before receiver abort. | Keep both receive windows empty and count transmitted acknowledgments and the terminal control message. |
| [rfc9011-final](../standard/rfc/rfc9011/catalog.md#rfc9011-final) | Located | [SchcLive.cc](../../../../src/miot/linklayer/schc/SchcLive.cc) · `downlinkTimeout` | Submits a request for the current window until termination. | Lose the final response and distinguish a request from a repeated data fragment. |
| [rfc9011-opportunity](../standard/rfc/rfc9011/catalog.md#rfc9011-opportunity) | Located | [SchcLive.cc](../../../../src/miot/linklayer/schc/SchcLive.cc) · `opportunityInterval` | Derives the interval from gateway inactivity divided by nine, eight and the configured factor. | Compare actual radio transmission spacing with the timer schedule when the MAC delays an uplink. |

<a name="rfc9031"></a>
## RFC 9031

| Statement | Assessment | Source | Observation | Next check |
| --- | --- | --- | --- | --- |
| [rfc9031-post](../standard/rfc/rfc9031/catalog.md#rfc9031-post) | Scoped | [CojpEndpoint.cc](../../../../src/miot/applications/cojp/CojpEndpoint.cc) · `COAP_TYPE_CON` | The outer request carries host, proxy scheme and OSCORE. JoinContext builds the inner path and payload using simulated protection. | Inspect outer and inner fields separately before and after the proxy. |
| [rfc9031-proxy](../standard/rfc/rfc9031/catalog.md#rfc9031-proxy) | Located | [CojpEndpoint.cc](../../../../src/miot/applications/cojp/CojpEndpoint.cc) · `CoJP-forward` | Builds a NON request with return state in the token. | Compare two pledges with different return addresses and reversed response order. |
| [rfc9031-response](../standard/rfc/rfc9031/catalog.md#rfc9031-response) | Located | [CojpEndpoint.cc](../../../../src/miot/applications/cojp/CojpEndpoint.cc) · `CoJP-configuration` | Sends the configuration via the proxy. The pledge calls completeJoin after verification. | Distinguish transmission, response correlation and actual MAC admission by withholding the response. |
| [rfc9031-network](../standard/rfc/rfc9031/catalog.md#rfc9031-network) | Scoped | [JoinContext.cc](../../../../src/miot/applications/cojp/JoinContext.cc) · `JoinContext::request` | Uses a two-byte PAN identifier in a fixed map. | Compare the advertised identifier with the decoded request and the network selected by the registrar. |
| [rfc9031-role](../standard/rfc/rfc9031/catalog.md#rfc9031-role) | Scoped | [JoinContext.cc](../../../../src/miot/applications/cojp/JoinContext.cc) · `JoinContext::accept` | Compares against a fixed request without a role field. | Compare an omitted role with explicit role zero and a border router request. |
| [rfc9031-keys](../standard/rfc/rfc9031/catalog.md#rfc9031-keys) | Scoped | [JoinContext.cc](../../../../src/miot/applications/cojp/JoinContext.cc) · `readKey` | The pledge expects two distinct entries plus a registrar address. | Separate the empty set from a valid single entry and an omitted set, then inspect installation. |

<a name="rfc9146"></a>
## RFC 9146

| Statement | Assessment | Source | Observation | Next check |
| --- | --- | --- | --- | --- |
| [rfc9146-offer](../standard/rfc/rfc9146/catalog.md#rfc9146-offer) | Located | [Dtls12Handshake.cc](../../../../src/miot/transportlayer/dtls/Dtls12Handshake.cc) · `cidOffered` | Builds a length-prefixed local value. The accepting server takes its outbound value from the offer. | Compare an absent offer, an empty offer and a nonempty offer. |
| [rfc9146-send](../standard/rfc/rfc9146/catalog.md#rfc9146-send) | Located | [Dtls12Handshake.cc](../../../../src/miot/transportlayer/dtls/Dtls12Handshake.cc) · `protectRecord` | Selects the header using negotiation, epoch and peer identifier. | Read both directions before and after the change of epoch with only one nonempty identifier. |
| [rfc9146-length](../standard/rfc/rfc9146/catalog.md#rfc9146-length) | Scoped | [Dtls12Handshake.cc](../../../../src/miot/transportlayer/dtls/Dtls12Handshake.cc) · `protectRecord` | Passes the peer vector to the header builder. Receive width is fixed separately. | Compare two peer lengths through negotiation, serialization and record delivery. |
| [rfc9146-receive](../standard/rfc/rfc9146/catalog.md#rfc9146-receive) | Located | [Dtls12Record.cc](../../../../src/miot/transportlayer/dtls/Dtls12Record.cc) · `localCid.empty` | Checks the negotiated receive direction separately from index lookup. | Compare ordinary protected records with and without a receive identifier on the same tuple. |
| [rfc9146-path](../standard/rfc/rfc9146/catalog.md#rfc9146-path) | Scoped | [DtlsPaths.cc](../../../../src/miot/transportlayer/dtls/DtlsPaths.cc) · `considerPath` | Fresh records can nominate a candidate for heartbeat validation. Record protection is simulated. | Observe the outbound tuple before and after path confirmation and after a delayed old-path record. |

<a name="rfc9176"></a>
## RFC 9176

| Statement | Assessment | Source | Observation | Next check |
| --- | --- | --- | --- | --- |
| [rfc9176-create](../standard/rfc/rfc9176/catalog.md#rfc9176-create) | Located | [CoapResourceDirectory.cc](../../../../src/miot/applications/coap/CoapResourceDirectory.cc) · `COAP_OPT_LOCATION_PATH` | Returns two location segments and reuses the identifier for the same owner, endpoint and sector. | Repeat the same name in a second sector and check that each location is independent. |
| [rfc9176-attributes](../standard/rfc/rfc9176/catalog.md#rfc9176-attributes) | Scoped | [CoapResourceDirectory.cc](../../../../src/miot/applications/coap/CoapResourceDirectory.cc) · `entry.attributes` | Stores repeated values per endpoint and replaces each updated key. The parser limits accepted names, values and aggregate size. | Compare a second registered extension with endpoint types and check escaping outside the supported character set. |
| [rfc9176-lifetime](../standard/rfc/rfc9176/catalog.md#rfc9176-lifetime) | Located | [CoapResourceDirectory.cc](../../../../src/miot/applications/coap/CoapResourceDirectory.cc) · `hasLifetime` | Initializes the default and updates a saved lifetime only when supplied. | Renew after a short explicit lifetime without repeating it and inspect the new deadline. |
| [rfc9176-renew](../standard/rfc/rfc9176/catalog.md#rfc9176-renew) | Located | [CoapResourceDirectory.cc](../../../../src/miot/applications/coap/CoapResourceDirectory.cc) · `COAP_CODE_CHANGED` | Recomputes expiry from the time of the request. | Query after the original deadline and again at the renewed deadline. |
| [rfc9176-base](../standard/rfc/rfc9176/catalog.md#rfc9176-base) | Located | [CoapResourceDirectory.cc](../../../../src/miot/applications/coap/CoapResourceDirectory.cc) · `entry.base + link.target` | Keeps the submitted targets and resolves root-relative paths against the current base during lookup. | Extend the single-owner example to a second registration and compare link anchors separately. |
| [rfc9176-expire](../standard/rfc/rfc9176/catalog.md#rfc9176-expire) | Located | [CoapResourceDirectory.cc](../../../../src/miot/applications/coap/CoapResourceDirectory.cc) · `expires <= simTime()` | Erases expired entries before serving unicast requests. | Look up just before and at expiry with a second live endpoint. |
| [rfc9176-retain](../standard/rfc/rfc9176/catalog.md#rfc9176-retain) | Choice | [CoapResourceDirectory.cc](../../../../src/miot/applications/coap/CoapResourceDirectory.cc) · `registrations.erase` | Removes the entry on the first request at or after expiry with no refresh grace period. | Send a late refresh before any lookup and distinguish removal from hidden discovery. |
| [rfc9176-delete](../standard/rfc/rfc9176/catalog.md#rfc9176-delete) | Located | [CoapResourceDirectory.cc](../../../../src/miot/applications/coap/CoapResourceDirectory.cc) · `COAP_CODE_DELETED` | Checks the owner and erases the selected entry. | Repeat with a new message identifier and query the other sector. |
| [rfc9176-filter](../standard/rfc/rfc9176/catalog.md#rfc9176-filter) | Scoped | [CoapResourceDirectory.cc](../../../../src/miot/applications/coap/CoapResourceDirectory.cc) · `matchesTerm` | Combines base and endpoint attribute filters with selected resource fields. Endpoint results stop at the first qualifying link. | Separate two attributes across different links and compare endpoint and resource lookups. |

<a name="rfc9293"></a>
## RFC 9293

| Statement | Assessment | Source | Observation | Next check |
| --- | --- | --- | --- | --- |
| [rfc9293-stream](../standard/rfc/rfc9293/catalog.md#rfc9293-stream) | Scoped | [MqttBroker.cc](../../../../src/miot/applications/mqtt/MqttBroker.cc) · `connections.at(socket->getSocketId())` | The MQTT broker appends received chunks to the indicated TCP socket’s read buffer and selects protocol state by socket ID. INET provides ordered delivery. | Interleave chunks from two accepted connections with different MQTT payloads. Complete the second connection’s frame first and verify MQTT delivers each payload exactly once on its own connection. |
| [rfc9293-split](../standard/rfc/rfc9293/catalog.md#rfc9293-split) | Located | [MqttConnection.cc](../../../../src/miot/applications/mqtt/MqttConnection.cc) · `queue.getLength() < B(length)` | The shared MQTT extractor waits for a complete Remaining Length field and frame before decoding and consuming bytes. | Deliver a valid MQTT packet in chunks ending within Remaining Length and then within the body. Require no completed decode after either prefix and one intact decoded packet after the final bytes. |
| [rfc9293-coalescing](../standard/rfc/rfc9293/catalog.md#rfc9293-coalescing) | Located | [MqttClient.cc](../../../../src/miot/applications/mqtt/MqttClient.cc) · `while (auto packet = MqttConnection::extract` | The MQTT client loops over complete frames in one callback, retaining any incomplete suffix in its TCP read buffer. The broker uses the same extractor. | Deliver two distinguishable valid frames plus the prefix of a third in one TCP indication. Compare frame order and content with separate indications, then complete the third in a later callback. |

<a name="rfc9325"></a>
## RFC 9325

| Statement | Assessment | Source | Observation | Next check |
| --- | --- | --- | --- | --- |
| [rfc9325-exclude-1-0](../standard/rfc/rfc9325/catalog.md#rfc9325-exclude-1-0) | Located | [Dtls.cc](../../../../src/miot/transportlayer/dtls/Dtls.cc) · `DTLS versions must contain distinct supported values` | The configured set accepts 1.2 and 1.3 only. The 1.2 receiver's 0xfeff record-header exception for HelloVerifyRequest does not select 1.0. | Compare a peer limited to 1.0 with a 1.2 peer sending a HelloVerifyRequest with the legacy record version. Inspect the negotiated association version or absence of an association. |
| [rfc9325-support-1-2](../standard/rfc/rfc9325/catalog.md#rfc9325-support-1-2) | Choice | [Dtls.ned](../../../../src/miot/transportlayer/dtls/Dtls.ned) · `string versions = default("1.3")` | Version 1.2 is available through the versions setting and is disabled by default. | Connect a 1.2-only peer first to the default configuration and then with 1.2 enabled. Observe application-data readiness and the negotiated version. |
| [rfc9325-prefer-1-3](../standard/rfc/rfc9325/catalog.md#rfc9325-prefer-1-3) | Located | [Dtls12Negotiation.cc](../../../../src/miot/transportlayer/dtls/Dtls12Negotiation.cc) · `allowDtls13 && contains(offer.versions` | The server leaves negotiation to the 1.3 path when 1.3 is enabled and offered. | Compare a dual-version client with a 1.2-only client against the same dual-version server and inspect the ServerHello and resulting association version. |

<a name="rfc9846"></a>
## RFC 9846

| Statement | Assessment | Source | Observation | Next check |
| --- | --- | --- | --- | --- |
| [rfc9846-versions](../standard/rfc/rfc9846/catalog.md#rfc9846-versions) | Outside | [DtlsAssociation.cc](../../../../src/miot/transportlayer/dtls/DtlsAssociation.cc) · `DTLS_13` | MIoT selects datagram protocol versions here. Stream TLS version numbers do not apply directly. | Keep DTLS version selection under RFC 9147. |
| [rfc9846-share](../standard/rfc/rfc9846/catalog.md#rfc9846-share) | Scoped | [DtlsAssociation.cc](../../../../src/miot/transportlayer/dtls/DtlsAssociation.cc) · `clientShare` | Client share bytes are simulated and may be retained on a retry within the handshake. | Distinguish a retry from a new association and inspect the server separately. No randomness assurance follows. |
| [rfc9846-binder](../standard/rfc/rfc9846/catalog.md#rfc9846-binder) | Outside | [DtlsAssociation.cc](../../../../src/miot/transportlayer/dtls/DtlsAssociation.cc) · `binderBytes` | The binder is a length-sized placeholder. No transcript calculation is represented here. | Limit observations to framing and length. |
| [rfc9846-hello](../standard/rfc/rfc9846/catalog.md#rfc9846-hello) | Scoped | [DtlsAssociation.cc](../../../../src/miot/transportlayer/dtls/DtlsAssociation.cc) · `appendExtension` | Builds a DTLS offer from selected extensions. The builder alone cannot establish decoder limits. | Check the adapted DTLS structure and distinguish bounds from required extension contents. |
| [rfc9846-update](../standard/rfc/rfc9846/catalog.md#rfc9846-update) | Located | [DtlsAssociation.cc](../../../../src/miot/transportlayer/dtls/DtlsAssociation.cc) · `awaitingPeerUpdate` | A pending request blocks a new request separately from the active flight guard. | Acknowledge the flight without a peer update, then compare admission before and after that update. Count new messages separately from retransmissions. |
| [rfc9846-limit](../standard/rfc/rfc9846/catalog.md#rfc9846-limit) | Scoped | [DtlsAssociation.cc](../../../../src/miot/transportlayer/dtls/DtlsAssociation.cc) · `allocateApplicationRecord` | Application record allocation checks a suite limit. DTLS has additional accounting under RFC 9147 §4.5.3. | Trace all record types sharing an epoch and check early data separately from automatic application rekeying. |
| [rfc9846-request](../standard/rfc/rfc9846/catalog.md#rfc9846-request) | Scoped | [DtlsAuthentication.cc](../../../../src/miot/transportlayer/dtls/DtlsAuthentication.cc) · `checkCertificateRequest` | The semantic loop can see zero entries if the decoder accepts the structure. | Separate structural decoding of an empty vector from extension validation. |
| [rfc9846-signature](../standard/rfc/rfc9846/catalog.md#rfc9846-signature) | Located | [DtlsAuthentication.cc](../../../../src/miot/transportlayer/dtls/DtlsAuthentication.cc) · `checkCertificateRequest` | The client returns missing_extension (109) if type 13 was absent after parsing. | Compare empty, unrelated and compatible signature extensions. |
| [rfc9846-ticket](../standard/rfc/rfc9846/catalog.md#rfc9846-ticket) | Scoped | [DtlsSession.cc](../../../../src/miot/transportlayer/dtls/DtlsSession.cc) · `resumptionEnabled` | Storage is conditional. Extension parsing precedes the storage gate. Disabling storage may differ from lacking support. | Trace valid ticket handling with resumption disabled, separating DTLS acknowledgment from cache insertion and alerts. |
| [rfc9846-vector](../standard/rfc/rfc9846/catalog.md#rfc9846-vector) | Scoped | [DtlsSession.cc](../../../../src/miot/transportlayer/dtls/DtlsSession.cc) · `getExtensionsArraySize` | The receiver checks nested lengths after reassembly. | Separate the vector limit from local reassembly capacity and the size of the enclosing message. |
| [rfc9846-close](../standard/rfc/rfc9846/catalog.md#rfc9846-close) | Located | [Dtls.cc](../../../../src/miot/transportlayer/dtls/Dtls.cc) · `setLevel(1)` | The close path sets level 1. | Decode the level and description on ordinary closure separately from a fatal alert. |
| [rfc9846-cancel](../standard/rfc/rfc9846/catalog.md#rfc9846-cancel) | Scoped | [Dtls.cc](../../../../src/miot/transportlayer/dtls/Dtls.cc) · `close_notify` | The close path exists. A local user_canceled sender remains unidentified. | Establish whether the profile can originate cancellation before requiring the sequence. |
| [rfc9846-read](../standard/rfc/rfc9846/catalog.md#rfc9846-read) | Located | [Dtls.cc](../../../../src/miot/transportlayer/dtls/Dtls.cc) · `getDescription() != 90` | The receiver distinguishes description 90 from fatal errors. | Observe receive state between cancellation and closure. |
| [rfc9846-generic](../standard/rfc/rfc9846/catalog.md#rfc9846-generic) | Choice | [Dtls.cc](../../../../src/miot/transportlayer/dtls/Dtls.cc) · `failAssociation` | Failure paths use specific descriptions. A dedicated generic sender is optional. | Check peer handling of 117 separately from the choice of local error. |
