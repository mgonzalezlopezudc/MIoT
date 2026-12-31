# Protocol experiments and evidence

Use this table to choose what an experiment can establish. The checks
measure behavior in MIoT with OMNeT++ 6.5.0 and INET 4.8.0. The references
identify the mechanism being studied. They do not imply that every
requirement in a clause has been verified. In particular, the
[Thread edition review](../plans/thread-review.md) records why the target
Thread 1.4.1 clauses remain unverified.

## Thread and applications

| Phase and implementation | Observable behavior | Boundary of the evidence |
| --- | --- | --- |
| TH6 · ThreadDiscovery, ThreadRouter and ThreadAddressService | In [AutoRole](../../../examples/thread/#change-an-attached-childs-role) two sustained changes in the number of heard routers cause promotion and demotion. Both packet modes finish attached. RoleOccupied and RoleDetached record zero changes. RoleHasChild records one. In DynamicRouterIdRace only node 0 takes ID 3. In DynamicRouterIdReuse node 3 takes it after node 0 releases it. | The two-second threshold is local. DynamicRouterId chooses from three IDs using simulated domain state. Leader allocation exchanges and child transfer remain open. |
| TH7 · ThreadRouter | Formation compares Leader advertisements, LostLeader removes them, and routers 1 and 2 form a new partition. | Only a short line with provisioned routers and a local timeout is covered. Arbitrary splits and stale multi-hop Leader data need separate checks. |
| TH8 · ThreadAttachment and ThreadDiscovery | PendingDataset changes the active dataset at the parent and attaching child. StaleParent reverses timestamp ordering. | The [dataset guide](../../../examples/thread/#stage-a-dataset-for-an-attaching-child) identifies the older Thread edition used for TLV structure. The transfer omits keys, channel changes, persistent storage and router-wide synchronization. |
| TH9 · ThreadCommissioning | ProvisionedAttach accepts one grant and attaches. UnknownJoiner receives none. | The scenario models an admission decision using a private unsigned exchange. MeshCoP, authentication and credential delivery remain open. |
| TH10 · ThreadBorder | BorderUdp returns two echoes from an attached light to Ethernet. | The IPv6 routes are provisioned in border.xml. No automatic infrastructure route or prefix management is tested. |
| TH11 · ThreadService | ServiceDiscovery performs an unsigned update and unicast browse. BorderMdns advertises an endpoint via a PTR response with SRV, TXT and AAAA records. Expired and absent registrations yield zero discoveries. | [RFC 2136 §2](https://www.rfc-editor.org/rfc/rfc2136.html#section-2), [RFC 6763 §§4–6](https://www.rfc-editor.org/rfc/rfc6763.html#section-4) and [RFC 6762 §§5–6, 18](https://www.rfc-editor.org/rfc/rfc6762.html#section-5) guide the formats. No authenticated SRP, conflict handling or external DNS peer was exercised. |
| TH12 · ThreadResolver and indirect delivery | RoutedSleepyLight records two completions. RoutedReparent records three, one retry and one light command. SleepyExpiryBefore, SleepyExpiryBoundary and SleepyExpiryAfter compare poll timing. | The [paired continuity runs](../../../examples/matter/continuity.md) distinguish a stale locator, exhausted retries, duplicate command handling and service expiry. Parent loss is scheduled. |
| TH13 · MatterEndpoint | [BorderMatter](../../../examples/thread/#discover-a-thread-light-from-ethernet) discovers the child before sending. With an expired registration the light stays off. Suppressing a reply produces one duplicate and a single state change. In TwoControllers, two toggles leave the light off at version 2. The first controller’s retry is recognized as a duplicate. | Sessions are preconfigured. Security and arbitrary Matter clusters remain outside the experiment. |

## Other protocols

| Reference and mechanism | Implementation and runnable evidence | Open verification |
| --- | --- | --- |
| [RFC 6550 §§5, 8.4, 9.10, 12](https://www.rfc-editor.org/rfc/rfc6550.html#section-12) · instances, routing graph selection and multicast destinations | [Rpl and LowpanIpv6](../../../examples/rpl/#two-roots-on-one-channel). RootCrash delivers 35 packets to the surviving root. ConcurrentDownward delivers 36 at each target. MulticastTree sends and receives 36. In the [paired failover study](../../../examples/rpl/#how-long-does-the-replacement-root-wait-for-data), reducing the parent lifetime by two seconds yields eight more receipts per seed. | RankedRootFailover selects a fresh rank-256 advertisement ahead of a rank-512 alternative. Downward ownership is explicit and the tree uses a single configured group. Test competing descendants and overlapping routes. |
| [Bluetooth Core 5.4](https://www.bluetooth.com/specifications/specs/core-specification-5-4/) Vol 3 Part A §§4.22–4.28 · L2CAP signaling | CreditMultiple opens and closes two LE channels. BleEnhancedCredit admits five grouped channels or a subset of two, rejects a multi-channel MPS reduction and preserves payloads with a one-fragment queue. EnhancedTimeout exercises unanswered setup. After a pending response, the scanner records five opens with a 1.5 s decision delay and none with a 61 s delay. | Check exact timer boundaries, asymmetric MTUs, malformed signaling, credit exhaustion and concurrent reconfiguration. |
| [RFC 7668 §§3.2.2–3.2.4](https://www.rfc-editor.org/rfc/rfc7668.html#section-3.2.2) and [RFC 6282 §§3–4](https://www.rfc-editor.org/rfc/rfc6282.html#section-3) · address formation and compression | BleNetworkAdapter reuses LowpanNhcCodec. InetIpv6 completes duplicate-address detection and receives five ping replies. Each adapter decodes nine packets without rejection. | The peer addresses are configured. Check Bluetooth-specific Neighbor Discovery and registration, context changes and an independent IPSP peer. |
| Mesh Protocol 1.1 §3.5.2.2 · segmented access header | [BleMeshFlood](../../../examples/ble/) segments 32 bytes into three pieces on channel 37. Omitting the middle piece leads to one retry and an intact delivery. With no retries the partial message expires. With the first Friend response suppressed, the poll bits are 0, 0, 1 and the receiver records one delivery. | The retry timer, acknowledgment scheduling and plaintext bearer are simulation choices. MeshFriendPoll and MeshProvision are simplified queueing and admission experiments. Key establishment, authenticated transport and full Friend procedures remain open. |
| [RFC 7252 §§5.6–5.7](https://www.rfc-editor.org/rfc/rfc7252.html#section-5.6), [RFC 7959 §§2.4–2.5](https://www.rfc-editor.org/rfc/rfc7959.html#section-2.4) and [RFC 7641 §3.4](https://www.rfc-editor.org/rfc/rfc7641.html#section-3.4) · cache, blocks and notification order | [CoapProxy](../../../examples/coap/#proxy-group-and-directory-profiles). ProxyDownload and ProxyUpload complete once each. ProxyObserve records two notifications. Revalidate renews a stale representation. | ConcurrentProxyUploads separates two sockets with matching client Request-Tags. Check delayed cancellation, changed block sizes and an external proxy. |
| [RFC 7390 §§2.4–2.5](https://www.rfc-editor.org/rfc/rfc7390.html#section-2.4) and [RFC 9176 §§5–6](https://www.rfc-editor.org/rfc/rfc9176.html#section-6) · group exchange and directory lookup | CoapGroup sends one NON PUT and receives two Changed responses. CoapResourceDirectory resolves root-relative links and applies filters before slicing a page. | The directory implements a subset of link syntax and source-based ownership. Group security, alternate representations and authenticated registrations remain open. |
| IEEE Std 802.11-2024 §§9.4.2.5, 9.4.2.190, 10.23.5, 10.46.1 and Clause 23 · TIM, restricted access, wake scheduling and S1G timing | [ScheduledMac and AccessRadio](../../../examples/access/#follow-a-udp-report-through-an-inet-radio). S1gRetry delivers six reports after one lost ACK. S1gRenegotiate changes four requested intervals to three and receives six indications. | S1gRawGroup carries one three-octet RAW Group in a private beacon. Period and beacon offset selection are local policies. Private control packets, scalar APSK reception and rotating slots do not establish native S1G interoperability. |
| 3GPP Release 14, [TS 36.321 V14.5.0 §§5.1 and 5.4.2](https://www.etsi.org/deliver/etsi_ts/136300_136399/136321/14.05.00_60/ts_136321v140500p.pdf), [TS 36.331 V14.5.0 §5.3.3](https://www.etsi.org/deliver/etsi_ts/136300_136399/136331/14.05.00_60/ts_136331v140500p.pdf) and [TS 36.211 V14.5.0 §10.1.6](https://www.etsi.org/deliver/etsi_ts/136200_136299/136211/14.05.00_60/ts_136211v140500p.pdf) · access, grants and connection establishment | NbHarq records seven grants for six delivered packets. With 14 ms NB-IoT and 2 ms LTE-M grants the respective receivers get six reports each. Shortening either grant by 1 ms reduces the count to zero. NbPaging and LtePaging each deliver one paged downlink. NbPsmSilent has no second uplink and no downlink reception. MovingLte delivers six packets to one wired sink through two cells. MovingNoTransfer uses one cell. | The resource rate, retry abstraction and geometric trigger are local assumptions. No physical resource grid, HARQ combining, calibrated channel, standardized RRC messages, core network or validated handover procedure is claimed. |

The local Simu5G and Simu5G-ext trees contain LTE HARQ code under
`src/simu5g/stack/mac/buffer/harq`. Inspection did not identify ready-made
NPRACH or MPDCCH models in those trees. These examples therefore use
stock INET and a separate scheduler. No comparative Simu5G run was performed.

## Reproduce the checks

After a release build, run these commands from the MIoT root.

```bash
source setenv
python3 tests/check-packet-profiles.py --mode release
python3 tests/check-field-delivery.py --mode release
python3 tests/check-credit-and-paging.py --mode release
python3 tests/check-protocol-recovery.py --mode release
python3 tests/check-uplink-grants.py --mode release
python3 tests/check-access.py --mode release
python3 tests/check-thread-services.py --mode release
python3 tests/check-thread-routing.py --mode release
python3 tests/check-protocols.py --mode release
make check-python
bash showcases/field/capture.sh
```

The first five checks cover 58 runs in total, with 6, 19, 8, 21 and 4 runs respectively.
Each can select the debug binary with `--mode debug`. The full `make check-iot` target includes all five checks. Their
[claims](../../../tests/quality/claims.csv) and [independent reviews](../../../tests/quality/reviews.csv)
concern fixed regressions. The [standards register](../../../tests/STANDARDS.md) retains partial coverage for the enhanced credit timer, RAW Group and DODAG selection. For Request-Tag, the proxy capture provides a direct example of appending one distinct tag per UDP endpoint.
A passing scalar comparison cannot establish the exact bytes or timing of
an unobserved packet.

TShark 4.6.4 decoded the client-interface captures. In ProxyDownload the
four Content responses carried Block2 numbers 0 through 3 with the more
bit set on the first three. ProxyUpload sent blocks 0, 1 and 2, receiving
Continue, Continue and Changed. The forward-proxy examples produced the
same block sequences. Both Observe captures include serials 1002 and 3002.
The two group members each returned Changed to PUT and POST and Deleted
to DELETE. The DirectoryPage response contained
`<coap://sensor.example/inside>;rt=temp` and DirectoryEndpoints contained
`</rd/1>;ep="sensor"`. Use `tshark -r - -Y 'coap.code==69' -x < file.pcap`
to inspect the actual payload. This is a second decoder for the captured
bytes. Both communicating endpoints are MIoT models.

The optional [peer replay](../../../tests/check-coap-peer.py) sends the six
captured Block1 PUTs to libcoap 4.3.5. In debug and release captures the
block numbers were 0, 0, 1, 1, 2, 2. Four Continue acknowledgments preceded
Created and Changed. Independent reads returned both expected bodies byte
for byte. The replay checks what a separate origin can reconstruct from
the captured requests. It does not feed its replies back into MIoT.
The [aiocoap replay](../../../examples/coap/roundtrip.md) also passes
six real replies through the MIoT decoder outside the simulated client.
See the [CoAP guide](../../../examples/coap/) for prerequisites and commands.
