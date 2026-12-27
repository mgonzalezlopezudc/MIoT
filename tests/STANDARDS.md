# Standards examples and outstanding work

**207 of 507 catalog entries have a directly reviewed example.** One entry can cover several behaviors. An example checks a specific input or decision. It does not establish implementation completeness or a passing simulation.

The [requirement register](quality/requirements.csv) gives every locator, related claim and scope decision. The [claim register](quality/claims.csv) records observations and limits. See [qualification reports](reports/README.md) for run results.

## Where to add tests

- **Implemented** identifies an owner or check in the linked model records without a direct black-box example in this catalog. Inspect that candidate first.
- **Partial** means the available profile or evidence covers only part of the topic. Confirm the relevant branch before designing a fixture.
- **Unsupported** identifies a missing capability in the selected binding.
- **Outside** applies when the profile excludes the required role or transport.
- **Unverified** means the available records do not establish which part of this condition applies.

Related claims are leads only. The MQTT 5, Bluetooth LE and LoRaWAN lists are selected topics from [review 29](reports/black-box/29/README.md), not whole specifications.

| Catalog | Example | Implemented | Partial | Unsupported | Outside | Unverified | Total |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| [ble54](#ble54) | 2 | 0 | 2 | 0 | 0 | 0 | 4 |
| [ieee802154](#ieee802154) | 35 | 61 | 0 | 1 | 0 | 0 | 97 |
| [lorawan104](#lorawan104) | 2 | 0 | 3 | 0 | 0 | 0 | 5 |
| [mqtt-sn-v1.2](#mqtt-sn-v12) | 21 | 0 | 0 | 0 | 0 | 0 | 21 |
| [mqtt311](#mqtt311) | 28 | 107 | 0 | 0 | 4 | 0 | 139 |
| [mqtt5](#mqtt5) | 1 | 0 | 3 | 0 | 0 | 0 | 4 |
| [rfc4944](#rfc4944) | 13 | 0 | 4 | 0 | 0 | 3 | 20 |
| [rfc5246](#rfc5246) | 1 | 0 | 0 | 0 | 0 | 0 | 1 |
| [rfc6282](#rfc6282) | 18 | 0 | 1 | 3 | 0 | 4 | 26 |
| [rfc6347](#rfc6347) | 1 | 0 | 0 | 0 | 0 | 0 | 1 |
| [rfc6520](#rfc6520) | 1 | 0 | 0 | 0 | 0 | 0 | 1 |
| [rfc6690](#rfc6690) | 0 | 3 | 0 | 0 | 0 | 0 | 3 |
| [rfc6775](#rfc6775) | 8 | 0 | 3 | 0 | 0 | 11 | 22 |
| [rfc7252](#rfc7252) | 21 | 5 | 0 | 0 | 0 | 0 | 26 |
| [rfc7641](#rfc7641) | 4 | 3 | 0 | 0 | 0 | 0 | 7 |
| [rfc7959](#rfc7959) | 5 | 2 | 0 | 0 | 0 | 0 | 7 |
| [rfc8025](#rfc8025) | 4 | 0 | 0 | 0 | 0 | 3 | 7 |
| [rfc8066](#rfc8066) | 4 | 0 | 0 | 0 | 0 | 3 | 7 |
| [rfc8200](#rfc8200) | 5 | 0 | 0 | 0 | 0 | 27 | 32 |
| [rfc8446](#rfc8446) | 11 | 0 | 0 | 0 | 0 | 0 | 11 |
| [rfc8505](#rfc8505) | 2 | 0 | 5 | 0 | 0 | 12 | 19 |
| [rfc8899](#rfc8899) | 2 | 0 | 0 | 0 | 0 | 0 | 2 |
| [rfc8930](#rfc8930) | 0 | 0 | 4 | 0 | 0 | 5 | 9 |
| [rfc8931](#rfc8931) | 1 | 0 | 5 | 0 | 0 | 12 | 18 |
| [rfc9147](#rfc9147) | 16 | 0 | 0 | 0 | 0 | 0 | 16 |
| [rfc9175](#rfc9175) | 1 | 1 | 0 | 0 | 0 | 0 | 2 |
| All | 207 | 182 | 30 | 4 | 4 | 80 | 507 |

## Change since each review

The running total uses the last available row for each requirement through that review. New catalogs change the denominator.

| Through review | Direct | Entries |
| --- | ---: | ---: |
| [03](reports/black-box/03/requirements.csv) | 131 | 481 |
| [05](reports/black-box/05/requirements.csv) | 150 | 481 |
| [07](reports/black-box/07/requirements.csv) | 165 | 481 |
| [08](reports/black-box/08/requirements.csv) | 169 | 481 |
| [09](reports/black-box/09/requirements.csv) | 169 | 481 |
| [10](reports/black-box/10/requirements.csv) | 171 | 483 |
| [11](reports/black-box/11/requirements.csv) | 171 | 483 |
| [12](reports/black-box/12/requirements.csv) | 175 | 487 |
| [13](reports/black-box/13/requirements.csv) | 178 | 490 |
| [14](reports/black-box/14/requirements.csv) | 179 | 491 |
| [15](reports/black-box/15/requirements.csv) | 181 | 494 |
| [16](reports/black-box/16/requirements.csv) | 182 | 494 |
| [17](reports/black-box/17/requirements.csv) | 183 | 494 |
| [18](reports/black-box/18/requirements.csv) | 186 | 494 |
| [19](reports/black-box/19/requirements.csv) | 187 | 494 |
| [20](reports/black-box/20/requirements.csv) | 189 | 494 |
| Current | 207 | 507 |

**Gained since the last snapshot** — BLE54-CHANNELS, BLE54-CSA1, IEEE802154-WIRE-12, LORA104-FOPTS, LORA104-PORT, MQTT-1.5.3-3, MQTT-3.3.2-1, MQTT5-VBI, MQTTSN12-RECOMMENDATIONS, MQTTSN12-WIRE, RFC6282-MCAST-1, RFC7252-NON-1, RFC7252-PIGGY-1, RFC8200-HDR-1, RFC8200-HDR-2, RFC8200-HDR-3, RFC8446-MISPLACED, RFC8446-PROTECTION.

**Lost since the last snapshot** — none.

## Evidence by requirement

Each link opens the test. Search its claim ID in the register for the exact check. A gap names the source for its classification.

### ble54

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| BLE54-ADV | Vol 6 Part B 2.1 | LE 1M advertising packet format and Access Address | **partial** — Related regressions exercise the feature. The cited edition still needs a direct check for this topic. |
| BLE54-CHANNELS | Vol 6 Part B Table 1.3 | Map physical indices to channel centers | [ble-map](../tests/unit/BleChannelMap.test) |
| BLE54-CSA1 | Vol 6 Part B 4.5.8.2 | Channel Selection Algorithm #1 with remapping | [ble-map](../tests/unit/BleChannelMap.test) |
| BLE54-CSA2 | Vol 6 Part B 4.5.8.3 | Event channel calculation for Channel Selection Algorithm #2 | **partial** — Related regressions exercise the feature. The cited edition still needs a direct check for this topic. |

### ieee802154

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| IEEE802154-ACCESS-1 | 6.3.2.1 | Initialize attempt-local backoff state | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-ACCESS-2 | 6.6.1 | Nonperiodic-beacon transmission follows successful unslotted access | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-ACCESS-3 | 6.3.1 | Interframe spacing depends on the preceding MPDU length | [radio-105](../tests/unit/Ieee802154ExchangeTiming_1.test) |
| IEEE802154-ACK-1 | 6.6.3.1 | Broadcast and group-addressed frames do not request ACK | [radio-007](../tests/protocol/ieee802154/Ieee802154Broadcast.test) |
| IEEE802154-ACK-2 | 6.6.3.2 | AR-clear frames receive no ACK | [radio-048](../tests/protocol/ieee802154/Ieee802154UnslottedAccess.test) |
| IEEE802154-ACK-3 | 6.6.3.3 | Outside-CAP ACK start is measured from the received last symbol | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-ACK-4 | 6.6.3.4 | Direct retransmissions retain the DSN | [lowpan-092](../tests/module/LowpanNativeRetry.test), [lowpan-094](../tests/module/LowpanNativeRetryExhaustion.test), [radio-010](../tests/protocol/ieee802154/Ieee802154DataAck.test), [radio-018](../tests/protocol/ieee802154/Ieee802154GtsData.test), [radio-025](../tests/protocol/ieee802154/Ieee802154PanConflict.test), [radio-031](../tests/protocol/ieee802154/Ieee802154SequenceWrap.test), [radio-043](../tests/protocol/ieee802154/Ieee802154SlottedRetry.test), [radio-147](../tests/validation/ieee802154/check_slotted_capture.py) |
| IEEE802154-ACK-5 | 6.6.3.4 | Failed indirect transmission waits for a new poll | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-ADDRESS-1 | 7.1 | Device extended identity uses EUI-64 | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-ADDRESS-2 | 4.5.1 | Address octets are transmitted from rightmost to leftmost | [radio-048](../tests/protocol/ieee802154/Ieee802154UnslottedAccess.test), [radio-legacy-pan](../tests/unit/Ieee802154FrameWire_1.test) |
| IEEE802154-GTS-1 | 10.25.1, 10.25.2, 10.25.3 | Allocation is coordinator-owned and advertised in beacons | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-GTS-2 | 10.25.4 | GTS DATA and ACK/IFS fit in the matching reserved interval | [radio-018](../tests/protocol/ieee802154/Ieee802154GtsData.test) |
| IEEE802154-GTS-3 | 10.25.5, 10.25.6, figure 10-167 | Removal, relocation and descriptor persistence follow the initiating party | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-GTS-4 | 10.25.7, table 10-121 | Inactivity expiry uses the BO-dependent bound and observable evidence | [radio-020](../tests/protocol/ieee802154/Ieee802154GtsExpiry.test) |
| IEEE802154-GTS-5 | table 8-31 | An entire CAP/GTS cannot fit the requested transaction reports FRAME_TOO_LONG | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-PHY-1 | 11.2.8 | CCA Mode 1 detects energy above its threshold | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-PHY-10 | 11.2.3 | RX-to-TX turnaround is bounded | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-PHY-11 | 11.2.6 | ED zero identifies sufficiently low power | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-PHY-12 | 11.2.6 | ED spans at least 40 dB with linear decibel mapping | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-PHY-13 | 11.2.7 | LQI is measured for every received packet | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-PHY-14 | 11.1.3.3 | 2450 MHz channels use the specified center frequencies | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-PHY-15 | 11.1.3.1 | Supported PHY channels include those allowed in the operating region | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-PHY-2 | 11.2.8 | A CCA request during PPDU reception reports busy | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-PHY-3 | 11.2.8 | CCA observes for phyCcaDuration | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-PHY-4 | 11.2.6 | ED averages over the selected measurement interval | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-PHY-5 | 11.2.7 | LQI uses at least eight values | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-PHY-6 | 13.1.2.2 | O-QPSK preamble is eight zero symbols | [phy-airtime](../tests/module/Ieee802154ExternalPhy_1.test) |
| IEEE802154-PHY-7 | 13.1.3.2 | PHR length counts the complete PSDU | [phy-airtime](../tests/module/Ieee802154ExternalPhy_1.test) |
| IEEE802154-PHY-8 | 13.2.2 | 2450 MHz O-QPSK operates at 250 kbit/s | [phy-airtime](../tests/module/Ieee802154ExternalPhy_1.test) |
| IEEE802154-PHY-9 | 11.2.2 | TX-to-RX readiness is bounded by turnaround | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-PIB-1 | 8.4.3.1 | Dagger-marked MAC attributes are read-only to the upper layer | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-PIB-2 | table 8-9 | Unknown PIB reads return unsupported attribute | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-PIB-3 | table 8-12 | Reset can preserve or restore MAC PIB values | [radio-112](../tests/unit/Ieee802154MacPib_1.test) |
| IEEE802154-PIB-4 | 12.3.1 | PHY PIB read-only markers restrict upper writes | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-PIB-5 | table 8-11 | Read-only writes report READ_ONLY | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-PIB-6 | table 8-11 | Unknown writes report UNSUPPORTED_ATTRIBUTE | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-PIB-7 | table 8-11 | Out-of-range writes report INVALID_PARAMETER | [radio-112](../tests/unit/Ieee802154MacPib_1.test) |
| IEEE802154-PIB-8 | table 8-11 | Invalid hierarchical indices have a distinct status | **unsupported** — The [PIB binding](../doc/project/evidence/model/ieee802154/statement-results.md) has whole-value operations only. |
| IEEE802154-PIB-9 | table 8-13 | Reset success is reported on completion | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-RECEIVE-1 | 6.6.2 | An incorrect FCS causes discard | [lowpan-filter](../tests/module/LowpanNativeReceive.test) |
| IEEE802154-RECEIVE-10 | 6.6.2 | PAN coordinators accept matching source-only data | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-RECEIVE-11 | 6.6.2 | An omitted source PAN can be inferred from destination PAN | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-RECEIVE-12 | 6.6.2 | Idle receiver control is restored after a transceiver task | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-RECEIVE-13 | 10.23.1 | Promiscuous entry enables reception | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-RECEIVE-14 | 10.23.1 | Promiscuous indications contain MAC header plus payload | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-RECEIVE-15 | 10.23.1 | Promiscuous exit restores the idle receiver policy | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-RECEIVE-16 | table 10-114 | Promiscuous mode accepts received frames for monitor delivery | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-RECEIVE-2 | 6.6.2 | A present destination PAN must match or be broadcast | [lowpan-filter](../tests/module/LowpanNativeReceive.test) |
| IEEE802154-RECEIVE-3 | 6.6.2 | Valid legacy unicast AR frames require immediate ACK | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-RECEIVE-4 | 6.6.2 | Data delivery requires successful incoming security processing | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-RECEIVE-5 | 6.6.2 | Reserved frame types fail filtering | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-RECEIVE-6 | 6.6.2 | Reserved frame versions fail filtering | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-RECEIVE-7 | 6.6.2 | Short destination acceptance includes local and broadcast addresses | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-RECEIVE-8 | 6.6.2 | Extended destination acceptance includes enabled group addresses | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-RECEIVE-9 | 6.6.2 | Implicit broadcast is an explicit receive predicate | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-SCAN-1 | 6.4.1.1 | All devices support passive scan | [radio-041](../tests/protocol/ieee802154/Ieee802154SlottedManagementBoundary.test) |
| IEEE802154-SCAN-2 | 6.4.1.1 | Scan visits channels in ascending order | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-SECURITY-1 | 9.2.2 | Security level zero returns the outgoing frame unchanged | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-SECURITY-2 | 9.2.2 | A nonzero outgoing security request fails when security is disabled | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-SECURITY-3 | 9.2.4 | Incoming secured version zero reports unsupported legacy security | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-SECURITY-4 | 9.2.4 | Incoming nonlegacy secured frames fail when security is disabled | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-SECURITY-5 | 9.2.5 | Unsecured input succeeds when security is disabled | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-SEQUENCE-1 | 6.6.1 | Sequence allocation is device-wide | [radio-031](../tests/protocol/ieee802154/Ieee802154SequenceWrap.test) |
| IEEE802154-SEQUENCE-2 | 6.6.1 | Sequence counters wrap at their representable maximum | [radio-031](../tests/protocol/ieee802154/Ieee802154SequenceWrap.test) |
| IEEE802154-SERVICE-1 | table 8-31 | Oversize MPDUs fail before transmission | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-SERVICE-2 | table 8-31 | Legacy data cannot omit both addresses | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-SERVICE-3 | table 8-31 | Direct retry exhaustion reports NO_ACK | [radio-010](../tests/protocol/ieee802154/Ieee802154DataAck.test), [radio-043](../tests/protocol/ieee802154/Ieee802154SlottedRetry.test) |
| IEEE802154-SERVICE-4 | table 8-31 | Direct access exhaustion reports CHANNEL_ACCESS_FAILURE | [radio-047](../tests/protocol/ieee802154/Ieee802154UnslottedAccess.test) |
| IEEE802154-SERVICE-5 | table 8-32 | Indications expose received DSN when present | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-SERVICE-6 | table 8-32 | AckSent indicates an ACK actually sent | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-SERVICE-7 | table 8-29 | O-QPSK service DataRate uses the default selector | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-SERVICE-8 | table 8-5 | Incoming security errors generate a communication-status indication | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-SERVICE-9 | 8.2.2 | Unsupported or out-of-range MLME request parameters report INVALID_PARAMETER | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-SUPERFRAME-1 | 10.2.1, 10.2.2.1 | BO and SO define the beacon interval and active duration | [radio-005](../tests/protocol/ieee802154/Ieee802154BeaconSchedule.test), [radio-042](../tests/protocol/ieee802154/Ieee802154SlottedPriority.test), [radio-044](../tests/protocol/ieee802154/Ieee802154SlottedRetry.test), [radio-115](../tests/unit/Ieee802154SuperframeTiming_1.test) |
| IEEE802154-SUPERFRAME-2 | 10.2.2.5, 10.2.2.6, table 10-1 | START updates the configuration and observes the special BO/SO cases | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-SUPERFRAME-3 | 10.2.3.2, figure 10-3 | Coordinator realignment uses an old-configuration beacon and broadcast command before activation | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-SUPERFRAME-4 | 10.2.4, 10.2.6, 10.2.7 | Beacon tracking uses the local clock and reports synchronization loss | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-SUPERFRAME-5 | 6.5.3, table 8-36, 10.2.4, 10.2.6 | Beacon timestamps use the specified common symbol boundary | [radio-003](../tests/protocol/ieee802154/Ieee802154BeaconClock.test) |
| IEEE802154-SUPERFRAME-6 | 10.11, figure 10-127 | Slotted access uses a beacon-aligned grid and two-clear-CCA contention window | [radio-033](../tests/protocol/ieee802154/Ieee802154SlottedBusy.test), [radio-034](../tests/protocol/ieee802154/Ieee802154SlottedClock.test), [radio-136](../tests/module/Ieee802154SlottedAccess_1.test) |
| IEEE802154-SUPERFRAME-7 | 10.2.2.2, 10.11 | CAP-fit deferral distinguishes remaining backoff from an exchange that cannot fit | [radio-046](../tests/protocol/ieee802154/Ieee802154SlottedTooLong.test), [slotted-draw](../tests/module/Ieee802154SlottedDeferral_1.test), [slotted-time](../tests/module/Ieee802154SlottedDeferral_1.test) |
| IEEE802154-WIRE-1 | 7.2.2.6 | Legacy same-PAN dual addressing omits the source PAN | [radio-048](../tests/protocol/ieee802154/Ieee802154UnslottedAccess.test), [radio-legacy-pan](../tests/unit/Ieee802154FrameWire_1.test) |
| IEEE802154-WIRE-10 | 7.2.2.11 | Legacy source omission implies a present destination | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-WIRE-11 | table 7-3 | Legacy destination omission implies a present source | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-WIRE-12 | 7.2.2.3 | Security control and auxiliary-header presence are related | [radio-unsecured](../tests/unit/Ieee802154UnsecuredData.test) |
| IEEE802154-WIRE-13 | 7.2.11 | FCS covers MAC header and payload | [radio-048](../tests/protocol/ieee802154/Ieee802154UnslottedAccess.test) |
| IEEE802154-WIRE-14 | 7.2.11 | Two-octet FCS uses the specified polynomial division | [lowpan-092](../tests/module/LowpanNativeRetry.test), [lowpan-094](../tests/module/LowpanNativeRetryExhaustion.test), [radio-048](../tests/protocol/ieee802154/Ieee802154UnslottedAccess.test), [radio-145](../tests/validation/ieee802154/check_captures.py), [radio-ack-fcs](../tests/unit/Ieee802154Fcs_1.test) |
| IEEE802154-WIRE-15 | figure 7-16 | Immediate ACK FCF contains only its permitted fields | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-WIRE-16 | 7.2.2.4 | Frame Pending is clear outside its specified mechanisms | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-WIRE-17 | 4.6 | Reserved fields are zero on transmission and ignored on reception | **implemented** — See the selected case for this ID in the [IEEE execution map](../doc/project/evidence/model/ieee802154/statement-results.md). |
| IEEE802154-WIRE-2 | 7.2.2.6 | Legacy different-PAN dual addressing includes both PAN IDs | [radio-legacy-pan](../tests/unit/Ieee802154FrameWire_1.test) |
| IEEE802154-WIRE-3 | 7.2.2.6 | Legacy single addressing includes its PAN without compression | [radio-legacy-pan](../tests/unit/Ieee802154FrameWire_1.test) |
| IEEE802154-WIRE-4 | 7.3.3 | Immediate ACKs have the Figure 7-15 layout | [lowpan-043](../tests/unit/LowpanNativeFrame.test), [radio-145](../tests/validation/ieee802154/check_captures.py) |
| IEEE802154-WIRE-5 | 7.3.2.3 | A data payload preserves the supplied octets | [radio-014](../tests/protocol/ieee802154/Ieee802154EnhancedData.test), [radio-048](../tests/protocol/ieee802154/Ieee802154UnslottedAccess.test), [radio-130](../tests/module/Ieee802154NativeGate_1.test) |
| IEEE802154-WIRE-6 | table 8-30 | LegacyTx selects version 1 data | [radio-048](../tests/protocol/ieee802154/Ieee802154UnslottedAccess.test) |
| IEEE802154-WIRE-7 | 7.2.2.7 | Legacy frames cannot suppress their sequence number | [radio-048](../tests/protocol/ieee802154/Ieee802154UnslottedAccess.test) |
| IEEE802154-WIRE-8 | 7.2.2.8 | Legacy frames cannot advertise IEs | [radio-048](../tests/protocol/ieee802154/Ieee802154UnslottedAccess.test) |
| IEEE802154-WIRE-9 | 7.2.2.9 | Destination addressing mode must not be reserved | [radio-048](../tests/protocol/ieee802154/Ieee802154UnslottedAccess.test) |

### lorawan104

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| LORA104-ACK | 4.3.1.2 | Acknowledging a confirmed message | **partial** — Related regressions exercise the feature. The cited edition still needs a direct check for this topic. |
| LORA104-ADR | 4.3.1.1 | Adaptive data rate and acknowledgement requests | **partial** — Related regressions exercise the feature. The cited edition still needs a direct check for this topic. |
| LORA104-COUNTER | 4.3.1.5 | Frame counter fields and continuity | **partial** — Related regressions exercise the feature. The cited edition still needs a direct check for this topic. |
| LORA104-FOPTS | 4.3.1.6 | Frame options length and position | [lora-fopts](../tests/unit/LoRaWanFrameOptions.test) |
| LORA104-PORT | 4.3.2 | Port field for a nonempty application payload | [lora-fopts](../tests/unit/LoRaWanFrameOptions.test) |

### mqtt-sn-v1.2

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| MQTTSN12-CLIENT-PUBLISH | 6.6 | Client publication, acknowledgements and retries | [mqtt-050](../tests/protocol/mqttsn/MqttSnCongestion.test), [mqtt-061](../tests/protocol/mqttsn/MqttSnGatewayQosTwoDuplicate.test), [mqtt-077](../tests/protocol/mqttsn/MqttSnQosOne.test), [mqtt-078](../tests/protocol/mqttsn/MqttSnQosTwo.test), [mqtt-079](../tests/protocol/mqttsn/MqttSnQosTwoCongestion.test), [mqtt-081](../tests/protocol/mqttsn/MqttSnQosZeroCongestion.test), [mqttsn-flow-0](../tests/protocol/mqttsn/MqttSnRouting.test), [mqttsn-flow-1](../tests/protocol/mqttsn/MqttSnRoutingQos1.test), [mqttsn-flow-2](../tests/protocol/mqttsn/MqttSnRoutingQos2.test), [mqttsn-repair-topic](../tests/protocol/mqttsn/MqttSnQosTwoErrors.test), [mqttsn-serial-two](../tests/protocol/mqttsn/MqttSnQosTwoErrors.test) |
| MQTTSN12-CONNECT | 5.4.4–5.4.5, 6.2 | CONNECT and CONNACK fields | [mqttsn-connack-0](../tests/protocol/mqttsn/MqttSnConnect.test), [mqttsn-connack-1](../tests/protocol/mqttsn/MqttSnBrokerRefusal1.test), [mqttsn-connack-2](../tests/protocol/mqttsn/MqttSnBrokerRefusal2.test), [mqttsn-connack-3](../tests/protocol/mqttsn/MqttSnBrokerRefusal3.test), [mqttsn-connack-4](../tests/protocol/mqttsn/MqttSnBrokerRefusal4.test), [mqttsn-connack-5](../tests/protocol/mqttsn/MqttSnBrokerRefusal.test) |
| MQTTSN12-CONNECTIONLESS | 6.8, 7.1 | Connectionless publication with QoS −1 | [mqtt-076](../tests/protocol/mqttsn/MqttSnQosMinusOne.test) |
| MQTTSN12-DISCONNECT | 5.4.21, 6.12 | Disconnect and duration handling | [mqtt-091](../tests/protocol/mqttsn/MqttSnSessionRecovery.test) |
| MQTTSN12-DISCOVERY | 6.1 | Discovery and gateway selection | [mqttsn-advertise](../tests/protocol/mqttsn/MqttSnDiscovery.test), [mqttsn-gwinfo](../tests/protocol/mqttsn/MqttSnDiscovery.test) |
| MQTTSN12-DISCOVERY-WIRE | 5.4.1–5.4.3 | Gateway discovery messages | [mqttsn-advertise](../tests/protocol/mqttsn/MqttSnDiscovery.test), [mqttsn-gwinfo](../tests/protocol/mqttsn/MqttSnDiscovery.test), [mqttsn-search-radius](../tests/protocol/mqttsn/MqttSnDiscoveryBackoff.test) |
| MQTTSN12-FIELDS | 5.3.1–5.3.14 | Field sizes, identifiers and flags | [mqtt-059](../tests/protocol/mqttsn/MqttSnGatewayQosOne.test), [mqttsn-connack-0](../tests/protocol/mqttsn/MqttSnConnect.test), [mqttsn-connack-1](../tests/protocol/mqttsn/MqttSnBrokerRefusal1.test), [mqttsn-connack-2](../tests/protocol/mqttsn/MqttSnBrokerRefusal2.test), [mqttsn-connack-3](../tests/protocol/mqttsn/MqttSnBrokerRefusal3.test), [mqttsn-connack-4](../tests/protocol/mqttsn/MqttSnBrokerRefusal4.test), [mqttsn-connack-5](../tests/protocol/mqttsn/MqttSnBrokerRefusal.test) |
| MQTTSN12-GATEWAY-PUBLISH | 6.10 | Gateway registration before publication | [mqtt-085](../tests/protocol/mqttsn/MqttSnRegistrationRefusal.test), [mqtt-086](../tests/protocol/mqttsn/MqttSnRegistrationRetry.test), [mqttsn-route-register](../tests/protocol/mqttsn/MqttSnRouting.test) |
| MQTTSN12-LIVENESS | 6.11 | Client and gateway liveness | [mqtt-058](../tests/protocol/mqttsn/MqttSnGatewayPing.test), [mqttsn-ping-retry](../tests/protocol/mqttsn/MqttSnKeepAlive.test), [mqttsn-retry-alternative](../tests/protocol/mqttsn/MqttSnGatewayFailover.test), [mqttsn-will-expiry](../tests/protocol/mqttsn/MqttSnQueuedWill.test) |
| MQTTSN12-PING-WIRE | 5.4.19–5.4.20 | Ping request and reply formats | [mqttsn-ping-bytes](../tests/protocol/mqttsn/MqttSnKeepAlive.test) |
| MQTTSN12-PUBLISH-WIRE | 5.4.12–5.4.14 | Publication and acknowledgement fields | [mqtt-049](../tests/protocol/mqttsn/MqttSnClientQosTwoDuplicate.test), [mqtt-059](../tests/protocol/mqttsn/MqttSnGatewayQosOne.test), [mqtt-061](../tests/protocol/mqttsn/MqttSnGatewayQosTwoDuplicate.test), [mqtt-076](../tests/protocol/mqttsn/MqttSnQosMinusOne.test), [mqtt-078](../tests/protocol/mqttsn/MqttSnQosTwo.test), [mqtt-097](../tests/protocol/mqttsn/MqttSnSleepLatePubrec.test), [mqttsn-flow-0](../tests/protocol/mqttsn/MqttSnRouting.test), [mqttsn-flow-1](../tests/protocol/mqttsn/MqttSnRoutingQos1.test), [mqttsn-flow-2](../tests/protocol/mqttsn/MqttSnRoutingQos2.test), [mqttsn-release-two](../tests/protocol/mqttsn/MqttSnQosTwoCongestion.test), [mqttsn-serial-two](../tests/protocol/mqttsn/MqttSnQosTwoErrors.test), [mqttsn-zero-downlink](../tests/protocol/mqttsn/MqttSnGatewayQosZeroCongestion.test), [mqttsn-zero-id](../tests/protocol/mqttsn/MqttSnQosZeroCongestion.test) |
| MQTTSN12-RECOMMENDATIONS | 7.2–7.3 | Recommended timer values and topic allocation | [mqtt-094](../tests/protocol/mqttsn/MqttSnSleepChangeDuration.test), [mqtt-108](../tests/protocol/mqttsn/MqttSnTopicIsolation.test) |
| MQTTSN12-REGISTER | 5.4.10–5.4.11, 6.5 | Registering a topic and matching the reply | [mqtt-108](../tests/protocol/mqttsn/MqttSnTopicIsolation.test), [mqttsn-owner-regack](../tests/protocol/mqttsn/MqttSnChangedPort.test), [mqttsn-repair-topic](../tests/protocol/mqttsn/MqttSnQosTwoErrors.test), [mqttsn-route-register](../tests/protocol/mqttsn/MqttSnRouting.test) |
| MQTTSN12-RETRY | 6.13 | Client retransmission timer and retry limit | [mqtt-012](../tests/module/mqttsn_stop_retry.test), [mqtt-052](../tests/protocol/mqttsn/MqttSnConnectRetry.test), [mqtt-077](../tests/protocol/mqttsn/MqttSnQosOne.test), [mqtt-078](../tests/protocol/mqttsn/MqttSnQosTwo.test), [mqtt-115](../tests/protocol/mqttsn/MqttSnWillClientRetry.test), [mqttsn-ping-retry](../tests/protocol/mqttsn/MqttSnKeepAlive.test), [mqttsn-retry-alternative](../tests/protocol/mqttsn/MqttSnGatewayFailover.test) |
| MQTTSN12-SESSION | 6.3 | Session and Will lifetime | [mqtt-113](../tests/protocol/mqttsn/MqttSnWillClean.test), [mqtt-116](../tests/protocol/mqttsn/MqttSnWillDelete.test), [mqtt-117](../tests/protocol/mqttsn/MqttSnWillPersistent.test), [mqtt-118](../tests/protocol/mqttsn/MqttSnWillReplace.test), [mqttsn-will-prompt](../tests/protocol/mqttsn/MqttSnQueuedWill.test) |
| MQTTSN12-SLEEP | 6.14 | Sleep transitions and buffered traffic | [mqtt-074](../tests/protocol/mqttsn/MqttSnPollRetry.test), [mqtt-092](../tests/protocol/mqttsn/MqttSnSleep.test), [mqtt-093](../tests/protocol/mqttsn/MqttSnSleepAckRetry.test), [mqtt-094](../tests/protocol/mqttsn/MqttSnSleepChangeDuration.test), [mqtt-095](../tests/protocol/mqttsn/MqttSnSleepClientActive.test), [mqtt-097](../tests/protocol/mqttsn/MqttSnSleepLatePubrec.test), [mqtt-098](../tests/protocol/mqttsn/MqttSnSleepPendingPubrel.test) |
| MQTTSN12-SUBSCRIBE | 5.4.15–5.4.18, 6.9 | Subscription request and reply correlation | [mqttsn-failover-suback](../tests/protocol/mqttsn/MqttSnGatewayFailover.test), [mqttsn-route-register](../tests/protocol/mqttsn/MqttSnRouting.test) |
| MQTTSN12-TOPIC-KINDS | 6.7 | Normal, predefined and short topics | [mqtt-075](../tests/protocol/mqttsn/MqttSnPredefinedPersistent.test), [mqtt-076](../tests/protocol/mqttsn/MqttSnQosMinusOne.test), [mqtt-082](../tests/protocol/mqttsn/MqttSnQosZeroNamespace.test) |
| MQTTSN12-WILL-SETUP | 5.4.6–5.4.9, 6.2 | Will negotiation | [mqtt-114](../tests/protocol/mqttsn/MqttSnWillClient.test), [mqttsn-will-prompt](../tests/protocol/mqttsn/MqttSnQueuedWill.test) |
| MQTTSN12-WILL-UPDATE | 5.4.22–5.4.25, 6.4 | Changing a Will after connection | [mqtt-112](../tests/protocol/mqttsn/MqttSnWill.test), [mqtt-114](../tests/protocol/mqttsn/MqttSnWillClient.test), [mqtt-115](../tests/protocol/mqttsn/MqttSnWillClientRetry.test) |
| MQTTSN12-WIRE | 5.1–5.3 | Message length encoding | [mqtt-120](../tests/protocol/mqttsn/MqttSnWireFormat.test) |

### mqtt311

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| MQTT-1.5.3-1 | 1.5.3 | UTF-8 validity and closure | **implemented** — Check the MQTT-1.5.3 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-1.5.3-2 | 1.5.3 | Null character rejection | **implemented** — Check the MQTT-1.5.3 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-1.5.3-3 | 1.5.3 | Preserving the byte order mark as data | [mqtt311-topic-bytes](../tests/unit/Mqtt311TopicBytes.test) |
| MQTT-2.2.2-1 | 2.2.2 | Required fixed-header flag values | **implemented** — Check the MQTT-2.2.2 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-2.2.2-2 | 2.2.2 | Closure on illegal flag patterns | [mqtt-024](../tests/protocol/mqtt/MqttFailureHandling.test) |
| MQTT-2.3.1-1 | 2.3.1 | Nonzero 16-bit packet identifiers | [mqtt-025](../tests/protocol/mqtt/MqttIdentifierExhaustion.test), [mqtt-031](../tests/protocol/mqtt/MqttQos1.test), [mqtt-032](../tests/protocol/mqtt/MqttQos2.test) |
| MQTT-2.3.1-2 | 2.3.1 | Unused identifier for each new request | [mqtt-025](../tests/protocol/mqtt/MqttIdentifierExhaustion.test) |
| MQTT-2.3.1-3 | 2.3.1 | Stable identifier on client retries | [mqtt-025](../tests/protocol/mqtt/MqttIdentifierExhaustion.test) |
| MQTT-2.3.1-4 | 2.3.1 | Server publication identifier rules | **implemented** — Check the MQTT-2.3.1 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-2.3.1-5 | 2.3.1 | No identifier for QoS 0 | **implemented** — Check the MQTT-2.3.1 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-2.3.1-6 | 2.3.1 | Publication identifier in acknowledgements | [mqtt-031](../tests/protocol/mqtt/MqttQos1.test), [mqtt-032](../tests/protocol/mqtt/MqttQos2.test) |
| MQTT-2.3.1-7 | 2.3.1 | Subscription change identifiers in replies | [mqtt-036](../tests/protocol/mqtt/MqttRouting.test) |
| MQTT-3.1.0-1 | 3.1.0 | First client packet is CONNECT | **implemented** — Check the MQTT-3.1.0 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.1.0-2 | 3.1.0 | Repeated CONNECT on one connection | **implemented** — Check the MQTT-3.1.0 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.1.2-1 | 3.1.2 | Handling an unknown protocol name | **implemented** — Check the MQTT-3.1.2 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.1.2-10 | 3.1.2 | Will removal after publication or disconnect | **implemented** — Check the MQTT-3.1.2 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.1.2-11 | 3.1.2 | Unused Will fields when disabled | **implemented** — Check the MQTT-3.1.2 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.1.2-12 | 3.1.2 | No Will publication when disabled | **implemented** — Check the MQTT-3.1.2 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.1.2-13 | 3.1.2 | Zero QoS when Will disabled | **implemented** — Check the MQTT-3.1.2 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.1.2-14 | 3.1.2 | Allowed Will QoS values | **implemented** — Check the MQTT-3.1.2 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.1.2-15 | 3.1.2 | Cleared retain flag when Will disabled | **implemented** — Check the MQTT-3.1.2 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.1.2-16 | 3.1.2 | Non-retained Will publication | **implemented** — Check the MQTT-3.1.2 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.1.2-17 | 3.1.2 | Retained Will publication | **implemented** — Check the MQTT-3.1.2 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.1.2-18 | 3.1.2 | No username when flag cleared | **implemented** — Check the MQTT-3.1.2 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.1.2-19 | 3.1.2 | Username present when flag set | **implemented** — Check the MQTT-3.1.2 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.1.2-2 | 3.1.2 | Refusing an unsupported protocol level | **implemented** — Check the MQTT-3.1.2 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.1.2-20 | 3.1.2 | No password when flag cleared | **implemented** — Check the MQTT-3.1.2 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.1.2-21 | 3.1.2 | Password present when flag set | **implemented** — Check the MQTT-3.1.2 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.1.2-22 | 3.1.2 | Password flag requires username flag | **implemented** — Check the MQTT-3.1.2 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.1.2-23 | 3.1.2 | Client keepalive transmission deadline | **implemented** — Check the MQTT-3.1.2 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.1.2-24 | 3.1.2 | Server disconnect after 1.5 keepalive intervals | [mqtt-017](../tests/protocol/mqtt/MqttBrokerLiveness.test) |
| MQTT-3.1.2-3 | 3.1.2 | Checking the CONNECT reserved bit | **implemented** — Check the MQTT-3.1.2 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.1.2-4 | 3.1.2 | Resuming an existing persistent session | **implemented** — Check the MQTT-3.1.2 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.1.2-5 | 3.1.2 | Queueing QoS 1 and 2 for offline persistent subscribers | [mqtt-037](../tests/protocol/mqtt/MqttSession.test) |
| MQTT-3.1.2-6 | 3.1.2 | State lifetime for clean sessions | **implemented** — Check the MQTT-3.1.2 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.1.2-8 | 3.1.2 | Will storage and publication on connection loss | [mqtt-030](../tests/protocol/mqtt/MqttPartitionWill.test), [mqtt-038](../tests/protocol/mqtt/MqttWill.test) |
| MQTT-3.1.2-9 | 3.1.2 | Will fields when enabled | **implemented** — Check the MQTT-3.1.2 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.1.3-1 | 3.1.3 | CONNECT payload field order | **implemented** — Check the MQTT-3.1.3 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.1.3-10 | 3.1.3 | Will topic UTF-8 validity | **implemented** — Check the MQTT-3.1.3 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.1.3-11 | 3.1.3 | Username UTF-8 validity | **implemented** — Check the MQTT-3.1.3 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.1.3-2 | 3.1.3 | Client identifier as session key | **implemented** — Check the MQTT-3.1.3 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.1.3-3 | 3.1.3 | Client identifier appears first | [mqtt-039](../tests/protocol/mqtt/MqttWireFormat.test) |
| MQTT-3.1.3-4 | 3.1.3 | Client identifier UTF-8 validity | **implemented** — Check the MQTT-3.1.3 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.1.3-5 | 3.1.3 | Required alphanumeric client identifier range | **implemented** — Check the MQTT-3.1.3 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.1.3-6 | 3.1.3 | Assignment on permitted empty client identifier | **implemented** — Check the MQTT-3.1.3 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.1.3-7 | 3.1.3 | Clean session required for empty client identifier | **implemented** — Check the MQTT-3.1.3 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.1.3-8 | 3.1.3 | Refusing persistent session with empty identifier | **implemented** — Check the MQTT-3.1.3 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.1.3-9 | 3.1.3 | Refusal response for rejected identifier | **implemented** — Check the MQTT-3.1.3 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.1.4-1 | 3.1.4 | Close on malformed CONNECT | **implemented** — Check the MQTT-3.1.4 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.1.4-2 | 3.1.4 | Takeover of connected client identifier | **implemented** — Check the MQTT-3.1.4 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.1.4-3 | 3.1.4 | Apply clean session choice on acceptance | **implemented** — Check the MQTT-3.1.4 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.1.4-4 | 3.1.4 | Acknowledge accepted connection | **implemented** — Check the MQTT-3.1.4 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.1.4-5 | 3.1.4 | Ignore data following refused CONNECT | **implemented** — Check the MQTT-3.1.4 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.10.1-1 | 3.10.1 | UNSUBSCRIBE fixed flags | **implemented** — Check the MQTT-3.10.1 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.10.3-1 | 3.10.3 | UTF-8 in unsubscribe filters | **implemented** — Check the MQTT-3.10.3 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.10.3-2 | 3.10.3 | Nonempty unsubscribe list | **implemented** — Check the MQTT-3.10.3 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.10.4-1 | 3.10.4 | Exact comparison of filters for removal | **implemented** — Check the MQTT-3.10.4 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.10.4-2 | 3.10.4 | Stop adding deliveries after removal | [mqtt-036](../tests/protocol/mqtt/MqttRouting.test) |
| MQTT-3.10.4-3 | 3.10.4 | Complete outstanding acknowledged deliveries | **implemented** — Check the MQTT-3.10.4 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.10.4-4 | 3.10.4 | UNSUBACK reply | [mqtt-036](../tests/protocol/mqtt/MqttRouting.test) |
| MQTT-3.10.4-5 | 3.10.4 | UNSUBACK even when nothing matched | **implemented** — Check the MQTT-3.10.4 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.10.4-6 | 3.10.4 | Processing multiple unsubscribe filters | **implemented** — Check the MQTT-3.10.4 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.12.4-1 | 3.12.4 | PINGRESP on PINGREQ | **implemented** — Check the MQTT-3.12.4 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.14.1-1 | 3.14.1 | DISCONNECT reserved bits | **implemented** — Check the MQTT-3.14.1 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.14.4-1 | 3.14.4 | Client closes after DISCONNECT | **implemented** — Check the MQTT-3.14.4 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.14.4-2 | 3.14.4 | No packets after DISCONNECT | **implemented** — Check the MQTT-3.14.4 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.14.4-3 | 3.14.4 | Will cancellation on graceful disconnect | **implemented** — Check the MQTT-3.14.4 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.2.0-1 | 3.2.0 | CONNACK as first server packet | **implemented** — Check the MQTT-3.2.0 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.2.2-1 | 3.2.2 | No prior session flag with clean session | [mqtt-022](../tests/protocol/mqtt/MqttConnect.test) |
| MQTT-3.2.2-2 | 3.2.2 | Session Present for persisted state | [mqtt-session-present](../tests/protocol/mqtt/MqttBrokerRecovery.test) |
| MQTT-3.2.2-3 | 3.2.2 | No prior session flag when state absent | [mqtt-session-present](../tests/protocol/mqtt/MqttBrokerRecovery.test) |
| MQTT-3.2.2-4 | 3.2.2 | Session Present on refusal | **implemented** — Check the MQTT-3.2.2 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.2.2-5 | 3.2.2 | Close after refusal response | **implemented** — Check the MQTT-3.2.2 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.2.2-6 | 3.2.2 | Failure without a matching return code | **implemented** — Check the MQTT-3.2.2 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.3.1-1 | 3.3.1 | DUP flag when retrying PUBLISH | [mqtt-019](../tests/protocol/mqtt/MqttBrokerRecovery.test), [mqtt-025](../tests/protocol/mqtt/MqttIdentifierExhaustion.test), [mqtt-033](../tests/protocol/mqtt/MqttQos2PublishRetry.test) |
| MQTT-3.3.1-10 | 3.3.1 | Deleting retained state with empty payload | [mqtt-035](../tests/protocol/mqtt/MqttRetained.test) |
| MQTT-3.3.1-11 | 3.3.1 | No storage for empty retained publication | **implemented** — Check the MQTT-3.3.1 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.3.1-12 | 3.3.1 | Leave retained state unchanged on ordinary publication | **implemented** — Check the MQTT-3.3.1 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.3.1-2 | 3.3.1 | No DUP flag for QoS 0 | **implemented** — Check the MQTT-3.3.1 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.3.1-3 | 3.3.1 | Independent DUP handling when forwarding | **implemented** — Check the MQTT-3.3.1 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.3.1-4 | 3.3.1 | Invalid QoS bit pair | **implemented** — Check the MQTT-3.3.1 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.3.1-5 | 3.3.1 | Retained publication storage | **implemented** — Check the MQTT-3.3.1 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.3.1-6 | 3.3.1 | Last retained value on subscription | **implemented** — Check the MQTT-3.3.1 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.3.1-7 | 3.3.1 | Retained QoS 0 replacement | **implemented** — Check the MQTT-3.3.1 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.3.1-8 | 3.3.1 | Retain flag on subscription replay | [mqtt-035](../tests/protocol/mqtt/MqttRetained.test) |
| MQTT-3.3.1-9 | 3.3.1 | Retain flag on live delivery | [mqtt-035](../tests/protocol/mqtt/MqttRetained.test) |
| MQTT-3.3.2-1 | 3.3.2 | Topic name position in PUBLISH | [mqtt311-topic-bytes](../tests/unit/Mqtt311TopicBytes.test) |
| MQTT-3.3.2-2 | 3.3.2 | Wildcards prohibited in topic names | **implemented** — Check the MQTT-3.3.2 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.3.2-3 | 3.3.2 | Delivered topic matches the subscription | **implemented** — Check the MQTT-3.3.2 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.3.4-1 | 3.3.4 | Acknowledgement according to publication QoS | **implemented** — Check the MQTT-3.3.4 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.3.5-1 | 3.3.5 | Delivery QoS for overlapping subscriptions | **implemented** — Check the MQTT-3.3.5 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.3.5-2 | 3.3.5 | Unauthorized publication handling | **implemented** — Check the MQTT-3.3.5 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.6.1-1 | 3.6.1 | PUBREL fixed flags | **implemented** — Check the MQTT-3.6.1 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.8.1-1 | 3.8.1 | SUBSCRIBE fixed flags | **implemented** — Check the MQTT-3.8.1 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.8.3-1 | 3.8.3 | Filter UTF-8 validity | **implemented** — Check the MQTT-3.8.3 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.8.3-2 | 3.8.3 | Response when wildcards unsupported | **implemented** — Check the MQTT-3.8.3 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.8.3-3 | 3.8.3 | Nonempty subscription list | **implemented** — Check the MQTT-3.8.3 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.8.4-1 | 3.8.4 | SUBACK in response to SUBSCRIBE | **implemented** — Check the MQTT-3.8.4 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.8.4-2 | 3.8.4 | SUBACK identifier echo | **implemented** — Check the MQTT-3.8.4 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.8.4-3 | 3.8.4 | Replacement of identical subscription | **implemented** — Check the MQTT-3.8.4 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.8.4-4 | 3.8.4 | Processing multiple filters | **implemented** — Check the MQTT-3.8.4 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.8.4-5 | 3.8.4 | One acknowledgement code per filter | **implemented** — Check the MQTT-3.8.4 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.8.4-6 | 3.8.4 | Delivery at granted QoS or lower | **implemented** — Check the MQTT-3.8.4 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.9.3-1 | 3.9.3 | SUBACK return code order | **implemented** — Check the MQTT-3.9.3 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-3.9.3-2 | 3.9.3 | Allowed SUBACK return codes | **implemented** — Check the MQTT-3.9.3 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-4.1.0-1 | 4.1.0 | State retained throughout the session | **implemented** — Check the MQTT-4.1.0 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-4.1.0-2 | 4.1.0 | Session lasts through the connection | **implemented** — Check the MQTT-4.1.0 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-4.3.1-1 | 4.3.1 | QoS 0 sender behavior | **implemented** — Check the MQTT-4.3.1 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-4.3.2-1 | 4.3.2 | QoS 1 sender state and identifier | [mqtt-031](../tests/protocol/mqtt/MqttQos1.test) |
| MQTT-4.3.2-2 | 4.3.2 | QoS 1 receiver acknowledgement | [mqtt-031](../tests/protocol/mqtt/MqttQos1.test) |
| MQTT-4.3.3-1 | 4.3.3 | QoS 2 sender exchange | [mqtt-032](../tests/protocol/mqtt/MqttQos2.test), [mqtt-release-after-retry](../tests/protocol/mqtt/MqttQos2PublishRetry.test) |
| MQTT-4.3.3-2 | 4.3.3 | QoS 2 receiver exchange and duplicates | [mqtt-032](../tests/protocol/mqtt/MqttQos2.test), [mqtt-034](../tests/protocol/mqtt/MqttQos2Reconnect.test), [mqtt-client-duplicate](../tests/protocol/mqtt/MqttClientRecovery.test) |
| MQTT-4.4.0-1 | 4.4.0 | Reconnection retransmissions with persistent state | [mqtt-019](../tests/protocol/mqtt/MqttBrokerRecovery.test), [mqtt-025](../tests/protocol/mqtt/MqttIdentifierExhaustion.test), [mqtt-033](../tests/protocol/mqtt/MqttQos2PublishRetry.test) |
| MQTT-4.5.0-1 | 4.5.0 | Server delivery obligations on taking ownership | **implemented** — Check the MQTT-4.5.0 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-4.5.0-2 | 4.5.0 | Client acknowledgement duties | **implemented** — Check the MQTT-4.5.0 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-4.6.0-1 | 4.6.0 | PUBLISH retransmission order | [mqtt-025](../tests/protocol/mqtt/MqttIdentifierExhaustion.test) |
| MQTT-4.6.0-2 | 4.6.0 | PUBACK ordering | **implemented** — Check the MQTT-4.6.0 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-4.6.0-3 | 4.6.0 | PUBREC ordering | **implemented** — Check the MQTT-4.6.0 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-4.6.0-4 | 4.6.0 | PUBREL ordering | **implemented** — Check the MQTT-4.6.0 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-4.6.0-5 | 4.6.0 | Topics ordered by default | **implemented** — Check the MQTT-4.6.0 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-4.6.0-6 | 4.6.0 | Server delivery order on ordered topics | [mqtt-037](../tests/protocol/mqtt/MqttSession.test) |
| MQTT-4.7.1-1 | 4.7.1 | Wildcard restriction to filters | **implemented** — Check the MQTT-4.7.1 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-4.7.1-2 | 4.7.1 | Multi-level wildcard placement | **implemented** — Check the MQTT-4.7.1 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-4.7.1-3 | 4.7.1 | Single-level wildcard placement | **implemented** — Check the MQTT-4.7.1 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-4.7.2-1 | 4.7.2 | Leading wildcard and dollar-prefixed names | **implemented** — Check the MQTT-4.7.2 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-4.7.3-1 | 4.7.3 | Minimum topic and filter length | **implemented** — Check the MQTT-4.7.3 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-4.7.3-2 | 4.7.3 | Null exclusion from topics and filters | **implemented** — Check the MQTT-4.7.3 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-4.7.3-3 | 4.7.3 | UTF-8 byte limit on topics and filters | **implemented** — Check the MQTT-4.7.3 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-4.7.3-4 | 4.7.3 | No normalization during matching | **implemented** — Check the MQTT-4.7.3 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-4.8.0-1 | 4.8.0 | Handling protocol violations | **implemented** — Check the MQTT-4.8.0 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-4.8.0-2 | 4.8.0 | Handling transient failures | **implemented** — Check the MQTT-4.8.0 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-6.0.0-1 | 6.0.0 | WebSocket binary frame type | **outside** — The [MQTT transport profile](../doc/project/evidence/model/mqtt/requirements.md) selects TCP. WebSockets are excluded. |
| MQTT-6.0.0-2 | 6.0.0 | Packet boundaries across WebSocket frames | **outside** — The [MQTT transport profile](../doc/project/evidence/model/mqtt/requirements.md) selects TCP. WebSockets are excluded. |
| MQTT-6.0.0-3 | 6.0.0 | WebSocket client subprotocol offer | **outside** — The [MQTT transport profile](../doc/project/evidence/model/mqtt/requirements.md) selects TCP. WebSockets are excluded. |
| MQTT-6.0.0-4 | 6.0.0 | WebSocket server subprotocol selection | **outside** — The [MQTT transport profile](../doc/project/evidence/model/mqtt/requirements.md) selects TCP. WebSockets are excluded. |
| MQTT-7.0.0-1 | 7.0.0 | Combined client and server roles | **implemented** — Check the MQTT-7.0.0 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-7.0.0-2 | 7.0.0 | No dependency on extra protocol extensions | **implemented** — Check the MQTT-7.0.0 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-7.1.1-1 | 7.1.1 | Server transport support | **implemented** — Check the MQTT-7.1.1 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |
| MQTT-7.1.2-1 | 7.1.2 | Client transport support | **implemented** — Check the MQTT-7.1.2 owner and candidates in the [MQTT clause map](../doc/project/evidence/model/mqtt/requirements.md). |

### mqtt5

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| MQTT5-CREDENTIALS | 3.1.2.8–9 | User Name and Password fields follow the CONNECT flags | **partial** — Related regressions exercise the feature. The cited edition still needs a direct check for this topic. |
| MQTT5-RECEIVE-MAX | 3.2.2.3.3 | Receive Maximum in CONNACK cannot be zero or duplicated | **partial** — Related regressions exercise the feature. The cited edition still needs a direct check for this topic. |
| MQTT5-TOPIC-ALIAS | 3.3.2.3.4 | Topic Alias validity in PUBLISH | **partial** — Related regressions exercise the feature. The cited edition still needs a direct check for this topic. |
| MQTT5-VBI | 1.5.5, 2.1.4 | Minimum encoding length of Remaining Length | [mqtt5-minimum](../tests/unit/Mqtt5RemainingLength.test) |

### rfc4944

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC4944-ADDR-1 | 6 | Stateless autoconfiguration uses a 64-bit prefix | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P2–7 and P12 framing. Verify applicability of this condition. |
| RFC4944-DISPATCH-1 | 5 | Stacked headers follow the prescribed mesh, broadcast, fragmentation order | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P2–7 and P12 framing. Verify applicability of this condition. |
| RFC4944-DISPATCH-2 | 5 | Encapsulation header and dispatch for protocol datagrams | [lowpan-053](../tests/unit/LowpanUncompressedDispatch.test), [lowpan-100](../tests/module/LowpanNativeUncompressedExchange.test), [lowpan-113](../tests/module/LowpanUncompressedExchange.test), [lowpan-dispatch-plain](../tests/module/LowpanUncompressedUdp.test) |
| RFC4944-FRAG-1 | 5.3 | Oversized datagrams use fragmentation, with eight-octet alignment except for the last fragment | [lowpan-017](../tests/protocol/6lowpan/LowpanNativeFragmentBoundaries.test), [lowpan-037](../tests/unit/LowpanFragmentation.test) |
| RFC4944-FRAG-2 | 5.3 | Subsequent fragments carry the subsequent-fragment header | **partial** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P2–7 and P12 framing. Verify applicability of this condition. |
| RFC4944-FRAG-3 | 5.3 | The fragment datagram size describes the uncompressed IP packet | [lowpan-017](../tests/protocol/6lowpan/LowpanNativeFragmentBoundaries.test) |
| RFC4944-FRAG-4 | 5.3 | All fragments share a tag, incremented for successive datagrams with wrap at 65535 | **partial** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P2–7 and P12 framing. Verify applicability of this condition. |
| RFC4944-FRAG-5 | 5.3 | Subsequent-fragment offsets count eight-octet units from the start of the datagram | [lowpan-017](../tests/protocol/6lowpan/LowpanNativeFragmentBoundaries.test) |
| RFC4944-LEGACY-1 | 10.3.1 | Legacy HC1 carries Hop Limit after the encoding fields | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P2–7 and P12 framing. Verify applicability of this condition. |
| RFC4944-LINK-1 | 2 | IPv6 packets use IEEE 802.15.4 data frames | **partial** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P2–7 and P12 framing. Verify applicability of this condition. |
| RFC4944-LINK-2 | 3 | Multicast broadcast frames carry the destination PAN identifier | [lowpan-017](../tests/protocol/6lowpan/LowpanNativeFragmentBoundaries.test), [lowpan-099](../tests/module/LowpanNativeUdp.test) |
| RFC4944-LINK-3 | 3 | Multicast broadcast frames use short destination address 0xffff | [lowpan-017](../tests/protocol/6lowpan/LowpanNativeFragmentBoundaries.test), [lowpan-099](../tests/module/LowpanNativeUdp.test) |
| RFC4944-MESH-1 | 5.2 | The V bit identifies the originator address width | [lowpan-041](../tests/unit/LowpanMeshWire.test) |
| RFC4944-MESH-2 | 5.2 | The F bit identifies the final destination address width | [lowpan-041](../tests/unit/LowpanMeshWire.test) |
| RFC4944-MESH-3 | 5.2 | Each forwarder decrements Hops Left and stops forwarding at zero | [lowpan-015](../tests/protocol/6lowpan/LowpanMeshForwarding.test) |
| RFC4944-MESH-4 | 11 | Transmission through a mesh forwarder includes originator and ultimate destination addresses | [lowpan-015](../tests/protocol/6lowpan/LowpanMeshForwarding.test) |
| RFC4944-MTU-1 | 4 | The IPv6 link MTU is 1280 octets | [lowpan-066](../tests/module/LowpanForwardedPtb.test), [lowpan-068](../tests/module/LowpanFragmented1280.test), [lowpan-070](../tests/module/LowpanIphc1280.test), [lowpan-076](../tests/module/LowpanNative1280.test), [lowpan-087](../tests/module/LowpanNativeForwardedPtb.test) |
| RFC4944-REASM-1 | 5.3 | Reassembly identifies a datagram by source, destination, size and tag | [lowpan-018](../tests/protocol/6lowpan/LowpanNativeIdentityIsolation.test), [lowpan-105](../tests/module/LowpanPeerReceive.test) |
| RFC4944-REASM-2 | 5.3 | An overlapping fragment with a different size or offset discards accumulated fragments | **partial** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P2–7 and P12 framing. Verify applicability of this condition. |
| RFC4944-REASM-3 | 5.3 | Incomplete reassembly is discarded on timeout, with a maximum timeout of 60 seconds | [lowpan-108](../tests/module/LowpanReassemblyExpiry.test) |

### rfc5246

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC5246-ABBREVIATED | 7.3 | Session ID echo and abbreviated cipher change sequence | [dtls-060](../tests/protocol/dtls/Rfc6347ResumptionSessionId.test) |

### rfc6282

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC6282-ADDR-1 | 3.2.2 | IID bits that do not match the link-layer mapping cannot be elided | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P2–9 compression. Verify applicability of this condition. |
| RFC6282-ADDR-2 | 3.1.1 | Stateless unicast SAM/DAM selects 128, 64, 16 or zero inline address bits | [lowpan-039](../tests/unit/LowpanIphcAcceptMatrix.test), [lowpan-071](../tests/module/LowpanIphcReceiveMatrix.test) |
| RFC6282-ADDR-3 | 3.1.1 | Stateful destination address combinations include reserved selectors | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P2–9 compression. Verify applicability of this condition. |
| RFC6282-DISPATCH-1 | 5 | LOWPAN_IPHC preempts the old ESC value and reserves 0x40 as its replacement | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P2–9 compression. Verify applicability of this condition. |
| RFC6282-FRAG-1 | 2 | A header that does not fit in the first RFC 4944 fragment is not compressed | [lowpan-009](../tests/protocol/6lowpan/LowpanExtensionNhc.test) |
| RFC6282-IPHC-1 | 3.1.1 | HLIM selects an inline value or the constants 1, 64 and 255 | [iphc-inline](../tests/module/LowpanIphc1280.test), [lowpan-071](../tests/module/LowpanIphcReceiveMatrix.test), [lowpan-076](../tests/module/LowpanNative1280.test) |
| RFC6282-IPHC-2 | 3.1.1 | CID zero omits the extension and uses context zero for context-based compression | [lowpan-051](../tests/unit/LowpanStatefulContexts.test) |
| RFC6282-IPHC-3 | 3.1.1 | CID one places an extension octet immediately after DAM | [lowpan-039](../tests/unit/LowpanIphcAcceptMatrix.test), [lowpan-051](../tests/unit/LowpanStatefulContexts.test), [lowpan-071](../tests/module/LowpanIphcReceiveMatrix.test) |
| RFC6282-IPHC-4 | 3.1.1 | SAC one and SAM zero encode the unspecified source address | [lowpan-071](../tests/module/LowpanIphcReceiveMatrix.test) |
| RFC6282-IPHC-5 | 3.2 | IPv6 Payload Length is elided and reconstructed from lower-layer information | [lowpan-071](../tests/module/LowpanIphcReceiveMatrix.test) |
| RFC6282-LEGACY-1 | 2 | New implementations should not transmit RFC 4944 HC1-compressed packets | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P2–9 compression. Verify applicability of this condition. |
| RFC6282-MCAST-1 | 3.1.1 | Stateless eight-bit multicast compression reconstructs ff02::00XX | [lowpan-mcast](../tests/unit/Rfc6282MulticastHeader.test) |
| RFC6282-MCAST-2 | 3.1.1 | Stateless multicast DAM selects literal, 48-bit, 32-bit or 8-bit forms | [lowpan-071](../tests/module/LowpanIphcReceiveMatrix.test) |
| RFC6282-NH-1 | 3.1.1 | NH selects inline Next Header or a LOWPAN_NHC encoding | [lowpan-071](../tests/module/LowpanIphcReceiveMatrix.test) |
| RFC6282-NHC-1 | 4.2 | Decompressed extension headers are padded to a multiple of eight octets | [lowpan-044](../tests/unit/LowpanNhcChains.test) |
| RFC6282-NHC-2 | 4.2 | Extension headers exceeding 255 octets after the compressed Length field cannot use LOWPAN_NHC | [lowpan-036](../tests/unit/LowpanExtensionNhcWire.test) |
| RFC6282-NHC-3 | 4.2 | An encapsulated IPv6 header uses EID seven, NH zero and LOWPAN_IPHC | [lowpan-009](../tests/protocol/6lowpan/LowpanExtensionNhc.test), [lowpan-044](../tests/unit/LowpanNhcChains.test) |
| RFC6282-TF-1 | 3.1.1 | TF selects four, three, one or zero inline octets for ECN/DSCP and Flow Label | [lowpan-038](../tests/unit/LowpanIphc.test), [lowpan-071](../tests/module/LowpanIphcReceiveMatrix.test) |
| RFC6282-UDP-1 | 4.3.2 | Checksum elision requires upper-layer authorization under an allowed integrity case | **unsupported** — The [link profile](../doc/project/evidence/model/6lowpan/link-contract.md) carries the UDP checksum and lacks an authorized elision mode. |
| RFC6282-UDP-2 | 4.3.2 | The compressor verifies the UDP checksum with additional integrity protection in place and drops failures | **unsupported** — The [link profile](../doc/project/evidence/model/6lowpan/link-contract.md) carries the UDP checksum and lacks an authorized elision mode. |
| RFC6282-UDP-3 | 4.3.2 | The decompressor restores an elided checksum and rejects missing or failed additional integrity protection | **unsupported** — The [link profile](../doc/project/evidence/model/6lowpan/link-contract.md) carries the UDP checksum and lacks an authorized elision mode. |
| RFC6282-UDP-4 | 4.3.3 | UDP port mode zero carries both ports in full | [lowpan-nhc-vectors](../tests/unit/LowpanUdpNhc.test) |
| RFC6282-UDP-5 | 4.3.3 | UDP port mode one elides the destination port high byte 0xf0 | [lowpan-nhc-vectors](../tests/unit/LowpanUdpNhc.test) |
| RFC6282-UDP-6 | 4.3.3 | UDP port mode two elides the source port high byte 0xf0 | [lowpan-nhc-vectors](../tests/unit/LowpanUdpNhc.test) |
| RFC6282-UDP-7 | 4.3.3 | UDP port mode three elides the common 0xf0b prefix of both ports | [lowpan-044](../tests/unit/LowpanNhcChains.test), [lowpan-nhc-compatibility](../tests/module/LowpanUdpNhc.test), [lowpan-nhc-native](../tests/module/LowpanNativeUdp.test), [lowpan-nhc-vectors](../tests/unit/LowpanUdpNhc.test) |
| RFC6282-UDP-8 | 4.3.3 | UDP Length is elided and inferred from lower layers | **partial** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P2–9 compression. Verify applicability of this condition. |

### rfc6347

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC6347-RETRY-SEQUENCE | 4.2.2 | Same message sequence in a fresh record on retransmission | [dtls-057](../tests/protocol/dtls/Rfc6347ResumptionLoss.test) |

### rfc6520

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC6520-LENGTH | 4 | Oversized heartbeat payload length and valid payload echo | [dtls-015](../tests/protocol/dtls/Rfc6347HeartbeatMalformedLength.test) |

### rfc6690

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC6690-CORE-1 | 1.2, 4 | Discovery response and link format | **implemented** — See the candidate for this ID in the [CoAP ledger](../doc/project/evidence/model/coap/coverage.md). |
| RFC6690-CORE-2 | 4.1 | Filtering the discovery resource | **implemented** — See the candidate for this ID in the [CoAP ledger](../doc/project/evidence/model/coap/coverage.md). |
| RFC6690-CORE-3 | 2, 6 | Advertising observable resources | **implemented** — See the candidate for this ID in the [CoAP ledger](../doc/project/evidence/model/coap/coverage.md). |

### rfc6775

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC6775-ABRO-1 | 8.1.1 | Border routers using multihop distribution include ABRO and increment its version on information changes | **partial** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P10 discovery and registration. Verify applicability of this condition. |
| RFC6775-ABRO-2 | 8.1.3 | Routers using RA-based multihop distribution silently ignore advertisements without ABRO | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P10 discovery and registration. Verify applicability of this condition. |
| RFC6775-ARO-1 | 4.1, 6 | An ARO registration includes SLLAO and registers the NS source address | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P10 discovery and registration. Verify applicability of this condition. |
| RFC6775-ARO-2 | 6.5 | A base ARO request with invalid Length or nonzero Status is silently ignored | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P10 discovery and registration. Verify applicability of this condition. |
| RFC6775-ARO-3 | 6.5 | An ARO without SLLAO or with an unspecified NS source is ignored | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P10 discovery and registration. Verify applicability of this condition. |
| RFC6775-ARO-4 | 6.5.1, 5.2 | Conflicting EUI-64 ownership returns duplicate status without modifying the cache | [lowpan-023](../tests/protocol/6lowpan/LowpanNeighborRegistration.test) |
| RFC6775-ARO-5 | 6.5.2, 5.5–5.6 | Base registration errors use the EUI-64-derived link-local destination | [lowpan-023](../tests/protocol/6lowpan/LowpanNeighborRegistration.test) |
| RFC6775-ARO-6 | 6.5.3 | A full cache returns status two when registration requires a new entry | [lowpan-023](../tests/protocol/6lowpan/LowpanNeighborRegistration.test) |
| RFC6775-ARO-7 | 6.5.3 | Zero registration lifetime deletes the existing neighbor entry and elicits an NA | [lowpan-016](../tests/protocol/6lowpan/LowpanMultihopRegistration.test), [lowpan-023](../tests/protocol/6lowpan/LowpanNeighborRegistration.test) |
| RFC6775-ARO-8 | 6.5.3 | Expired registration removes the neighbor entry | [lowpan-016](../tests/protocol/6lowpan/LowpanMultihopRegistration.test), [lowpan-023](../tests/protocol/6lowpan/LowpanNeighborRegistration.test) |
| RFC6775-CTX-1 | 4.2 | A 6CO context longer than 64 bits has option Length three | [lowpan-003](../tests/protocol/6lowpan/LowpanContextAdvertisements.test) |
| RFC6775-CTX-2 | 4.2 | A context with C clear is unavailable for compression but should remain usable for decompression | **partial** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P10 discovery and registration. Verify applicability of this condition. |
| RFC6775-CTX-3 | 4.2 | A zero Valid Lifetime removes a context immediately | **partial** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P10 discovery and registration. Verify applicability of this condition. |
| RFC6775-CTX-4 | 7.2 | Multiple border routers use consistent context information and CIDs | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P10 discovery and registration. Verify applicability of this condition. |
| RFC6775-HOST-1 | 5.1 | Hosts do not multicast Neighbor Solicitations | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P10 discovery and registration. Verify applicability of this condition. |
| RFC6775-HOST-2 | 5.3 | Router Solicitations include SLLAO and use a specified source address | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P10 discovery and registration. Verify applicability of this condition. |
| RFC6775-HOST-3 | 5.4 | Hosts ignore Prefix Information Options with the on-link flag set | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P10 discovery and registration. Verify applicability of this condition. |
| RFC6775-HOST-4 | 5.5.1 | Registration NS messages include SLLAO and cannot use the unspecified source address | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P10 discovery and registration. Verify applicability of this condition. |
| RFC6775-HOST-5 | 5.5.3 | A duplicate-address result stops use of the address and removes other registrations | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P10 discovery and registration. Verify applicability of this condition. |
| RFC6775-ROUTER-1 | 6.1 | Routers do not advertise the on-link flag in PIOs | [lowpan-029](../tests/protocol/6lowpan/LowpanRouterDiscovery.test) |
| RFC6775-ROUTER-2 | 6.3 | An RS SLLAO cannot overwrite an existing neighbor entry | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P10 discovery and registration. Verify applicability of this condition. |
| RFC6775-ROUTER-3 | 6.3 | Router Advertisements include the router's SLLAO | [lowpan-029](../tests/protocol/6lowpan/LowpanRouterDiscovery.test) |

### rfc7252

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC7252-CC-1 | 4.7 | Outstanding exchanges per peer | **implemented** — See the candidate for this ID in the [CoAP ledger](../doc/project/evidence/model/coap/coverage.md). |
| RFC7252-CON-1 | 4.2 | Stable Message ID and exponential backoff | [radio-053](../tests/protocol/coap/Rfc7252ConfirmableRetry.test), [radio-093](../tests/protocol/coapdtls/Rfc7252DtlsReliabilityAndRekey.test) |
| RFC7252-CON-2 | 4.2 | ACK and RST identifiers | [radio-058](../tests/protocol/coap/Rfc7252MalformedDatagrams.test), [radio-062](../tests/protocol/coap/Rfc7252ResetAndEmpty.test) |
| RFC7252-COND-1 | 5.10.6.2, 5.10.8, 5.10.4 | Conditional requests | [radio-061](../tests/protocol/coap/Rfc7252OptionsAndConditions.test) |
| RFC7252-DTLS-1 | 6.2, 9.1, 12.6 | Secure URI scheme and port | **implemented** — See the candidate for this ID in the [CoAP ledger](../doc/project/evidence/model/coap/coverage.md). |
| RFC7252-DTLS-2 | 9.1 | Multicast limits over DTLS | **implemented** — See the candidate for this ID in the [CoAP ledger](../doc/project/evidence/model/coap/coverage.md). |
| RFC7252-DTLS-3 | 9.1.1, 9.1.2 | Interaction identity across DTLS sessions | [radio-094](../tests/protocol/coapdtls/Rfc7252DtlsSessionIsolation.test) |
| RFC7252-DUP-1 | 4.5 | Duplicate handling | [radio-056](../tests/protocol/coap/Rfc7252DuplicateSuppression.test), [radio-060](../tests/protocol/coap/Rfc7252NonConfirmable.test) |
| RFC7252-ERR-1 | 4.2, 4.3 | Response to message format errors | [radio-057](../tests/protocol/coap/Rfc7252MalformedDatagrams.test) |
| RFC7252-FMT-1 | 3 | Fixed header layout | [radio-059](../tests/protocol/coap/Rfc7252MessageEncoding.test) |
| RFC7252-FMT-2 | 3 | Reserved token lengths | [radio-057](../tests/protocol/coap/Rfc7252MalformedDatagrams.test) |
| RFC7252-FMT-3 | 3.1 | Option order and extended delta and length fields | [radio-059](../tests/protocol/coap/Rfc7252MessageEncoding.test) |
| RFC7252-FMT-4 | 3.1 | Reserved option field values | [radio-057](../tests/protocol/coap/Rfc7252MalformedDatagrams.test) |
| RFC7252-FMT-5 | 3 | Payload marker placement | [radio-057](../tests/protocol/coap/Rfc7252MalformedDatagrams.test), [radio-059](../tests/protocol/coap/Rfc7252MessageEncoding.test) |
| RFC7252-FMT-6 | 3 | Short headers and unknown versions | [radio-057](../tests/protocol/coap/Rfc7252MalformedDatagrams.test) |
| RFC7252-FMT-7 | 4.1 | Empty message length | [radio-058](../tests/protocol/coap/Rfc7252MalformedDatagrams.test) |
| RFC7252-FMT-8 | 3 | Reserved code classes | [radio-057](../tests/protocol/coap/Rfc7252MalformedDatagrams.test) |
| RFC7252-MATCH-1 | 5.3.1, 5.3.2 | Token and endpoint correlation | [radio-064](../tests/protocol/coap/Rfc7252ResponseMatching.test) |
| RFC7252-METH-1 | 5.8 | Method and response semantics | [radio-091](../tests/protocol/coapdtls/Rfc7252DtlsIpv6Certificate.test) |
| RFC7252-NON-1 | 4.3, 5.2.3 | Non-confirmable delivery | [coap-reply-types](../tests/protocol/coap/Rfc7252ReplyTypes.test) |
| RFC7252-OPT-1 | 5.4.1 | Critical and elective option handling | [coap-overlong-tag](../tests/protocol/coap/CoapBlock1ElectiveOptions.test), [radio-057](../tests/protocol/coap/Rfc7252MalformedDatagrams.test), [radio-061](../tests/protocol/coap/Rfc7252OptionsAndConditions.test) |
| RFC7252-PIGGY-1 | 5.2.1 | Piggybacked reply | [coap-reply-types](../tests/protocol/coap/Rfc7252ReplyTypes.test) |
| RFC7252-PING-1 | 4.2 | Reset on empty confirmable message | **implemented** — See the candidate for this ID in the [CoAP ledger](../doc/project/evidence/model/coap/coverage.md). |
| RFC7252-PROXY-1 | 5.10.2 | Proxy rejection | **implemented** — See the candidate for this ID in the [CoAP ledger](../doc/project/evidence/model/coap/coverage.md). |
| RFC7252-SEP-1 | 5.2.2 | Separate reply after empty acknowledgement | [radio-066](../tests/protocol/coap/Rfc7252SeparateResponse.test) |
| RFC7252-URI-1 | 5.10.1, 5.10.7 | URI component options | [radio-059](../tests/protocol/coap/Rfc7252MessageEncoding.test), [radio-061](../tests/protocol/coap/Rfc7252OptionsAndConditions.test) |

### rfc7641

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC7641-CANCEL-1 | 3.6, 4.2, 4.3.1 | Cancellation and termination | [radio-067](../tests/protocol/coap/Rfc7641ObserveCancellation.test), [radio-068](../tests/protocol/coap/Rfc7641ObserveCancellation.test), [radio-069](../tests/protocol/coap/Rfc7641ObserveCancellation.test) |
| RFC7641-FRESH-1 | 3.3.1 | Freshness and recommended jitter before refreshing | [radio-070](../tests/protocol/coap/Rfc7641ObserveFreshness.test) |
| RFC7641-NOTIFY-1 | 3.2, 4.2 | Notification on change | [radio-071](../tests/protocol/coap/Rfc7641ObserveNotifications.test) |
| RFC7641-ORDER-1 | 3.4 | Serial number comparison and time fallback | [radio-073](../tests/protocol/coap/Rfc7641ObserveReordering.test) |
| RFC7641-REG-1 | 3.1, 4.1 | Observation registration | **implemented** — See the candidate for this ID in the [CoAP ledger](../doc/project/evidence/model/coap/coverage.md). |
| RFC7641-REG-2 | 4.1 | Repeated registration | **implemented** — See the candidate for this ID in the [CoAP ledger](../doc/project/evidence/model/coap/coverage.md). |
| RFC7641-SUPER-1 | 4.5.2, 4.5 | Superseding a pending notification | **implemented** — See the candidate for this ID in the [CoAP ledger](../doc/project/evidence/model/coap/coverage.md). |

### rfc7959

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC7959-B1-1 | 2.3, 2.5 | Sequential Block1 upload | [coap-size-estimate](../tests/protocol/coap/CoapBlock1ElectiveOptions.test), [radio-074](../tests/protocol/coap/Rfc7959Block1Upload.test), [radio-075](../tests/protocol/coap/Rfc7959Block1Upload.test), [radio-079](../tests/protocol/coap/Rfc7959BlockErrorsAndGc.test), [radio-083](../tests/protocol/coap/Rfc9175RequestTag.test), [radio-098](../tests/protocol/coapdtls/Rfc7959DtlsBlockwise.test) |
| RFC7959-B2-1 | 2.4, 4 | Sequential Block2 download | [radio-076](../tests/protocol/coap/Rfc7959Block2Download.test), [radio-077](../tests/protocol/coap/Rfc7959Block2Download.test) |
| RFC7959-COMB-1 | 2.7, 3.3 | Block1 request with Block2 response | **implemented** — See the candidate for this ID in the [CoAP ledger](../doc/project/evidence/model/coap/coverage.md). |
| RFC7959-ERR-1 | 2.4, 2.5, 2.9 | Incomplete and excessive uploads | [radio-079](../tests/protocol/coap/Rfc7959BlockErrorsAndGc.test) |
| RFC7959-NEG-1 | 2.2, 2.5 | Block size reduction and byte offsets | **implemented** — See the candidate for this ID in the [CoAP ledger](../doc/project/evidence/model/coap/coverage.md). |
| RFC7959-OBS-1 | 2.6, 3.4 | Observation of a blockwise resource | [radio-081](../tests/protocol/coap/Rfc7959ObserveBlock2.test) |
| RFC7959-OPT-1 | 2.2 | Encoding NUM, M and SZX | [radio-075](../tests/protocol/coap/Rfc7959Block1Upload.test), [radio-076](../tests/protocol/coap/Rfc7959Block2Download.test), [radio-077](../tests/protocol/coap/Rfc7959Block2Download.test) |

### rfc8025

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC8025-NALP-1 | 4 | NALP is defined only for the first octet of the packet | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P13 paging. Verify applicability of this condition. |
| RFC8025-ORDER-1 | 4 | Mesh headers precede the first page-one paging dispatch | [lowpan-025](../tests/protocol/6lowpan/LowpanPagingDispatch.test) |
| RFC8025-ORDER-2 | 4 | RFC 4944 fragmentation headers precede the first page-one paging dispatch | [lowpan-025](../tests/protocol/6lowpan/LowpanPagingDispatch.test) |
| RFC8025-PAGE-1 | 3 | Paging dispatch uses 1111 followed by the four-bit page number | [lowpan-045](../tests/unit/LowpanPagingWire.test) |
| RFC8025-PAGE-2 | 3 | Each packet starts in the default page-zero parsing context | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P13 paging. Verify applicability of this condition. |
| RFC8025-PAGE-3 | 3 | A selected page stays active until another paging dispatch | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P13 paging. Verify applicability of this condition. |
| RFC8025-PAGE-4 | 4 | Page one retains the LOWPAN_IPHC encodings from page zero | [lowpan-025](../tests/protocol/6lowpan/LowpanPagingDispatch.test) |

### rfc8066

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC8066-ESC-1 | 3 | The ESC dispatch octet is 0x40 | [lowpan-045](../tests/unit/LowpanPagingWire.test) |
| RFC8066-ESC-2 | 3 | The octet immediately after ESC identifies the extension type | [lowpan-045](../tests/unit/LowpanPagingWire.test) |
| RFC8066-ESC-3 | 3 | Extensions cannot redefine existing ESC extension codes | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P13 escape dispatch. Verify applicability of this condition. |
| RFC8066-ESC-4 | 3 | An extension does not change existing dispatch semantics | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P13 escape dispatch. Verify applicability of this condition. |
| RFC8066-ESC-5 | 3.1 | Processing an unknown EET drops the packet | [lowpan-025](../tests/protocol/6lowpan/LowpanPagingDispatch.test) |
| RFC8066-ESC-6 | 3.1 | A router should forward an EET-bearing packet when it does not process unknown extension octets | [lowpan-025](../tests/protocol/6lowpan/LowpanPagingDispatch.test) |
| RFC8066-ORDER-1 | 3.2 | ESC dispatches precede LOWPAN_IPHC | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P13 escape dispatch. Verify applicability of this condition. |

### rfc8200

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC8200-CKSUM-1 | 8.1 | The UDP checksum is mandatory over IPv6. A zero checksum is discarded | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) gives lower-layer leads only. Check this IPv6 condition separately. |
| RFC8200-CKSUM-2 | 8.1 | The ICMPv6 checksum covers a pseudo-header | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) gives lower-layer leads only. Check this IPv6 condition separately. |
| RFC8200-DLV-1 | 4 | The destination demultiplexes on the next header field to the upper-layer header | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) gives lower-layer leads only. Check this IPv6 condition separately. |
| RFC8200-EXT-1 | 4 | Nodes en route do not process, insert, or delete extension headers | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) gives lower-layer leads only. Check this IPv6 condition separately. |
| RFC8200-EXT-2 | 4 | The destination processes extension headers strictly in order | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) gives lower-layer leads only. Check this IPv6 condition separately. |
| RFC8200-EXT-3 | 4 | An unrecognized next header should discard the packet with Parameter Problem code 1 | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) gives lower-layer leads only. Check this IPv6 condition separately. |
| RFC8200-FRAG-1 | 4.5 | Only source nodes fragment. Routers do not | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) gives lower-layer leads only. Check this IPv6 condition separately. |
| RFC8200-FRAG-2 | 4.5 | The identification differs from any recent fragmented packet of the same source and destination | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) gives lower-layer leads only. Check this IPv6 condition separately. |
| RFC8200-FRAG-3 | 4.5 | Fragments fit the path MTU. Each but the last is a multiple of 8 octets | [lowpan-088](../tests/module/LowpanNativeIpv6Fragment.test) |
| RFC8200-FRAG-4 | 4.5 | First fragment with offset zero, M set and the upper-layer header | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) gives lower-layer leads only. Check this IPv6 condition separately. |
| RFC8200-FRAG-5 | 4.5 | Subsequent fragment offsets, identification and final M bit | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) gives lower-layer leads only. Check this IPv6 condition separately. |
| RFC8200-FRAG-6 | 4.5 | Fragments of one packet do not overlap | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) gives lower-layer leads only. Check this IPv6 condition separately. |
| RFC8200-HDR-1 | 3 | The version field is 6 | [ipv6-restored-fields](../tests/unit/Rfc6282MulticastHeader.test) |
| RFC8200-HDR-2 | 3 | The payload length counts everything after the IPv6 header, extension headers included | [ipv6-restored-fields](../tests/unit/Rfc6282MulticastHeader.test) |
| RFC8200-HDR-3 | 3 | The next header field names the header that follows | [ipv6-restored-fields](../tests/unit/Rfc6282MulticastHeader.test) |
| RFC8200-HDR-4 | 3 | The source and destination fields carry the originator and the intended recipient | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) gives lower-layer leads only. Check this IPv6 condition separately. |
| RFC8200-HL-1 | 3 | Each forwarding node decrements the hop limit by 1 | [lowpan-095](../tests/module/LowpanNativeRouteOver.test), [lowpan-111](../tests/module/LowpanRouteOver.test), [lowpan-flows-hop](../tests/module/LowpanNativeTwoFlows.test) |
| RFC8200-HL-2 | 3 | A forwarding node discards a packet whose hop limit was zero or reaches zero | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) gives lower-layer leads only. Check this IPv6 condition separately. |
| RFC8200-HL-3 | 3 | The destination should not discard a packet for a hop limit of zero | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) gives lower-layer leads only. Check this IPv6 condition separately. |
| RFC8200-MTU-1 | 5 | Every link has an MTU of at least 1280 octets | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) gives lower-layer leads only. Check this IPv6 condition separately. |
| RFC8200-MTU-2 | 5 | A node accepts packets as large as the MTU of each attached link | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) gives lower-layer leads only. Check this IPv6 condition separately. |
| RFC8200-MTU-3 | 5 | A node should discover the path MTU, or send no more than 1280 octets | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) gives lower-layer leads only. Check this IPv6 condition separately. |
| RFC8200-MTU-4 | 5 | A node accepts a fragmented packet that reassembles to 1500 octets | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) gives lower-layer leads only. Check this IPv6 condition separately. |
| RFC8200-MTU-5 | 5 | Fragmented packets above 1500 octets should not be sent without assurance | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) gives lower-layer leads only. Check this IPv6 condition separately. |
| RFC8200-REASM-1 | 4.5 | A packet is reassembled only from fragments with the same source, destination, and identification | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) gives lower-layer leads only. Check this IPv6 condition separately. |
| RFC8200-REASM-2 | 4.5 | Reassembly order, Fragment header removal and final payload length | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) gives lower-layer leads only. Check this IPv6 condition separately. |
| RFC8200-REASM-3 | 4.5 | Reassembly is abandoned after 60 seconds. Time Exceeded code 1 if the first fragment arrived | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) gives lower-layer leads only. Check this IPv6 condition separately. |
| RFC8200-REASM-4 | 4.5 | A non-final fragment whose length is not a multiple of 8 is discarded, with Parameter Problem code 0 | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) gives lower-layer leads only. Check this IPv6 condition separately. |
| RFC8200-REASM-5 | 4.5 | Overlapping fragments abandon the reassembly | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) gives lower-layer leads only. Check this IPv6 condition separately. |
| RFC8200-REASM-6 | 4.5 | A fragment with offset 0 and M = 0 is processed as a whole packet | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) gives lower-layer leads only. Check this IPv6 condition separately. |
| RFC8200-REASM-7 | 4.5 | A first fragment without the upper-layer header should be discarded with Parameter Problem code 3 | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) gives lower-layer leads only. Check this IPv6 condition separately. |
| RFC8200-REASM-8 | 4.5 | A fragment that would push the reassembled length past 65,535 is discarded, with Parameter Problem code 0 | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) gives lower-layer leads only. Check this IPv6 condition separately. |

### rfc8446

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC8446-ALERT | 6 | Closure and fatal error distinctions | [dtls-095](../tests/protocol/dtls/Rfc9147AlertDisposition.test), [dtls-110](../tests/protocol/dtls/Rfc9147Close.test), [dtls-120](../tests/protocol/dtls/Rfc9147ConnectionIdMalformedOffer.test), [dtls-128](../tests/protocol/dtls/Rfc9147ConnectionIdUpdateInvalidUsage.test), [dtls-130](../tests/protocol/dtls/Rfc9147ConnectionIdUpdateMalformedVector.test), [dtls-164](../tests/protocol/dtls/Rfc9147FinishedLength.test), [dtls-220](../tests/protocol/dtls/Rfc9147MalformedRetryShare.test), [dtls-330](../tests/protocol/dtls/Rfc9147TrailingClientHello.test) |
| RFC8446-CERTIFICATE | 4.4.2, 4.6.2 | Post-handshake context echo and an empty certificate list | [dtls-279](../tests/protocol/dtls/Rfc9147PostHandshakeAuthEmptyCertificate.test), [dtls-echo-292](../tests/protocol/dtls/Rfc9147PostHandshakeAuthWrongContext.test), [dtls-echo-293](../tests/protocol/dtls/Rfc9147PostHandshakeAuthWrongIdentity.test) |
| RFC8446-EARLY | 4.2.10 | Omit early_data after retry or incompatible suite selection | [dtls-147](../tests/protocol/dtls/Rfc9147EarlyDataChangedSuite.test), [dtls-150](../tests/protocol/dtls/Rfc9147EarlyDataHrr.test) |
| RFC8446-FINISHED | 4.4.4, B.4 | Finished verify_data length by selected cipher suite | [dtls-finished-096](../tests/protocol/dtls/Rfc9147AlgorithmFragmentation.test), [dtls-finished-098](../tests/protocol/dtls/Rfc9147AlgorithmProfiles.test) |
| RFC8446-MESSAGES | 4 | Handshake bodies, extension vectors and ordering | [dtls-107](../tests/protocol/dtls/Rfc9147ClientAuthentication.test), [dtls-109](../tests/protocol/dtls/Rfc9147ClientHelloCompression.test), [dtls-120](../tests/protocol/dtls/Rfc9147ConnectionIdMalformedOffer.test), [dtls-158](../tests/protocol/dtls/Rfc9147EmptyCookieExtension.test), [dtls-164](../tests/protocol/dtls/Rfc9147FinishedLength.test), [dtls-182](../tests/protocol/dtls/Rfc9147HeartbeatInvalidOffer.test), [dtls-183](../tests/protocol/dtls/Rfc9147HeartbeatInvalidSelection.test), [dtls-239](../tests/protocol/dtls/Rfc9147MissingCertificateExtensions.test), [dtls-272](../tests/protocol/dtls/Rfc9147PostHandshakeAuth.test), [dtls-285](../tests/protocol/dtls/Rfc9147PostHandshakeAuthOrdering.test), [dtls-312](../tests/protocol/dtls/Rfc9147Resumption.test), [dtls-324](../tests/protocol/dtls/Rfc9147Sha384Resumption.test) |
| RFC8446-MISPLACED | 4.2, 6.2 | Recognized extension in the wrong message requires alert 47 if sent | [dtls-167](../tests/protocol/dtls/Rfc9147ForbiddenRetryPsk.test) |
| RFC8446-NEGOTIATION | 4.1 | Offered parameters and compatible selections | [dtls-334](../tests/protocol/dtls/Rfc9147UnsupportedSuite.test), [dtls-335](../tests/protocol/dtls/Rfc9147UnsupportedVersion.test), [dtls-348](../tests/protocol/dtls/Rfc9147VersionNegotiationReject12.test), [dtls-351](../tests/protocol/dtls/Rfc9147VersionNegotiationUnoffered.test) |
| RFC8446-PROTECTION | 5.2 | Inner type, padding, tag and usage limits | [dtls-inner-bytes](../tests/unit/Rfc9147InnerContent.test) |
| RFC8446-RETRY | 4.1.4 | One combined HelloRetryRequest | [dtls-138](../tests/protocol/dtls/Rfc9147CookieKeyShareRetry.test), [dtls-141](../tests/protocol/dtls/Rfc9147CookieWrongRandom.test), [dtls-321](../tests/protocol/dtls/Rfc9147SecondRetrySequence.test) |
| RFC8446-UNSOLICITED | 4.1.4, 4.2, 6.2 | Alert code for an unsolicited extension in HelloRetryRequest | [dtls-unsolicited-retry](../tests/protocol/dtls/Rfc9147ForbiddenRetryPsk.test) |
| RFC8446-UPDATE | 4.6.3 | KeyUpdate request/response flags | [dtls-209](../tests/protocol/dtls/Rfc9147KeyUpdateInvalidFlag.test), [dtls-269](../tests/protocol/dtls/Rfc9147PeerRequestedUpdate.test), [dtls-328](../tests/protocol/dtls/Rfc9147SimultaneousUpdates.test) |

### rfc8505

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC8505-ADDR-1 | 5.5 | An NS with EARO is a registration only when it also includes SLLAO | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P11 updated registration. Verify applicability of this condition. |
| RFC8505-ADDR-2 | 5.5 | Extended registration identifies the registered address in the NS and NA Target Address | [lowpan-007](../tests/protocol/6lowpan/LowpanExtendedRegistration.test) |
| RFC8505-ADDR-3 | 5.6 | The registration source is a link-local address already registered or being registered | **partial** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P11 updated registration. Verify applicability of this condition. |
| RFC8505-ADDR-4 | 5.6 | Without an existing registered address, the first registration uses a link-local address as source and target | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P11 updated registration. Verify applicability of this condition. |
| RFC8505-CAP-1 | 4.3 | An updated router signals EARO support with the 6CIO E flag | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P11 updated registration. Verify applicability of this condition. |
| RFC8505-COMPAT-1 | 6 | A node uses base-compatible behavior until the router is known to support the extension | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P11 updated registration. Verify applicability of this condition. |
| RFC8505-COMPAT-2 | 6 | An updated router answers both ARO and EARO requests with EARO | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P11 updated registration. Verify applicability of this condition. |
| RFC8505-COMPAT-3 | 6.1 | Capability options accompany discovery unless already known, and an RS with 6CIO always elicits RA with 6CIO | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P11 updated registration. Verify applicability of this condition. |
| RFC8505-COMPAT-4 | 6.2 | An updated router accepts a valid base-only host registration and uses base DAR/DAC messages | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P11 updated registration. Verify applicability of this condition. |
| RFC8505-COMPAT-5 | 6.3 | Registration to a base-only router uses a 64-bit ROVR | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P11 updated registration. Verify applicability of this condition. |
| RFC8505-EARO-1 | 5.1 | An EARO carries a TID with T set | [lowpan-007](../tests/protocol/6lowpan/LowpanExtendedRegistration.test) |
| RFC8505-EARO-2 | 5.1 | A host-only registering node sets R to request reachability services | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P11 updated registration. Verify applicability of this condition. |
| RFC8505-EARO-3 | 5.1 | EARO is backward compatible with ARO only when option Length is two | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P11 updated registration. Verify applicability of this condition. |
| RFC8505-ROVR-1 | 5.3 | ROVR is scoped to one IPv6 address and cannot correlate different addresses | **partial** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P11 updated registration. Verify applicability of this condition. |
| RFC8505-ROVR-2 | 5.3 | Recognized different ROVR namespaces remain distinct even when values match | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P11 updated registration. Verify applicability of this condition. |
| RFC8505-ROVR-3 | 5.3 | ROVR cannot be the registering-node key or registration index | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P11 updated registration. Verify applicability of this condition. |
| RFC8505-STATE-1 | 5.7 | Renewal is reported by the router to the border router | **partial** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P11 updated registration. Verify applicability of this condition. |
| RFC8505-TID-1 | 5.2 | Each re-registration increments the transaction identifier | **partial** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P11 updated registration. Verify applicability of this condition. |
| RFC8505-TID-2 | 5.2 | Parallel registrations of the same transaction use the same TID | **partial** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P11 updated registration. Verify applicability of this condition. |

### rfc8899

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC8899-DF | 3 item 2 | IPv4 probe DF and absence of endpoint fragmentation | [dtls-023](../tests/protocol/dtls/Rfc6347PathMtu.test), [dtls-032](../tests/protocol/dtls/Rfc6347PathMtuNoCid.test), [dtls-251](../tests/protocol/dtls/Rfc9147PathMtu.test) |
| RFC8899-PTB | 4.6.2 | Confirm a converted PTB hint before raising the budget | [dtls-025](../tests/protocol/dtls/Rfc6347PathMtuIpv4Hint.test), [dtls-254](../tests/protocol/dtls/Rfc9147PathMtuIpv4Hint.test) |

### rfc8930

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC8930-FWD-1 | 5 | First-fragment forwarding and state creation are atomic | **partial** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P14 forwarding. Verify applicability of this condition. |
| RFC8930-FWD-2 | 5 | Each forwarding hop rewrites the tag using its own namespace | **partial** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P14 forwarding. Verify applicability of this condition. |
| RFC8930-FWD-3 | 5 | Later fragments use source-address and tag state. Missing state causes a drop | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P14 forwarding. Verify applicability of this condition. |
| RFC8930-FWD-4 | 5 | The first fragment is transmitted before later fragments | **partial** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P14 forwarding. Verify applicability of this condition. |
| RFC8930-GAP-1 | 5 | Consecutive fragments are separated to allow progress beyond the next hop and interference domain | **partial** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P14 forwarding. Verify applicability of this condition. |
| RFC8930-SEC-1 | 7 | A firewall should reassemble and inspect uncompressed IP packets before forwarding fragments | **unverified** — The [6LoWPAN profile](../doc/project/evidence/model/6lowpan/coverage.md) describes relay behavior. Applicability of the firewall role remains unverified. |
| RFC8930-SEC-2 | 7 | A firewall drops a datagram whose overlapping fragments disagree | **unverified** — The [6LoWPAN profile](../doc/project/evidence/model/6lowpan/coverage.md) describes relay behavior. Applicability of the firewall role remains unverified. |
| RFC8930-TAG-1 | 7 | Tags should be assigned pseudorandomly to reduce prediction attacks | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P14 forwarding. Verify applicability of this condition. |
| RFC8930-VRB-1 | 7 | VRB allocation is capacity-bounded and old VRBs expire on a timer | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P14 forwarding. Verify applicability of this condition. |

### rfc8931

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC8931-ABORT-1 | 6.1.2 | A later fragment without matching VRB elicits an abort acknowledgment | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P15 recovery. Verify applicability of this condition. |
| RFC8931-ABORT-2 | 6.3 | A NULL bitmap aborts transmission, except for the permitted first-fragment alternate-hop retry | **partial** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P15 recovery. Verify applicability of this condition. |
| RFC8931-ACK-1 | 6 | An acknowledgment-requested fragment triggers an RFRAG-ACK of received fragments | [lowpan-030](../tests/protocol/6lowpan/LowpanSelectiveRecovery.test) |
| RFC8931-ACK-2 | 6 | ARQ use requires X on the last fragment | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P15 recovery. Verify applicability of this condition. |
| RFC8931-ACK-3 | 6.2 | An acknowledgment without reverse-path state is silently dropped | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P15 recovery. Verify applicability of this condition. |
| RFC8931-ARQ-1 | 6 | ARQ uses a retransmission timeout | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P15 recovery. Verify applicability of this condition. |
| RFC8931-ARQ-2 | 6 | All fragments are sent once before retries, and lost fragments are retried oldest first | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P15 recovery. Verify applicability of this condition. |
| RFC8931-ECN-1 | 6 | The receiver echoes a received ECN mark at most once in the next acknowledgment | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P15 recovery. Verify applicability of this condition. |
| RFC8931-FRAG-1 | 3 | Headers outside the first recoverable fragment are not compressed | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P15 recovery. Verify applicability of this condition. |
| RFC8931-FRAG-2 | 4.1 | Fragment sizes fit the path minimum MTU and the first fragment reserves slack for recompression | **partial** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P15 recovery. Verify applicability of this condition. |
| RFC8931-FRAG-3 | 5.1 | Recoverable-fragment sizes and offsets refer to the compressed datagram | **partial** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P15 recovery. Verify applicability of this condition. |
| RFC8931-FRAG-4 | 5.1 | Sequence zero identifies the first fragment and its offset field carries datagram size | **partial** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P15 recovery. Verify applicability of this condition. |
| RFC8931-FWD-1 | 4.4 | Changing first-fragment size adjusts the encoded datagram size | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P15 recovery. Verify applicability of this condition. |
| RFC8931-FWD-2 | 4.4 | The first-fragment size delta is stored and applied to subsequent offsets | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P15 recovery. Verify applicability of this condition. |
| RFC8931-FWD-3 | 6.1 | The first fragment contains the entire IPv6 header for routing | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P15 recovery. Verify applicability of this condition. |
| RFC8931-FWD-4 | 6.1 | Retrying a datagram with smaller fragments aborts the original attempt and uses a new tag | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P15 recovery. Verify applicability of this condition. |
| RFC8931-PARAM-1 | 7.1 | Window size is between 1 and 32 inclusive | **partial** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P15 recovery. Verify applicability of this condition. |
| RFC8931-PARAM-2 | 7.1 | Configured protocol parameter bounds are respected | **unverified** — The [6LoWPAN ledger](../doc/project/evidence/model/6lowpan/coverage.md) covers P15 recovery. Verify applicability of this condition. |

### rfc9147

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC9147-ACK | 7 | ACK eligibility and flight completion | [dtls-159](../tests/protocol/dtls/Rfc9147EpochAliasFinalAck.test), [dtls-162](../tests/protocol/dtls/Rfc9147FinalAckLoss.test), [dtls-165](../tests/protocol/dtls/Rfc9147FinishedUpdateOverlap.test), [dtls-194](../tests/protocol/dtls/Rfc9147IdenticalOverlap.test), [dtls-213](../tests/protocol/dtls/Rfc9147LaterResponseImplicitAck.test), [dtls-247](../tests/protocol/dtls/Rfc9147PackedClientHelloMalformed.test), [dtls-249](../tests/protocol/dtls/Rfc9147PackedProtectedMalformed.test), [dtls-322](../tests/protocol/dtls/Rfc9147SelectiveAck.test), [dtls-358](../tests/unit/DtlsHandshakeFlight_1.test), [dtls-update-ack-206](../tests/protocol/dtls/Rfc9147KeyUpdateImpossibleLength.test), [dtls-update-ack-207](../tests/protocol/dtls/Rfc9147KeyUpdateImpossibleOffset.test) |
| RFC9147-CID-DIRECTION | 9.1 | Recipient-advertised CID on ordinary application records | [dtls-117](../tests/protocol/dtls/Rfc9147ConnectionIdEarlyData.test) |
| RFC9147-CID-IMMEDIATE | 9 | Use an immediate replacement CID on subsequent records | [dtls-cid-immediate](../tests/protocol/dtls/Rfc9147ConnectionIdUpdateConflict.test) |
| RFC9147-CID-REQUEST | 5.8.4, 9 | Outstanding requests remain blocked until fulfilled | [dtls-129](../tests/protocol/dtls/Rfc9147ConnectionIdUpdateLateFulfillment.test), [dtls-134](../tests/protocol/dtls/Rfc9147ConnectionIdUpdateUnfulfilled.test) |
| RFC9147-CLOSE | 5.10 | Alerts and closure ordering | [dtls-110](../tests/protocol/dtls/Rfc9147Close.test) |
| RFC9147-COOKIE | 5.1 | Cookie validation and amplification control | [dtls-102](../tests/protocol/dtls/Rfc9147AmplificationLimit.test), [dtls-114](../tests/protocol/dtls/Rfc9147CoalescedAmplification.test), [dtls-138](../tests/protocol/dtls/Rfc9147CookieKeyShareRetry.test), [dtls-158](../tests/protocol/dtls/Rfc9147EmptyCookieExtension.test), [dtls-expired-alert](../tests/protocol/dtls/Rfc9147CookieExpired.test), [dtls-retry-echo](../tests/protocol/dtls/Rfc9147CookieExpired.test), [radio-090](../tests/protocol/coapdtls/Rfc7252DtlsHandshakeAndExchange.test) |
| RFC9147-DATA | 10 | Unreliable datagram application semantics | [dtls-193](../tests/protocol/dtls/Rfc9147HeldFinished.test) |
| RFC9147-FRAGMENT | 5.5 | Fragment ranges and immutable retransmitted bytes | [dtls-168](../tests/protocol/dtls/Rfc9147FragmentConflict.test), [dtls-169](../tests/protocol/dtls/Rfc9147FragmentInconsistentLength.test), [dtls-171](../tests/protocol/dtls/Rfc9147FragmentReassembly.test), [dtls-194](../tests/protocol/dtls/Rfc9147IdenticalOverlap.test), [dtls-212](../tests/protocol/dtls/Rfc9147LargeRecordHandshake.test), [dtls-245](../tests/protocol/dtls/Rfc9147PackedClientHello.test), [dtls-248](../tests/protocol/dtls/Rfc9147PackedProtectedHandshake.test), [dtls-343](../tests/protocol/dtls/Rfc9147VersionNegotiationFragmented.test), [dtls-344](../tests/protocol/dtls/Rfc9147VersionNegotiationLargeHello.test), [dtls-cert-fragments](../tests/protocol/dtls/Rfc9147AlgorithmFragmentation.test) |
| RFC9147-HELLO | 5.3 | DTLS-specific hello fields and retry constraints | [dtls-214](../tests/protocol/dtls/Rfc9147LegacyCookie.test), [dtls-335](../tests/protocol/dtls/Rfc9147UnsupportedVersion.test), [dtls-340](../tests/protocol/dtls/Rfc9147VersionNegotiationCertificateFallback.test), [dtls-345](../tests/protocol/dtls/Rfc9147VersionNegotiationLegacyClient.test), [dtls-347](../tests/protocol/dtls/Rfc9147VersionNegotiationOnly13.test), [dtls-351](../tests/protocol/dtls/Rfc9147VersionNegotiationUnoffered.test), [dtls-versions-343](../tests/protocol/dtls/Rfc9147VersionNegotiationFragmented.test), [dtls-versions-344](../tests/protocol/dtls/Rfc9147VersionNegotiationLargeHello.test) |
| RFC9147-INVALID | 4.5.2 | Invalid records do not perturb handshake recovery | [dtls-118](../tests/protocol/dtls/Rfc9147ConnectionIdInvalid.test), [dtls-200](../tests/protocol/dtls/Rfc9147InvalidRecordTimer.test), [dtls-296](../tests/protocol/dtls/Rfc9147ProtectedAlertBeforeHello.test), [dtls-308](../tests/protocol/dtls/Rfc9147RecordSizeLimits.test) |
| RFC9147-NUMBER | 4.2 | Sequence and epoch identity | [dtls-145](../tests/protocol/dtls/Rfc9147EarlyData.test), [dtls-165](../tests/protocol/dtls/Rfc9147FinishedUpdateOverlap.test), [dtls-174](../tests/protocol/dtls/Rfc9147HalfOpenFragmentNumbers.test), [dtls-299](../tests/protocol/dtls/Rfc9147PskHandshake.test), [dtls-327](../tests/protocol/dtls/Rfc9147ShortSequenceWrap.test), [dtls-362](../tests/unit/DtlsRecordState_1.test), [dtls-390](../tests/module/DtlsSenderState_1.test) |
| RFC9147-RECORD | 4, 4.3 | Record framing and datagram boundaries | [dtls-195](../tests/protocol/dtls/Rfc9147ImplicitLength.test), [dtls-307](../tests/protocol/dtls/Rfc9147RecordParsing.test), [dtls-326](../tests/protocol/dtls/Rfc9147ShortSequence.test), [dtls-327](../tests/protocol/dtls/Rfc9147ShortSequenceWrap.test), [dtls-361](../tests/unit/DtlsRecordSerializer_1.test) |
| RFC9147-RECOVERY | 5.8 | Flight retention and timeout recovery | [dtls-162](../tests/protocol/dtls/Rfc9147FinalAckLoss.test), [dtls-165](../tests/protocol/dtls/Rfc9147FinishedUpdateOverlap.test), [dtls-177](../tests/protocol/dtls/Rfc9147HandshakeBackoff.test), [dtls-179](../tests/protocol/dtls/Rfc9147HandshakeLoss.test), [dtls-298](../tests/protocol/dtls/Rfc9147ProtectionBeforeRetry.test), [dtls-319](../tests/protocol/dtls/Rfc9147RttTimeout.test) |
| RFC9147-REPLAY | 4.5.1 | Per-epoch duplicate filtering | [dtls-309](../tests/protocol/dtls/Rfc9147ReplayWindow.test), [dtls-310](../tests/protocol/dtls/Rfc9147ReplayWindow8.test), [dtls-323](../tests/protocol/dtls/Rfc9147Sha384EarlyData.test), [dtls-repeat-215](../tests/protocol/dtls/Rfc9147MalformedCurrentHandshakeQueued.test), [dtls-repeat-216](../tests/protocol/dtls/Rfc9147MalformedCurrentHandshakeSync.test) |
| RFC9147-RESTART | 5.11 | Same-quartet replacement preserves the old association until validation | [dtls-173](../tests/protocol/dtls/Rfc9147HalfOpenFragmentConflict.test) |
| RFC9147-UPDATE | 8 | Reliable directional key updates | [dtls-202](../tests/protocol/dtls/Rfc9147KeyUpdate.test), [dtls-210](../tests/protocol/dtls/Rfc9147KeyUpdateOldEpoch.test), [dtls-269](../tests/protocol/dtls/Rfc9147PeerRequestedUpdate.test), [dtls-280](../tests/protocol/dtls/Rfc9147PostHandshakeAuthEpochSix.test), [dtls-update-ack-206](../tests/protocol/dtls/Rfc9147KeyUpdateImpossibleLength.test), [dtls-update-ack-207](../tests/protocol/dtls/Rfc9147KeyUpdateImpossibleOffset.test) |

### rfc9175

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC9175-RTAG-1 | 3 | Request-Tag 292 and separation of concurrent bodies | [coap-overlong-tag](../tests/protocol/coap/CoapBlock1ElectiveOptions.test), [radio-083](../tests/protocol/coap/Rfc9175RequestTag.test), [radio-084](../tests/protocol/coap/Rfc9175RequestTag.test), [radio-098](../tests/protocol/coapdtls/Rfc7959DtlsBlockwise.test) |
| RFC9175-TOKEN-1 | 4 | Token reuse across secure exchanges | **implemented** — See the candidate for this ID in the [CoAP ledger](../doc/project/evidence/model/coap/coverage.md). |
