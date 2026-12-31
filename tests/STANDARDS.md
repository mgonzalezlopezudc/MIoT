# Standards examples and outstanding work

**614 of 638 catalog entries have a directly reviewed example.** One entry can cover several behaviors. An example checks a specific input or decision. It does not establish implementation completeness or a passing simulation.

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
| [ble54](#ble54) | 16 | 0 | 0 | 0 | 0 | 0 | 16 |
| [ieee80211-2024](#ieee80211-2024) | 1 | 0 | 0 | 0 | 0 | 0 | 1 |
| [ieee802154](#ieee802154) | 96 | 0 | 0 | 1 | 0 | 0 | 97 |
| [lorawan104](#lorawan104) | 11 | 0 | 0 | 0 | 0 | 0 | 11 |
| [lwm2m122](#lwm2m122) | 7 | 0 | 0 | 0 | 0 | 0 | 7 |
| [mqtt-sn-v1.2](#mqtt-sn-v12) | 21 | 0 | 0 | 0 | 0 | 0 | 21 |
| [mqtt311](#mqtt311) | 131 | 0 | 0 | 3 | 7 | 0 | 141 |
| [mqtt5](#mqtt5) | 44 | 0 | 0 | 0 | 0 | 0 | 44 |
| [rfc4944](#rfc4944) | 19 | 0 | 0 | 1 | 0 | 0 | 20 |
| [rfc5246](#rfc5246) | 1 | 0 | 0 | 0 | 0 | 0 | 1 |
| [rfc5746](#rfc5746) | 2 | 0 | 0 | 0 | 0 | 0 | 2 |
| [rfc6282](#rfc6282) | 25 | 0 | 0 | 1 | 0 | 0 | 26 |
| [rfc6347](#rfc6347) | 3 | 0 | 0 | 0 | 0 | 0 | 3 |
| [rfc6520](#rfc6520) | 1 | 0 | 0 | 0 | 0 | 0 | 1 |
| [rfc6690](#rfc6690) | 3 | 0 | 0 | 0 | 0 | 0 | 3 |
| [rfc6762](#rfc6762) | 1 | 0 | 0 | 0 | 0 | 0 | 1 |
| [rfc6775](#rfc6775) | 21 | 0 | 0 | 0 | 1 | 0 | 22 |
| [rfc7252](#rfc7252) | 26 | 0 | 0 | 0 | 0 | 0 | 26 |
| [rfc7641](#rfc7641) | 7 | 0 | 0 | 0 | 0 | 0 | 7 |
| [rfc7959](#rfc7959) | 7 | 0 | 0 | 0 | 0 | 0 | 7 |
| [rfc8025](#rfc8025) | 7 | 0 | 0 | 0 | 0 | 0 | 7 |
| [rfc8066](#rfc8066) | 4 | 0 | 0 | 1 | 2 | 0 | 7 |
| [rfc8200](#rfc8200) | 32 | 0 | 0 | 1 | 0 | 0 | 33 |
| [rfc8422](#rfc8422) | 1 | 0 | 0 | 0 | 0 | 0 | 1 |
| [rfc8446](#rfc8446) | 11 | 0 | 0 | 0 | 0 | 0 | 11 |
| [rfc8505](#rfc8505) | 17 | 1 | 0 | 1 | 0 | 0 | 19 |
| [rfc8724](#rfc8724) | 2 | 0 | 0 | 0 | 0 | 0 | 2 |
| [rfc8899](#rfc8899) | 2 | 0 | 0 | 0 | 0 | 0 | 2 |
| [rfc8930](#rfc8930) | 6 | 1 | 0 | 0 | 2 | 0 | 9 |
| [rfc8931](#rfc8931) | 17 | 0 | 0 | 1 | 0 | 0 | 18 |
| [rfc9011](#rfc9011) | 2 | 0 | 0 | 0 | 0 | 0 | 2 |
| [rfc9147](#rfc9147) | 17 | 0 | 0 | 0 | 0 | 0 | 17 |
| [rfc9175](#rfc9175) | 3 | 0 | 0 | 0 | 0 | 0 | 3 |
| [rfc9176](#rfc9176) | 4 | 0 | 0 | 0 | 0 | 0 | 4 |
| [rpl](#rpl) | 23 | 0 | 0 | 0 | 0 | 0 | 23 |
| [sixtisch](#sixtisch) | 16 | 0 | 0 | 0 | 0 | 0 | 16 |
| [tsch](#tsch) | 7 | 0 | 0 | 0 | 0 | 0 | 7 |
| All | 614 | 2 | 0 | 10 | 12 | 0 | 638 |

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
| [33](reports/black-box/33/requirements.csv) | 478 | 507 |
| [34](reports/black-box/34/requirements.csv) | 571 | 596 |
| [35](reports/black-box/35/requirements.csv) | 572 | 597 |
| [37](reports/black-box/37/requirements.csv) | 572 | 597 |
| [39](reports/black-box/39/requirements.csv) | 572 | 597 |
| [41](reports/black-box/41/requirements.csv) | 572 | 597 |
| [44](reports/black-box/44/requirements.csv) | 572 | 597 |
| [45](reports/black-box/45/requirements.csv) | 580 | 604 |
| [48](reports/black-box/48/requirements.csv) | 582 | 606 |
| [52](reports/black-box/52/requirements.csv) | 581 | 606 |
| [53](reports/black-box/53/requirements.csv) | 581 | 606 |
| [54](reports/black-box/54/requirements.csv) | 581 | 606 |
| [55](reports/black-box/55/requirements.csv) | 581 | 606 |
| [56](reports/black-box/56/requirements.csv) | 581 | 606 |
| [57](reports/black-box/57/requirements.csv) | 581 | 610 |
| [58](reports/black-box/58/requirements.csv) | 583 | 610 |
| [59](reports/black-box/59/requirements.csv) | 583 | 610 |
| [60](reports/black-box/60/requirements.csv) | 583 | 610 |
| [61](reports/black-box/61/requirements.csv) | 583 | 610 |
| [62](reports/black-box/62/requirements.csv) | 593 | 620 |
| [63](reports/black-box/63/requirements.csv) | 593 | 620 |
| [64](reports/black-box/64/requirements.csv) | 593 | 620 |
| [66](reports/black-box/66/requirements.csv) | 596 | 620 |
| [67](reports/black-box/67/requirements.csv) | 600 | 624 |
| [68](reports/black-box/68/requirements.csv) | 606 | 630 |
| [69](reports/black-box/69/requirements.csv) | 607 | 631 |
| [70](reports/black-box/70/requirements.csv) | 608 | 632 |
| [71](reports/black-box/71/requirements.csv) | 611 | 635 |
| [72](reports/black-box/72/requirements.csv) | 614 | 638 |
| Current | 614 | 638 |

**Gained since the last snapshot** — none.

**Lost since the last snapshot** — none.

## Evidence by requirement

Each link opens the test. Search its claim ID in the register for the exact check. A gap names the source for its classification.

### ble54

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| BLE54-ADV | Vol 6 Part B 2.1 | LE 1M advertising packet format and Access Address | [gk-K-adv](../tests/unit/BlePacket.test) |
| BLE54-CHANNELS | Vol 6 Part B Table 1.3 | Map physical indices to channel centers | [ble-map](../tests/unit/BleChannelMap.test) |
| BLE54-CSA1 | Vol 6 Part B 4.5.8.2 | Channel Selection Algorithm #1 with remapping | [ble-map](../tests/unit/BleChannelMap.test), [ble-csa1-pairs](../tests/unit/BleTwoChannelSelection.test) |
| BLE54-CSA2 | Vol 6 Part B 4.5.8.3 | Event channel calculation for Channel Selection Algorithm #2 | [gk-K-csa2](../tests/unit/BlePacket.test) |
| BLE54-SCAN-REQUEST-LAYOUT | Vol 6 Part B §2.3.2.1 and Figure 2.10 | Legacy SCAN_REQ payload format | [lr-radio-ble-scan-request-layout](../tests/unit/BlePeerPackets.test) |
| BLE54-SCAN-RESPONSE-LAYOUT | Vol 6 Part B §2.3.2.2 and Figure 2.11 | Legacy SCAN_RSP payload format | [lr-radio-ble-scan-response-layout](../tests/unit/BlePeerPackets.test) |
| BLE54-CONNECT-LAYOUT | Vol 6 Part B §2.3.3.1 and Figures 2.12 and 2.13 | CONNECT_IND legacy addresses and LLData layout | [lr-radio-ble-connect-layout](../tests/unit/BlePeerPackets.test) |
| BLE54-CONN-INTERVAL-RANGE | Vol 6 Part B §4.5.1 | BLE ACL connection interval range | [lr-radio-ble-conn-interval-range](../tests/unit/BlePeerPackets.test) |
| BLE54-CONN-TIMEOUT-RANGE | Vol 6 Part B §4.5.2 | BLE ACL supervision timeout range | [lr-radio-ble-conn-timeout-range](../tests/unit/BlePeerPackets.test) |
| BLE54-CONN-TIMEOUT-RATIO | Vol 6 Part B §4.5.2 | BLE ACL supervision timeout strict inequality | [lr-radio-ble-conn-timeout-ratio](../tests/unit/BlePeerPackets.test) |
| BLE54-CONN-HOP-RANGE | Vol 6 Part B §2.3.3.1 | CONNECT_IND hop increment range | [lr-radio-ble-conn-hop-range](../tests/unit/BlePeerPackets.test) |
| BLE54-CONN-MAP-MINIMUM | Vol 6 Part B §§2.3.3.1 and 4.5.8.1 | Minimum used channels in the ACL map | [lr-radio-ble-conn-map-minimum](../tests/unit/BlePeerPackets.test) |
| BLE54-PACKET-CRC | Vol 6 Part B §3.1.1 | 24-bit BLE CRC initialization and validation | [lr-radio-ble-packet-crc](../tests/unit/BlePeerPackets.test) |
| BLE54-ACL-DATA-HEADER | Vol 6 Part B §§2.4 and 2.4.1 | ACL empty and continuation PDU header | [lr-radio-ble-acl-data-header](../tests/unit/BlePeerPackets.test) |
| BLE54-ENHANCED-RTX | Vol 3 Part A §§3.4.3, 4.25–4.28, 6.2 and 7.11 | Response timers for enhanced credit setup and reconfiguration | [campaign-ble-pending-link-loss](../tests/check-radio-standards.py) |
| BLE54-DISCONNECT | Vol 3 Part A §§4.1, 4.6 and 4.7 | Respond to recognized and unknown channel identifiers in disconnect requests | [campaign-ble-disconnect-pairs](../tests/check-radio-standards.py), [campaign-ble-invalid-disconnect](../tests/check-radio-standards.py) |

### ieee80211-2024

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| S1G-RAW-GROUP | §9.4.2.190 Figure 9-775 and §10.23.5.1 | Restricted access group membership by page and inclusive AID range | [campaign-halow-adjacent-raw](../tests/check-radio-standards.py) |

### ieee802154

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| IEEE802154-ACCESS-1 | 6.3.2.1 | Initialize attempt-local backoff state | [gk-I-attempt](../tests/module/Ieee802154Discovery_1.test) |
| IEEE802154-ACCESS-2 | 6.6.1 | Nonperiodic-beacon transmission follows successful unslotted access | [gk-I-beacon-access](../tests/module/Ieee802154Discovery_1.test) |
| IEEE802154-ACCESS-3 | 6.3.1 | Interframe spacing depends on the preceding MPDU length | [radio-105](../tests/unit/Ieee802154ExchangeTiming_1.test) |
| IEEE802154-ACK-1 | 6.6.3.1 | Broadcast and group-addressed frames do not request ACK | [radio-007](../tests/protocol/ieee802154/Ieee802154Broadcast.test) |
| IEEE802154-ACK-2 | 6.6.3.2 | AR-clear frames receive no ACK | [radio-048](../tests/protocol/ieee802154/Ieee802154UnslottedAccess.test) |
| IEEE802154-ACK-3 | 6.6.3.3 | Outside-CAP ACK start is measured from the received last symbol | [gk-I-ack-timing](../tests/protocol/ieee802154/Ieee802154DataAck.test) |
| IEEE802154-ACK-4 | 6.6.3.4 | Direct retransmissions retain the DSN | [lowpan-092](../tests/module/LowpanNativeRetry.test), [lowpan-094](../tests/module/LowpanNativeRetryExhaustion.test), [radio-010](../tests/protocol/ieee802154/Ieee802154DataAck.test), [radio-018](../tests/protocol/ieee802154/Ieee802154GtsData.test), [radio-025](../tests/protocol/ieee802154/Ieee802154PanConflict.test), [radio-031](../tests/protocol/ieee802154/Ieee802154SequenceWrap.test), [radio-043](../tests/protocol/ieee802154/Ieee802154SlottedRetry.test), [radio-147](../tests/validation/ieee802154/check_slotted_capture.py) |
| IEEE802154-ACK-5 | 6.6.3.4 | Failed indirect transmission waits for a new poll | [gk-I-poll-retry](../tests/protocol/ieee802154/Ieee802154Indirect.test) |
| IEEE802154-ADDRESS-1 | 7.1 | Device extended identity uses EUI-64 | [gk-I-identity](../tests/protocol/ieee802154/Ieee802154PhyPib.test) |
| IEEE802154-ADDRESS-2 | 4.5.1 | Address octets are transmitted from rightmost to leftmost | [radio-048](../tests/protocol/ieee802154/Ieee802154UnslottedAccess.test), [radio-legacy-pan](../tests/unit/Ieee802154FrameWire_1.test) |
| IEEE802154-GTS-1 | 10.25.1, 10.25.2, 10.25.3 | Allocation is coordinator-owned and advertised in beacons | [gk-I-grants](../tests/protocol/ieee802154/Ieee802154GtsDeallocation.test) |
| IEEE802154-GTS-2 | 10.25.4 | GTS DATA and ACK/IFS fit in the matching reserved interval | [radio-018](../tests/protocol/ieee802154/Ieee802154GtsData.test) |
| IEEE802154-GTS-3 | 10.25.5, 10.25.6, figure 10-167 | Removal, relocation and descriptor persistence follow the initiating party | [gk-I-removal](../tests/protocol/ieee802154/Ieee802154GtsDeallocation.test) |
| IEEE802154-GTS-4 | 10.25.7, table 10-121 | Inactivity expiry uses the BO-dependent bound and observable evidence | [radio-020](../tests/protocol/ieee802154/Ieee802154GtsExpiry.test) |
| IEEE802154-GTS-5 | 8.3.5, 10.25.4 and Table 8-31 | FRAME_TOO_LONG when a transaction cannot fit the CAP or GTS | [gk-I-slot-limit](../tests/protocol/ieee802154/Ieee802154GtsDeallocation.test) |
| IEEE802154-PHY-1 | 11.2.8 | CCA Mode 1 detects energy above its threshold | [gk-I-threshold](../tests/module/Ieee802154Measurements_1.test) |
| IEEE802154-PHY-10 | 11.2.3 | RX-to-TX turnaround is bounded | [gk-I-ack-timing](../tests/protocol/ieee802154/Ieee802154DataAck.test) |
| IEEE802154-PHY-11 | 11.2.6 | ED zero identifies sufficiently low power | [gk-I-ed-zero](../tests/module/Ieee802154Measurements_1.test) |
| IEEE802154-PHY-12 | 11.2.6 | ED spans at least 40 dB with linear decibel mapping | [gk-I-ed-scale](../tests/module/Ieee802154Measurements_1.test) |
| IEEE802154-PHY-13 | 11.2.7 | LQI is measured for every received packet | [gk-I-lqi](../tests/module/Ieee802154Measurements_1.test) |
| IEEE802154-PHY-14 | 11.1.3.3 | 2450 MHz channels use the specified center frequencies | [gk-I-channel](../tests/module/Ieee802154Measurements_1.test) |
| IEEE802154-PHY-15 | 11.1.3.1 | Supported PHY channels include those allowed in the operating region | [gk-I-channel](../tests/module/Ieee802154Measurements_1.test) |
| IEEE802154-PHY-2 | 11.2.8 | A CCA request during PPDU reception reports busy | [gk-I-ppdu-busy](../tests/module/Ieee802154Measurements_1.test) |
| IEEE802154-PHY-3 | 11.2.8 | CCA observes for phyCcaDuration | [gk-I-cca-duration](../tests/module/Ieee802154Measurements_1.test) |
| IEEE802154-PHY-4 | 11.2.6 | ED averages over the selected measurement interval | [gk-I-ed-window](../tests/module/Ieee802154Measurements_1.test) |
| IEEE802154-PHY-5 | 11.2.7 | LQI uses at least eight values | [gk-I-lqi](../tests/module/Ieee802154Measurements_1.test) |
| IEEE802154-PHY-6 | 13.1.2.2 | O-QPSK preamble is eight zero symbols | [phy-airtime](../tests/module/Ieee802154ExternalPhy_1.test) |
| IEEE802154-PHY-7 | 13.1.3.2 | PHR length counts the complete PSDU | [phy-airtime](../tests/module/Ieee802154ExternalPhy_1.test) |
| IEEE802154-PHY-8 | 13.2.2 | 2450 MHz O-QPSK operates at 250 kbit/s | [phy-airtime](../tests/module/Ieee802154ExternalPhy_1.test) |
| IEEE802154-PHY-9 | 11.2.2 | TX-to-RX readiness is bounded by turnaround | [gk-I-turnaround](../tests/protocol/ieee802154/Ieee802154DataAck.test) |
| IEEE802154-PIB-1 | 8.4.3.1 | Dagger-marked MAC attributes are read-only to the upper layer | [gk-I-readonly](../tests/protocol/ieee802154/Ieee802154PhyPib.test) |
| IEEE802154-PIB-2 | table 8-9 | Unknown PIB reads return unsupported attribute | [gk-I-unknown](../tests/protocol/ieee802154/Ieee802154PhyPib.test) |
| IEEE802154-PIB-3 | table 8-12 | Reset can preserve or restore MAC PIB values | [radio-112](../tests/unit/Ieee802154MacPib_1.test) |
| IEEE802154-PIB-4 | 12.3.1 | PHY PIB read-only markers restrict upper writes | [gk-I-readonly](../tests/protocol/ieee802154/Ieee802154PhyPib.test) |
| IEEE802154-PIB-5 | table 8-11 | Read-only writes report READ_ONLY | [gk-I-readonly](../tests/protocol/ieee802154/Ieee802154PhyPib.test) |
| IEEE802154-PIB-6 | table 8-11 | Unknown writes report UNSUPPORTED_ATTRIBUTE | [gk-I-unknown](../tests/protocol/ieee802154/Ieee802154PhyPib.test) |
| IEEE802154-PIB-7 | table 8-11 | Out-of-range writes report INVALID_PARAMETER | [radio-112](../tests/unit/Ieee802154MacPib_1.test) |
| IEEE802154-PIB-8 | table 8-11 | Invalid hierarchical indices have a distinct status | **unsupported** — The MLME-SET binding in src/miot/linklayer/ieee802154/Ieee802154MacGetRequest.h has a name and a whole value. It exposes no hierarchical index to take out of range for Table 8-11. A misspelled attribute tests a different error. |
| IEEE802154-PIB-9 | table 8-13 | Reset success is reported on completion | [gk-I-reset](../tests/protocol/ieee802154/Ieee802154PhyPib.test) |
| IEEE802154-RECEIVE-1 | 6.6.2 | An incorrect FCS causes discard | [lowpan-filter](../tests/module/LowpanNativeReceive.test) |
| IEEE802154-RECEIVE-10 | 6.6.2 | PAN coordinators accept matching source-only data | [gk-I-source-only](../tests/protocol/ieee802154/Ieee802154ReceiveSecurity.test) |
| IEEE802154-RECEIVE-11 | 6.6.2 | An omitted source PAN can be inferred from destination PAN | [gk-I-ack-indication](../tests/protocol/ieee802154/Ieee802154DataAck.test) |
| IEEE802154-RECEIVE-12 | 6.6.2 | Idle receiver control is restored after a transceiver task | [gk-I-rx-idle](../tests/protocol/ieee802154/Ieee802154ReceiveSecurity.test) |
| IEEE802154-RECEIVE-13 | 10.23.1 | Promiscuous entry enables reception | [gk-I-monitor-policy](../tests/protocol/ieee802154/Ieee802154ReceiveSecurity.test) |
| IEEE802154-RECEIVE-14 | 10.23.1 | Promiscuous indications contain MAC header plus payload | [gk-I-monitor-data](../tests/protocol/ieee802154/Ieee802154ReceiveSecurity.test) |
| IEEE802154-RECEIVE-15 | 10.23.1 | Promiscuous exit restores the idle receiver policy | [gk-I-monitor-policy](../tests/protocol/ieee802154/Ieee802154ReceiveSecurity.test) |
| IEEE802154-RECEIVE-16 | table 10-114 | Promiscuous mode accepts received frames for monitor delivery | [gk-I-monitor-data](../tests/protocol/ieee802154/Ieee802154ReceiveSecurity.test) |
| IEEE802154-RECEIVE-2 | 6.6.2 | A present destination PAN must match or be broadcast | [lowpan-filter](../tests/module/LowpanNativeReceive.test) |
| IEEE802154-RECEIVE-3 | 6.6.2 | Valid legacy unicast AR frames require immediate ACK | [gk-I-immediate](../tests/protocol/ieee802154/Ieee802154DataAck.test) |
| IEEE802154-RECEIVE-4 | 6.6.2 | Data delivery requires successful incoming security processing | [gk-I-incoming-security](../tests/protocol/ieee802154/Ieee802154ReceiveSecurity.test) |
| IEEE802154-RECEIVE-5 | 6.6.2 | Reserved frame types fail filtering | [gk-I-reserved-filter](../tests/protocol/ieee802154/Ieee802154ReceiveSecurity.test) |
| IEEE802154-RECEIVE-6 | 6.6.2 | Reserved frame versions fail filtering | [gk-I-reserved-filter](../tests/protocol/ieee802154/Ieee802154ReceiveSecurity.test) |
| IEEE802154-RECEIVE-7 | 6.6.2 | Short destination acceptance includes local and broadcast addresses | [gk-I-short](../tests/protocol/ieee802154/Ieee802154ReceiveSecurity.test) |
| IEEE802154-RECEIVE-8 | 6.6.2 | Extended destination acceptance includes enabled group addresses | [gk-I-group](../tests/protocol/ieee802154/Ieee802154ReceiveSecurity.test) |
| IEEE802154-RECEIVE-9 | 6.6.2 | Implicit broadcast is an explicit receive predicate | [gk-I-source-only](../tests/protocol/ieee802154/Ieee802154ReceiveSecurity.test) |
| IEEE802154-SCAN-1 | 6.4.1.1 | All devices support passive scan | [radio-041](../tests/protocol/ieee802154/Ieee802154SlottedManagementBoundary.test) |
| IEEE802154-SCAN-2 | 6.4.1.1 | Scan visits channels in ascending order | [gk-I-scan](../tests/module/Ieee802154Discovery_1.test) |
| IEEE802154-SECURITY-1 | 9.2.2 | Security level zero returns the outgoing frame unchanged | [gk-I-zero-security](../tests/protocol/ieee802154/Ieee802154DataAck.test) |
| IEEE802154-SECURITY-2 | 9.2.2 | A nonzero outgoing security request fails when security is disabled | [gk-I-security-disabled](../tests/protocol/ieee802154/Ieee802154Admission.test) |
| IEEE802154-SECURITY-3 | 9.2.4 | Incoming secured version zero reports unsupported legacy security | [gk-I-incoming-security](../tests/protocol/ieee802154/Ieee802154ReceiveSecurity.test) |
| IEEE802154-SECURITY-4 | 9.2.4 | Incoming nonlegacy secured frames fail when security is disabled | [gk-I-incoming-security](../tests/protocol/ieee802154/Ieee802154ReceiveSecurity.test) |
| IEEE802154-SECURITY-5 | 9.2.5 | Unsecured input succeeds when security is disabled | [gk-I-unsecured](../tests/protocol/ieee802154/Ieee802154ReceiveSecurity.test) |
| IEEE802154-SEQUENCE-1 | 6.6.1 | Sequence allocation is device-wide | [radio-031](../tests/protocol/ieee802154/Ieee802154SequenceWrap.test) |
| IEEE802154-SEQUENCE-2 | 6.6.1 | Sequence counters wrap at their representable maximum | [radio-031](../tests/protocol/ieee802154/Ieee802154SequenceWrap.test) |
| IEEE802154-SERVICE-1 | table 8-31 | Oversize MPDUs fail before transmission | [gk-I-oversize](../tests/protocol/ieee802154/Ieee802154Admission.test) |
| IEEE802154-SERVICE-2 | table 8-31 | Legacy data cannot omit both addresses | [gk-I-addresses](../tests/protocol/ieee802154/Ieee802154Admission.test) |
| IEEE802154-SERVICE-3 | table 8-31 | Direct retry exhaustion reports NO_ACK | [radio-010](../tests/protocol/ieee802154/Ieee802154DataAck.test), [radio-043](../tests/protocol/ieee802154/Ieee802154SlottedRetry.test) |
| IEEE802154-SERVICE-4 | 8.3.5, Table 8-31 | Direct access exhaustion reports CHANNEL_ACCESS_FAILURE | [radio-047](../tests/protocol/ieee802154/Ieee802154UnslottedAccess.test) |
| IEEE802154-SERVICE-5 | table 8-32 | Indications expose received DSN when present | [gk-I-ack-indication](../tests/protocol/ieee802154/Ieee802154DataAck.test) |
| IEEE802154-SERVICE-6 | table 8-32 | AckSent indicates an ACK actually sent | [gk-I-ack-indication](../tests/protocol/ieee802154/Ieee802154DataAck.test) |
| IEEE802154-SERVICE-7 | 8.3.3 and table 8-32 | O-QPSK service DataRate uses the default selector | [gk-I-rate](../tests/protocol/ieee802154/Ieee802154PhyPib.test) |
| IEEE802154-SERVICE-8 | table 8-5 | Incoming security errors generate a communication-status indication | [gk-I-incoming-security](../tests/protocol/ieee802154/Ieee802154ReceiveSecurity.test) |
| IEEE802154-SERVICE-9 | 8.2.2 | Unsupported or out-of-range MLME request parameters report INVALID_PARAMETER | [gk-I-retry-limit](../tests/protocol/ieee802154/Ieee802154PhyPib.test) |
| IEEE802154-SUPERFRAME-1 | 10.2.1, 10.2.2.1 | BO and SO define the beacon interval and active duration | [radio-005](../tests/protocol/ieee802154/Ieee802154BeaconSchedule.test), [radio-042](../tests/protocol/ieee802154/Ieee802154SlottedPriority.test), [radio-044](../tests/protocol/ieee802154/Ieee802154SlottedRetry.test), [radio-115](../tests/unit/Ieee802154SuperframeTiming_1.test) |
| IEEE802154-SUPERFRAME-2 | 10.2.2.5, 10.2.2.6, table 10-1 | START updates the configuration and observes the special BO/SO cases | [gk-I-start](../tests/protocol/ieee802154/Ieee802154BeaconReconfiguration.test) |
| IEEE802154-SUPERFRAME-3 | 10.2.3.2, figure 10-3 | Coordinator realignment uses an old-configuration beacon and broadcast command before activation | [gk-I-realignment](../tests/protocol/ieee802154/Ieee802154BeaconReconfiguration.test) |
| IEEE802154-SUPERFRAME-4 | 10.2.4, 10.2.6, 10.2.7 | Beacon tracking uses the local clock and reports synchronization loss | [gk-I-tracking-loss](../tests/protocol/ieee802154/Ieee802154BeaconReconfiguration.test) |
| IEEE802154-SUPERFRAME-5 | 6.5.3, table 8-36, 10.2.4, 10.2.6 | Beacon timestamps use the specified common symbol boundary | [radio-003](../tests/protocol/ieee802154/Ieee802154BeaconClock.test) |
| IEEE802154-SUPERFRAME-6 | 10.11, figure 10-127 | Slotted access uses a beacon-aligned grid and two-clear-CCA contention window | [radio-033](../tests/protocol/ieee802154/Ieee802154SlottedBusy.test), [radio-136](../tests/module/Ieee802154SlottedAccess_1.test) |
| IEEE802154-SUPERFRAME-7 | 10.2.2.2, 10.11 | CAP-fit deferral distinguishes remaining backoff from an exchange that cannot fit | [radio-046](../tests/protocol/ieee802154/Ieee802154SlottedTooLong.test), [slotted-draw](../tests/module/Ieee802154SlottedDeferral_1.test), [slotted-time](../tests/module/Ieee802154SlottedDeferral_1.test) |
| IEEE802154-WIRE-1 | 7.2.2.6 | Legacy same-PAN dual addressing omits the source PAN | [radio-048](../tests/protocol/ieee802154/Ieee802154UnslottedAccess.test), [radio-legacy-pan](../tests/unit/Ieee802154FrameWire_1.test) |
| IEEE802154-WIRE-10 | 7.2.2.11 | Legacy source omission implies a present destination | [gk-I-addresses](../tests/protocol/ieee802154/Ieee802154Admission.test) |
| IEEE802154-WIRE-11 | table 7-3 | Legacy destination omission implies a present source | [gk-I-addresses](../tests/protocol/ieee802154/Ieee802154Admission.test) |
| IEEE802154-WIRE-12 | 7.2.2.3 | Security control and auxiliary-header presence are related | [radio-unsecured](../tests/unit/Ieee802154UnsecuredData.test) |
| IEEE802154-WIRE-13 | 7.2.11 | FCS covers MAC header and payload | [radio-048](../tests/protocol/ieee802154/Ieee802154UnslottedAccess.test), [ieee-ack-fcs-matrix](../tests/unit/Ieee802154AckFields.test) |
| IEEE802154-WIRE-14 | 7.2.11 | Two-octet FCS uses the specified polynomial division | [lowpan-092](../tests/module/LowpanNativeRetry.test), [lowpan-094](../tests/module/LowpanNativeRetryExhaustion.test), [radio-048](../tests/protocol/ieee802154/Ieee802154UnslottedAccess.test), [radio-145](../tests/validation/ieee802154/check_captures.py), [radio-ack-fcs](../tests/unit/Ieee802154Fcs_1.test), [lr-wire-ack](../tests/unit/PeerHeaders.test) |
| IEEE802154-WIRE-15 | 7.3.3, figure 7-15 | Immediate ACK FCF contains only its permitted fields | [gk-I-immediate](../tests/protocol/ieee802154/Ieee802154DataAck.test) |
| IEEE802154-WIRE-16 | 7.2.2.4 | Frame Pending is clear outside its specified mechanisms | [gk-I-immediate](../tests/protocol/ieee802154/Ieee802154DataAck.test) |
| IEEE802154-WIRE-17 | 4.6 | Reserved fields are zero on transmission and ignored on reception | [gk-I-reserved-bit](../tests/protocol/ieee802154/Ieee802154ReceiveSecurity.test) |
| IEEE802154-WIRE-2 | 7.2.2.6 | Legacy different-PAN dual addressing includes both PAN IDs | [radio-legacy-pan](../tests/unit/Ieee802154FrameWire_1.test) |
| IEEE802154-WIRE-3 | 7.2.2.6 | Legacy single addressing includes its PAN without compression | [radio-legacy-pan](../tests/unit/Ieee802154FrameWire_1.test) |
| IEEE802154-WIRE-4 | 7.3.3 | Immediate ACKs have the Figure 7-15 layout | [lowpan-043](../tests/unit/LowpanNativeFrame.test), [radio-145](../tests/validation/ieee802154/check_captures.py), [lr-wire-ack](../tests/unit/PeerHeaders.test) |
| IEEE802154-WIRE-5 | 7.3.2.3 | A data payload preserves the supplied octets | [radio-014](../tests/protocol/ieee802154/Ieee802154EnhancedData.test), [radio-048](../tests/protocol/ieee802154/Ieee802154UnslottedAccess.test), [radio-130](../tests/module/Ieee802154NativeGate_1.test) |
| IEEE802154-WIRE-6 | 8.3.4, Table 8-29 | LegacyTx selects version 1 data | [radio-048](../tests/protocol/ieee802154/Ieee802154UnslottedAccess.test) |
| IEEE802154-WIRE-7 | 7.2.2.7 | Legacy frames cannot suppress their sequence number | [radio-048](../tests/protocol/ieee802154/Ieee802154UnslottedAccess.test) |
| IEEE802154-WIRE-8 | 7.2.2.8 | Legacy frames cannot advertise IEs | [radio-048](../tests/protocol/ieee802154/Ieee802154UnslottedAccess.test) |
| IEEE802154-WIRE-9 | 7.2.2.9 | Destination addressing mode must not be reserved | [radio-048](../tests/protocol/ieee802154/Ieee802154UnslottedAccess.test) |

### lorawan104

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| LORA104-ACK | 4.3.1.2 | Acknowledging a confirmed message | [gk-K-ack](../tests/validation/lorawan/check_uplinks.py) |
| LORA104-ADR | 4.3.1.1 | Adaptive data rate and acknowledgement requests | [gk-K-adr](../tests/validation/lorawan/check_uplinks.py) |
| LORA104-COUNTER | 4.3.1.5 | Frame counter fields and continuity | [gk-K-counter](../tests/validation/lorawan/check_uplinks.py) |
| LORA104-FOPTS | 4.3.1.6 | Frame options length and position | [lora-fopts](../tests/unit/LoRaWanFrameOptions.test), [lora-port-matrix](../tests/unit/LoRaWanOptionLengths.test) |
| LORA104-PORT | 4.3.2 | Port field for a nonempty application payload | [lora-fopts](../tests/unit/LoRaWanFrameOptions.test), [lora-port-matrix](../tests/unit/LoRaWanOptionLengths.test) |
| LORA104-JOIN-REQUEST-LAYOUT | §§1.1, 4.2.1 and 6.2.5 | Join-Request header and little-endian payload | [lr-radio-lora-join-request-layout](../tests/unit/LoRaWanPeerPackets.test) |
| LORA104-DATA-FTYPE | §§4.2, 4.2.1 and 4.2.2 | LoRaWAN R1 data frame type and direction | [lr-radio-lora-data-ftype](../tests/unit/LoRaWanPeerPackets.test) |
| LORA104-FHDR-ONLY | §§4.3 and 4.3.1 | Data frame with only FHDR | [lr-radio-lora-fhdr-only](../tests/unit/LoRaWanPeerPackets.test) |
| LORA104-FCTRL-LAYOUT | §4.3.1 Tables 7 and 8 | Direction-specific FCtrl bit layout | [lr-radio-lora-fctrl-layout](../tests/unit/LoRaWanPeerPackets.test) |
| LORA104-COMMAND-LOCATION | §§4.3.1.6 and 4.3.2 | Exclusion of simultaneous downlink command locations | [lr-radio-lora-command-location](../tests/unit/LoRaWanPeerPackets.test), [lora-port-matrix](../tests/unit/LoRaWanOptionLengths.test) |
| LORA104-RXTIMING-COMMAND | §5.7 Tables 43–45 | RXTimingSetupReq interpretation and answer body | [lr-radio-lora-rxtiming-command](../tests/unit/LoRaWanPeerPackets.test) |

### lwm2m122

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| LWM2M122-REGISTER | Core §6.2.1 and Transport §6.4.3 | The UDP client registers by POST to /rd with version 1.2, lifetime, binding and object links. | [lr-lwm-register](../tests/protocol/coap/Lwm2mPeers.test) |
| LWM2M122-CREATED | Transport §§6.4.3 and 6.7 | The server acknowledges registration with Created and returns a location. | [lr-lwm-created](../tests/protocol/coap/Lwm2mPeers.test) |
| LWM2M122-UPDATE | Core §6.2.2 and Transport §6.4.3 | The client posts a registration update to the location assigned by the manager. | [lr-lwm-update](../tests/protocol/coap/Lwm2mPeers.test) |
| LWM2M122-READ | Core §6.3.1 and Transport §§6.4.4 and 6.8.1 | The server issues GET for two individually addressed Device resources. | [lr-lwm-read](../tests/protocol/coap/Lwm2mPeers.test) |
| LWM2M122-CONTENT | Transport §§6.4.4 and 6.7 and RFC 7252 §§4.2 and 5.3.1 | A Read of an available resource returns matching Content. | [lr-lwm-content](../tests/protocol/coap/Lwm2mPeers.test) |
| LWM2M122-ABSENT | Transport §§6.4.4 and 6.7 and RFC 7252 §§4.2 and 5.3.1 | A Read of an absent resource returns matching Not Found. | [lr-lwm-absent](../tests/protocol/coap/Lwm2mPeers.test) |
| LWM2M122-SENML-CBOR | Core §7.5.7 and RFC 8428 §§4.3 and 6 | SenML CBOR basic value labels and types | [lwm-senml-labels](../tests/unit/Lwm2mSenmlValues.test) |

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
| MQTTSN12-WIRE | 5.1–5.3 | Message length encoding | [mqtt-120](../tests/protocol/mqttsn/MqttSnWireFormat.test), [mqttsn-length-maximum](../tests/unit/MqttSnExtendedLength.test) |

### mqtt311

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| MQTT-1.5.3-1 | 1.5.3 | UTF-8 validity and closure | [gk-H-utf-close](../tests/protocol/mqtt/Mqtt311Admission.test) |
| MQTT-1.5.3-2 | 1.5.3 | Null character rejection | [gk-H-utf-close](../tests/protocol/mqtt/Mqtt311Admission.test) |
| MQTT-1.5.3-3 | 1.5.3 | Preserving the byte order mark as data | [mqtt311-topic-bytes](../tests/unit/Mqtt311TopicBytes.test) |
| MQTT-2.2.2-1 | 2.2.2 | Required fixed-header flag values | [gk-H-flags](../tests/unit/Mqtt311Fields.test) |
| MQTT-2.2.2-2 | 2.2.2 | Closure on illegal flag patterns | [mqtt-024](../tests/protocol/mqtt/MqttFailureHandling.test) |
| MQTT-2.3.1-1 | 2.3.1 | Nonzero 16-bit packet identifiers | [mqtt-025](../tests/protocol/mqtt/MqttIdentifierExhaustion.test), [mqtt-031](../tests/protocol/mqtt/MqttQos1.test), [mqtt-032](../tests/protocol/mqtt/MqttQos2.test) |
| MQTT-2.3.1-2 | 2.3.1 | Unused identifier for each new request | [mqtt-025](../tests/protocol/mqtt/MqttIdentifierExhaustion.test) |
| MQTT-2.3.1-3 | 2.3.1 | Stable identifier on client retries | [mqtt-025](../tests/protocol/mqtt/MqttIdentifierExhaustion.test) |
| MQTT-2.3.1-4 | 2.3.1 | Server publication identifier rules | [mqtt-019](../tests/protocol/mqtt/MqttBrokerRecovery.test) |
| MQTT-2.3.1-5 | 2.3.1 | No identifier for QoS 0 | [gk-H-qos-zero](../tests/unit/Mqtt311Fields.test) |
| MQTT-2.3.1-6 | 2.3.1 | Publication identifier in acknowledgements | [mqtt-031](../tests/protocol/mqtt/MqttQos1.test), [mqtt-032](../tests/protocol/mqtt/MqttQos2.test) |
| MQTT-2.3.1-7 | 2.3.1 | Subscription change identifiers in replies | [mqtt-036](../tests/protocol/mqtt/MqttRouting.test) |
| MQTT-3.1.0-1 | 3.1.0 | First client packet is CONNECT | [gk-H-client-connect](../tests/protocol/mqtt/Mqtt311ClientStream.test) |
| MQTT-3.1.0-2 | 3.1.0 | Repeated CONNECT on one connection | [gk-H-repeat](../tests/protocol/mqtt/Mqtt311Admission.test) |
| MQTT-3.1.2-1 | 3.1.2 | Handling an unknown protocol name | [gk-H-name](../tests/protocol/mqtt/Mqtt311Admission.test) |
| MQTT-3.1.2-10 | 3.1.2 | Will removal after publication or disconnect | [gk-H-cancel](../tests/protocol/mqtt/Mqtt311SessionState.test) |
| MQTT-3.1.2-11 | 3.1.2 | Unused Will fields when disabled | [gk-H-no-will](../tests/unit/Mqtt311Fields.test) |
| MQTT-3.1.2-12 | 3.1.2 | No Will publication when disabled | [gk-H-cancel](../tests/protocol/mqtt/Mqtt311SessionState.test) |
| MQTT-3.1.2-13 | 3.1.2 | Zero QoS when Will disabled | [gk-H-no-will](../tests/unit/Mqtt311Fields.test) |
| MQTT-3.1.2-14 | 3.1.2 | Allowed Will QoS values | [gk-H-will-fields](../tests/unit/Mqtt311Fields.test) |
| MQTT-3.1.2-15 | 3.1.2 | Cleared retain flag when Will disabled | [gk-H-no-will](../tests/unit/Mqtt311Fields.test) |
| MQTT-3.1.2-16 | 3.1.2 | Non-retained Will publication | [gk-H-will-live](../tests/protocol/mqtt/Mqtt311SessionState.test) |
| MQTT-3.1.2-17 | 3.1.2 | Retained Will publication | [gk-H-will-retain](../tests/protocol/mqtt/Mqtt311SessionState.test) |
| MQTT-3.1.2-18 | 3.1.2 | No username when flag cleared | [gk-H-credentials](../tests/unit/Mqtt311Fields.test) |
| MQTT-3.1.2-19 | 3.1.2 | Username present when flag set | [gk-H-credentials](../tests/unit/Mqtt311Fields.test) |
| MQTT-3.1.2-2 | 3.1.2 | Refusing an unsupported protocol level | [gk-H-refusal](../tests/protocol/mqtt/Mqtt311Admission.test) |
| MQTT-3.1.2-20 | 3.1.2 | No password when flag cleared | [gk-H-credentials](../tests/unit/Mqtt311Fields.test) |
| MQTT-3.1.2-21 | 3.1.2 | Password present when flag set | [gk-H-credentials](../tests/unit/Mqtt311Fields.test) |
| MQTT-3.1.2-22 | 3.1.2 | Password flag requires username flag | [gk-H-credentials](../tests/unit/Mqtt311Fields.test) |
| MQTT-3.1.2-23 | 3.1.2 | Client keepalive transmission deadline | [gk-H-first-ping](../tests/protocol/mqtt/Mqtt311FirstPing.test), [gk-H-pings](../tests/protocol/mqtt/Mqtt311ClientStream.test) |
| MQTT-3.1.2-24 | 3.1.2 | Server disconnect after 1.5 keepalive intervals | [mqtt-017](../tests/protocol/mqtt/MqttBrokerLiveness.test) |
| MQTT-3.1.2-3 | 3.1.2 | Checking the CONNECT reserved bit | [gk-H-malformed](../tests/protocol/mqtt/Mqtt311Admission.test) |
| MQTT-3.1.2-4 | 3.1.2 | Resuming an existing persistent session | [gk-H-resume](../tests/protocol/mqtt/Mqtt311SessionState.test) |
| MQTT-3.1.2-5 | 3.1.2 | Queueing QoS 1 and 2 for offline persistent subscribers | [mqtt-037](../tests/protocol/mqtt/MqttSession.test) |
| MQTT-3.1.2-6 | 3.1.2 | State lifetime for clean sessions | [gk-H-clean](../tests/protocol/mqtt/Mqtt311SessionState.test) |
| MQTT-3.1.2-8 | 3.1.2 | Will storage and publication on connection loss | [mqtt-030](../tests/protocol/mqtt/MqttPartitionWill.test), [mqtt-038](../tests/protocol/mqtt/MqttWill.test) |
| MQTT-3.1.2-9 | 3.1.2 | Will fields when enabled | [gk-H-will-fields](../tests/unit/Mqtt311Fields.test) |
| MQTT-3.1.3-1 | 3.1.3 | CONNECT payload field order | [gk-H-will-fields](../tests/unit/Mqtt311Fields.test) |
| MQTT-3.1.3-10 | 3.1.3 | Will topic UTF-8 validity | [gk-H-utf8](../tests/unit/Mqtt311Fields.test) |
| MQTT-3.1.3-11 | 3.1.3 | Username UTF-8 validity | [gk-H-utf8](../tests/unit/Mqtt311Fields.test) |
| MQTT-3.1.3-2 | 3.1.3 | Client identifier as session key | [gk-H-resume](../tests/protocol/mqtt/Mqtt311SessionState.test) |
| MQTT-3.1.3-3 | 3.1.3 | Client identifier appears first | [mqtt-039](../tests/protocol/mqtt/MqttWireFormat.test) |
| MQTT-3.1.3-4 | 3.1.3 | Client identifier UTF-8 validity | [gk-H-utf8](../tests/unit/Mqtt311Fields.test) |
| MQTT-3.1.3-5 | 3.1.3 | Required alphanumeric client identifier range | [gk-H-accept](../tests/protocol/mqtt/Mqtt311Admission.test) |
| MQTT-3.1.3-6 | 3.1.3 | Assignment on permitted empty client identifier | **outside** — Mqtt311Admission.test observes rejection of the empty clean ClientId with code 2. This broker profile does not exercise optional assignment. |
| MQTT-3.1.3-7 | 3.1.3 | Clean session required for empty client identifier | [gk-H-client-connect](../tests/protocol/mqtt/Mqtt311ClientStream.test) |
| MQTT-3.1.3-8 | 3.1.3 | Refusing persistent session with empty identifier | [gk-H-refusal](../tests/protocol/mqtt/Mqtt311Admission.test) |
| MQTT-3.1.3-9 | 3.1.3 | Refusal response for rejected identifier | [gk-H-refusal](../tests/protocol/mqtt/Mqtt311Admission.test) |
| MQTT-3.1.4-1 | 3.1.4 | Close on malformed CONNECT | [gk-H-malformed](../tests/protocol/mqtt/Mqtt311Admission.test) |
| MQTT-3.1.4-2 | 3.1.4 | Takeover of connected client identifier | [gk-H-takeover](../tests/protocol/mqtt/Mqtt311SessionState.test) |
| MQTT-3.1.4-3 | 3.1.4 | Apply clean session choice on acceptance | [gk-H-clean](../tests/protocol/mqtt/Mqtt311SessionState.test) |
| MQTT-3.1.4-4 | 3.1.4 | Acknowledge accepted connection | [gk-H-accept](../tests/protocol/mqtt/Mqtt311Admission.test) |
| MQTT-3.1.4-5 | 3.1.4 | Ignore data following refused CONNECT | [gk-H-refused-tail](../tests/protocol/mqtt/Mqtt311Admission.test) |
| MQTT-3.10.1-1 | 3.10.1 | UNSUBSCRIBE fixed flags | [gk-H-bad-flags](../tests/protocol/mqtt/Mqtt311Admission.test) |
| MQTT-3.10.3-1 | 3.10.3 | UTF-8 in unsubscribe filters | [gk-H-filters](../tests/unit/Mqtt311Fields.test) |
| MQTT-3.10.3-2 | 3.10.3 | Nonempty unsubscribe list | [gk-H-filters](../tests/unit/Mqtt311Fields.test) |
| MQTT-3.10.4-1 | 3.10.4 | Exact comparison of filters for removal | [gk-H-unsubscribe](../tests/protocol/mqtt/Mqtt311Delivery.test) |
| MQTT-3.10.4-2 | 3.10.4 | Stop adding deliveries after removal | [mqtt-036](../tests/protocol/mqtt/MqttRouting.test) |
| MQTT-3.10.4-3 | 3.10.4 | Complete outstanding acknowledged deliveries | [gk-H-inflight](../tests/protocol/mqtt/Mqtt311Delivery.test) |
| MQTT-3.10.4-4 | 3.10.4 | UNSUBACK reply | [mqtt-036](../tests/protocol/mqtt/MqttRouting.test) |
| MQTT-3.10.4-5 | 3.10.4 | UNSUBACK even when nothing matched | [gk-H-unsubscribe](../tests/protocol/mqtt/Mqtt311Delivery.test) |
| MQTT-3.10.4-6 | 3.10.4 | Processing multiple unsubscribe filters | [gk-H-unsubscribe](../tests/protocol/mqtt/Mqtt311Delivery.test) |
| MQTT-3.12.4-1 | 3.12.4 | PINGRESP on PINGREQ | [gk-H-pong](../tests/protocol/mqtt/Mqtt311Admission.test) |
| MQTT-3.14.1-1 | 3.14.1 | DISCONNECT reserved bits | [gk-H-will-retain](../tests/protocol/mqtt/Mqtt311SessionState.test) |
| MQTT-3.14.4-1 | 3.14.4 | Client closes after DISCONNECT | [gk-H-disconnect](../tests/protocol/mqtt/Mqtt311ClientStream.test) |
| MQTT-3.14.4-2 | 3.14.4 | No packets after DISCONNECT | [gk-H-disconnect](../tests/protocol/mqtt/Mqtt311ClientStream.test) |
| MQTT-3.14.4-3 | 3.14.4 | Will cancellation on graceful disconnect | [gk-H-cancel](../tests/protocol/mqtt/Mqtt311SessionState.test) |
| MQTT-3.2.0-1 | 3.2.0 | CONNACK as first server packet | [gk-H-accept](../tests/protocol/mqtt/Mqtt311Admission.test) |
| MQTT-3.2.2-1 | 3.2.2 | No prior session flag with clean session | [mqtt-022](../tests/protocol/mqtt/MqttConnect.test) |
| MQTT-3.2.2-2 | 3.2.2 | Session Present for persisted state | [mqtt-session-present](../tests/protocol/mqtt/MqttBrokerRecovery.test) |
| MQTT-3.2.2-3 | 3.2.2 | No prior session flag when state absent | [mqtt-session-present](../tests/protocol/mqtt/MqttBrokerRecovery.test) |
| MQTT-3.2.2-4 | 3.2.2 | Session Present on refusal | [gk-H-refusal](../tests/protocol/mqtt/Mqtt311Admission.test) |
| MQTT-3.2.2-5 | 3.2.2 | Close after refusal response | [gk-H-refusal](../tests/protocol/mqtt/Mqtt311Admission.test) |
| MQTT-3.2.2-6 | 3.2.2 | Failure without a matching return code | **unsupported** — For a decoded CONNECT the level 4 refusal paths in MqttBroker.cc use Table 3.1 codes 1, 2 or 4. There is no separate failure input for a refusal without a matching code. Malformed CONNECT in Mqtt311Admission.test exercises a different condition. |
| MQTT-3.3.1-1 | 3.3.1 | DUP flag when retrying PUBLISH | [mqtt-019](../tests/protocol/mqtt/MqttBrokerRecovery.test), [mqtt-025](../tests/protocol/mqtt/MqttIdentifierExhaustion.test), [mqtt-033](../tests/protocol/mqtt/MqttQos2PublishRetry.test) |
| MQTT-3.3.1-10 | 3.3.1 | Deleting retained state with empty payload | [mqtt-035](../tests/protocol/mqtt/MqttRetained.test) |
| MQTT-3.3.1-11 | 3.3.1 | No storage for empty retained publication | [gk-H-retained-clear](../tests/protocol/mqtt/Mqtt311Delivery.test) |
| MQTT-3.3.1-12 | 3.3.1 | Leave retained state unchanged on ordinary publication | [gk-H-retained](../tests/protocol/mqtt/Mqtt311Delivery.test) |
| MQTT-3.3.1-2 | 3.3.1 | No DUP flag for QoS 0 | [gk-H-qos-zero](../tests/unit/Mqtt311Fields.test) |
| MQTT-3.3.1-3 | 3.3.1 | Independent DUP handling when forwarding | [gk-H-forward](../tests/protocol/mqtt/Mqtt311Delivery.test) |
| MQTT-3.3.1-4 | 3.3.1 | Invalid QoS bit pair | [gk-H-violations](../tests/protocol/mqtt/Mqtt311Admission.test) |
| MQTT-3.3.1-5 | 3.3.1 | Retained publication storage | [gk-H-retained](../tests/protocol/mqtt/Mqtt311Delivery.test) |
| MQTT-3.3.1-6 | 3.3.1 | Last retained value on subscription | [gk-H-retained](../tests/protocol/mqtt/Mqtt311Delivery.test) |
| MQTT-3.3.1-7 | 3.3.1 | Retained QoS 0 replacement | [gk-H-retained-zero](../tests/protocol/mqtt/Mqtt311Delivery.test) |
| MQTT-3.3.1-8 | 3.3.1 | Retain flag on subscription replay | [mqtt-035](../tests/protocol/mqtt/MqttRetained.test) |
| MQTT-3.3.1-9 | 3.3.1 | Retain flag on live delivery | [mqtt-035](../tests/protocol/mqtt/MqttRetained.test) |
| MQTT-3.3.2-1 | 3.3.2 | Topic name position in PUBLISH | [mqtt311-topic-bytes](../tests/unit/Mqtt311TopicBytes.test) |
| MQTT-3.3.2-2 | 3.3.2 | Wildcards prohibited in topic names | [gk-H-wildcards](../tests/unit/Mqtt311Fields.test) |
| MQTT-3.3.2-3 | 3.3.2 | Delivered topic matches the subscription | [gk-H-forward](../tests/protocol/mqtt/Mqtt311Delivery.test) |
| MQTT-3.3.4-1 | 3.3.4 | Acknowledgement according to publication QoS | [gk-H-client-acks](../tests/protocol/mqtt/Mqtt311ClientStream.test) |
| MQTT-3.3.5-1 | 3.3.5 | Delivery QoS for overlapping subscriptions | [gk-H-overlap](../tests/protocol/mqtt/Mqtt311Delivery.test) |
| MQTT-3.3.5-2 | 3.3.5 | Unauthorized publication handling | **unsupported** — MqttBroker.ned exposes connection credentials but no MQTT 3.1.1 publication authorization policy. Refusing CONNECT does not exercise unauthorized PUBLISH handling. |
| MQTT-3.6.1-1 | 3.6.1 | PUBREL fixed flags | [gk-H-bad-flags](../tests/protocol/mqtt/Mqtt311Admission.test) |
| MQTT-3.8.1-1 | 3.8.1 | SUBSCRIBE fixed flags | [gk-H-bad-flags](../tests/protocol/mqtt/Mqtt311Admission.test) |
| MQTT-3.8.3-1 | 3.8.3 | Filter UTF-8 validity | [gk-H-filters](../tests/unit/Mqtt311Fields.test) |
| MQTT-3.8.3-2 | 3.8.3 | Response when wildcards unsupported | **outside** — The conditional rejection rule applies to servers without wildcard support. Mqtt311Delivery.test verifies positive routing with both + and # on this broker. |
| MQTT-3.8.3-3 | 3.8.3 | Nonempty subscription list | [gk-H-filters](../tests/unit/Mqtt311Fields.test) |
| MQTT-3.8.4-1 | 3.8.4 | SUBACK in response to SUBSCRIBE | [gk-H-subscribe](../tests/protocol/mqtt/Mqtt311Delivery.test) |
| MQTT-3.8.4-2 | 3.8.4 | SUBACK identifier echo | [gk-H-subscribe](../tests/protocol/mqtt/Mqtt311Delivery.test) |
| MQTT-3.8.4-3 | 3.8.4 | Replacement of identical subscription | [gk-H-replacement](../tests/protocol/mqtt/Mqtt311Delivery.test) |
| MQTT-3.8.4-4 | 3.8.4 | Processing multiple filters | [gk-H-subscribe](../tests/protocol/mqtt/Mqtt311Delivery.test) |
| MQTT-3.8.4-5 | 3.8.4 | One acknowledgement code per filter | [gk-H-subscribe](../tests/protocol/mqtt/Mqtt311Delivery.test) |
| MQTT-3.8.4-6 | 3.8.4 | Delivery at granted QoS or lower | [gk-H-overlap](../tests/protocol/mqtt/Mqtt311Delivery.test) |
| MQTT-3.9.3-1 | 3.9.3 | SUBACK return code order | [gk-H-subscribe](../tests/protocol/mqtt/Mqtt311Delivery.test) |
| MQTT-3.9.3-2 | 3.9.3 | Allowed SUBACK return codes | [gk-H-suback-code](../tests/unit/Mqtt311Fields.test) |
| MQTT-4.1.0-1 | 4.1.0 | State retained throughout the session | [gk-H-resume](../tests/protocol/mqtt/Mqtt311SessionState.test) |
| MQTT-4.1.0-2 | 4.1.0 | Session lasts through the connection | [gk-H-resume](../tests/protocol/mqtt/Mqtt311SessionState.test) |
| MQTT-4.3.1-1 | 4.3.1 | QoS 0 sender behavior | [gk-H-send-zero](../tests/protocol/mqtt/Mqtt311ClientStream.test) |
| MQTT-4.3.2-1 | 4.3.2 | QoS 1 sender state and identifier | [mqtt-031](../tests/protocol/mqtt/MqttQos1.test) |
| MQTT-4.3.2-2 | 4.3.2 | QoS 1 receiver acknowledgement | [mqtt-031](../tests/protocol/mqtt/MqttQos1.test) |
| MQTT-4.3.3-1 | 4.3.3 | QoS 2 sender exchange | [mqtt-032](../tests/protocol/mqtt/MqttQos2.test), [mqtt-release-after-retry](../tests/protocol/mqtt/MqttQos2PublishRetry.test) |
| MQTT-4.3.3-2 | 4.3.3 | QoS 2 receiver exchange and duplicates | [mqtt-032](../tests/protocol/mqtt/MqttQos2.test), [mqtt-034](../tests/protocol/mqtt/MqttQos2Reconnect.test), [mqtt-client-duplicate](../tests/protocol/mqtt/MqttClientRecovery.test) |
| MQTT-4.4.0-1 | 4.4.0 | Reconnection retransmissions with persistent state | [mqtt-019](../tests/protocol/mqtt/MqttBrokerRecovery.test), [mqtt-025](../tests/protocol/mqtt/MqttIdentifierExhaustion.test), [mqtt-033](../tests/protocol/mqtt/MqttQos2PublishRetry.test) |
| MQTT-4.5.0-1 | 4.5.0 | Server delivery obligations on taking ownership | [gk-H-forward](../tests/protocol/mqtt/Mqtt311Delivery.test) |
| MQTT-4.5.0-2 | 4.5.0 | Client acknowledgement duties | [gk-H-client-acks](../tests/protocol/mqtt/Mqtt311ClientStream.test) |
| MQTT-4.6.0-1 | 4.6.0 | PUBLISH retransmission order | [mqtt-025](../tests/protocol/mqtt/MqttIdentifierExhaustion.test) |
| MQTT-4.6.0-2 | 4.6.0 | PUBACK ordering | [gk-H-client-acks](../tests/protocol/mqtt/Mqtt311ClientStream.test) |
| MQTT-4.6.0-3 | 4.6.0 | PUBREC ordering | [gk-H-client-acks](../tests/protocol/mqtt/Mqtt311ClientStream.test) |
| MQTT-4.6.0-4 | 4.6.0 | PUBREL ordering | [gk-H-client-release](../tests/protocol/mqtt/Mqtt311ClientStream.test) |
| MQTT-4.6.0-5 | 4.6.0 | Topics ordered by default | [gk-H-ordered](../tests/protocol/mqtt/Mqtt311Delivery.test) |
| MQTT-4.6.0-6 | 4.6.0 | Server delivery order on ordered topics | [mqtt-037](../tests/protocol/mqtt/MqttSession.test) |
| MQTT-4.7.1-1 | 4.7.1 | Wildcard restriction to filters | [gk-H-wildcards](../tests/unit/Mqtt311Fields.test) |
| MQTT-4.7.1-2 | 4.7.1 | Multi-level wildcard placement | [gk-H-wildcards](../tests/unit/Mqtt311Fields.test) |
| MQTT-4.7.1-3 | 4.7.1 | Single-level wildcard placement | [gk-H-wildcards](../tests/unit/Mqtt311Fields.test) |
| MQTT-4.7.2-1 | 4.7.2 | Leading wildcard and dollar-prefixed names | [gk-H-dollar](../tests/protocol/mqtt/Mqtt311Delivery.test) |
| MQTT-4.7.3-1 | 4.7.3 | Minimum topic and filter length | [gk-H-length](../tests/unit/Mqtt311Fields.test) |
| MQTT-4.7.3-2 | 4.7.3 | Null exclusion from topics and filters | [gk-H-length](../tests/unit/Mqtt311Fields.test) |
| MQTT-4.7.3-3 | 4.7.3 | UTF-8 byte limit on topics and filters | [gk-H-length](../tests/unit/Mqtt311Fields.test) |
| MQTT-4.7.3-4 | 4.7.3 | No normalization during matching | [gk-H-normalization](../tests/protocol/mqtt/Mqtt311Delivery.test) |
| MQTT-4.8.0-1 | 4.8.0 | Handling protocol violations | [gk-H-violations](../tests/protocol/mqtt/Mqtt311Admission.test) |
| MQTT-4.8.0-2 | 4.8.0 | Handling transient failures | **unsupported** — The MQTT profile in doc/project/evidence/model/mqtt/conformance.md excludes broker capacity modeling. MqttIdentifierExhaustion.test fills an outbound identifier window without causing a transient inbound processing failure. |
| MQTT-6.0.0-1 | 6.0.0 | WebSocket binary frame type | **outside** — The TCP-only profile in doc/project/evidence/model/mqtt/conformance.md excludes WebSockets, so this profile cannot exercise binary frame enforcement. |
| MQTT-6.0.0-2 | 6.0.0 | Packet boundaries across WebSocket frames | **outside** — The TCP-only profile in doc/project/evidence/model/mqtt/conformance.md excludes WebSockets, so this profile cannot exercise packet boundaries across frames. |
| MQTT-6.0.0-3 | 6.0.0 | WebSocket client subprotocol offer | **outside** — The TCP-only profile in doc/project/evidence/model/mqtt/conformance.md excludes WebSockets, so this profile cannot exercise the client subprotocol offer. |
| MQTT-6.0.0-4 | 6.0.0 | WebSocket server subprotocol selection | **outside** — The TCP-only profile in doc/project/evidence/model/mqtt/conformance.md excludes WebSockets, so this profile cannot exercise the server subprotocol selection. |
| MQTT-7.0.0-1 | 7.0.0 | Combined client and server roles | **outside** — The separate roles in doc/project/evidence/model/mqtt/requirements.md exclude bridges. The broker does not also open outbound MQTT connections to other brokers. |
| MQTT-7.0.0-2 | 7.0.0 | No dependency on extra protocol extensions | [gk-H-broker-stream](../tests/protocol/mqtt/Mqtt311Admission.test) |
| MQTT-7.1.1-1 | 7.1.1 | Server transport support | [gk-H-broker-stream](../tests/protocol/mqtt/Mqtt311Admission.test) |
| MQTT-7.1.2-1 | 7.1.2 | Client transport support | [gk-H-client-connect](../tests/protocol/mqtt/Mqtt311ClientStream.test) |
| MQTT-3.1.2.7 | 3.1.2.4 | Retained data survives session end | [sz-mqtt311-retained](../tests/protocol/mqtt/Mqtt311Admission.test) |
| MQTT-3-8.3-4 | 3.8.3 | Malformed Requested QoS in SUBSCRIBE | [sz-mqtt311-options](../tests/protocol/mqtt/Mqtt311Admission.test), [campaign61-mqtt311-options-second](../tests/protocol/mqtt/Mqtt311Admission.test) |

### mqtt5

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| MQTT5-CREDENTIALS | 3.1.2.8–9 | User Name and Password fields follow the CONNECT flags | [gk-K-credentials](../tests/module/mqtt5_framing.test) |
| MQTT5-RECEIVE-MAX | 3.2.2.3.3 | Receive Maximum in CONNACK cannot be zero or duplicated | [gk-K-maximum](../tests/module/mqtt5_framing.test) |
| MQTT5-TOPIC-ALIAS | 3.3.2.3.4 | Topic Alias validity in PUBLISH | [gk-K-alias](../tests/module/mqtt5_framing.test) |
| MQTT5-VBI | 1.5.5, 2.1.4 | Minimum encoding length of Remaining Length | [mqtt5-minimum](../tests/unit/Mqtt5RemainingLength.test) |
| MQTT5-CONNECTION-PROPERTIES | 3.1.2.11.3–7 | CONNECT connection limit and information property wire fields | [lr-mqtt-connection-properties](../tests/unit/MqttPeerPackets.test) |
| MQTT5-CONNECT-EXPIRY | 3.1.2.11.2 | CONNECT Session Expiry Interval wire field | [lr-mqtt-connect-expiry](../tests/unit/MqttPeerPackets.test) |
| MQTT5-CONNECT-USER-PROPERTY | 3.1.2.11.8 | Repeated CONNECT User Property | [lr-mqtt-connect-user-property](../tests/unit/MqttPeerPackets.test) |
| MQTT5-CONNECT-AUTH-FIELDS | 3.1.2.11.9–10 | CONNECT Authentication Method and Authentication Data wire fields | [lr-mqtt-connect-auth-fields](../tests/unit/MqttPeerPackets.test) |
| MQTT5-WILL-PROPERTIES | 3.1.3.2.1–8 | CONNECT Will Properties wire fields | [lr-mqtt-will-properties](../tests/unit/MqttPeerPackets.test) |
| MQTT5-CONNACK-SESSION-EXPIRY | 3.2.2.3.2 | CONNACK Session Expiry Interval wire field | [lr-mqtt-connack-session-expiry](../tests/unit/MqttPeerPackets.test) |
| MQTT5-CONNACK-MAX-QOS | 3.2.2.3.4 | CONNACK Maximum QoS range and multiplicity | [lr-mqtt-connack-max-qos](../tests/unit/MqttPeerPackets.test) |
| MQTT5-CONNACK-RETAIN | 3.2.2.3.5 | CONNACK Retain Available wire field and multiplicity | [lr-mqtt-connack-retain](../tests/unit/MqttPeerPackets.test) |
| MQTT5-CONNACK-MAX-PACKET | 3.2.2.3.6 | CONNACK Maximum Packet Size wire field and zero exclusion | [lr-mqtt-connack-max-packet](../tests/unit/MqttPeerPackets.test) |
| MQTT5-CONNACK-SERVER-FIELDS | 3.2.2.3.7–9, 3.2.2.3.11–15 | CONNACK server-assigned identifiers and capabilities | [lr-mqtt-connack-server-fields](../tests/unit/MqttPeerPackets.test) |
| MQTT5-PROPERTY-SCOPE | 2.2.2.2 | Property identifier validity by packet type | [lr-mqtt-property-scope](../tests/unit/MqttPeerPackets.test) |
| MQTT5-PROPERTY-LENGTH | 1.5.5, 2.2.2.1 | Property Length encoding and bounds | [lr-mqtt-property-length](../tests/unit/MqttPeerPackets.test) |
| MQTT5-PUBLISH-PAYLOAD-FORMAT | 3.3.2.3.2 | PUBLISH Payload Format Indicator wire field | [lr-mqtt-publish-payload-format](../tests/unit/MqttPeerPackets.test) |
| MQTT5-PUBLISH-METADATA | 3.3.2.3.3, 3.3.2.3.7, 3.3.2.3.9 | PUBLISH expiry, User Property and Content Type wire fields | [lr-mqtt-publish-metadata](../tests/unit/MqttPeerPackets.test) |
| MQTT5-RESPONSE-TOPIC | 3.3.2.3.5 | PUBLISH Response Topic wire field and wildcard prohibition | [lr-mqtt-response-topic](../tests/unit/MqttPeerPackets.test) |
| MQTT5-CORRELATION-DATA | 3.3.2.3.6 | PUBLISH Correlation Data wire field and multiplicity | [lr-mqtt-correlation-data](../tests/unit/MqttPeerPackets.test) |
| MQTT5-ALIAS-ONLY | 3.3.2.1 | Topic Name omission with Topic Alias | [lr-mqtt-alias-only](../tests/unit/MqttPeerPackets.test) |
| MQTT5-PUBLISH-SUB-ID | 1.5.5, 3.3.2.3.8 | PUBLISH Subscription Identifier range and repetition | [lr-mqtt-publish-sub-id](../tests/unit/MqttPeerPackets.test) |
| MQTT5-SUBSCRIBE-SUB-ID | 3.8.2.1.2 | SUBSCRIBE Subscription Identifier range and multiplicity | [lr-mqtt-subscribe-sub-id](../tests/unit/MqttPeerPackets.test) |
| MQTT5-SUBSCRIBE-OPTIONS | 3.8.3.1 | SUBSCRIBE option octets and invalid combinations | [lr-mqtt-subscribe-options](../tests/unit/MqttPeerPackets.test) |
| MQTT5-UNSUBSCRIBE | 3.10.2.1.2, 3.10.3 | UNSUBSCRIBE filter list and User Property wire fields | [lr-mqtt-unsubscribe](../tests/unit/MqttPeerPackets.test) |
| MQTT5-SUBACK-REASONS | 2.4, 3.9.3 | SUBACK reason list wire fields | [lr-mqtt-suback-reasons](../tests/unit/MqttPeerPackets.test) |
| MQTT5-UNSUBACK-REASONS | 2.4, 3.11.3 | UNSUBACK reason list wire fields | [lr-mqtt-unsuback-reasons](../tests/unit/MqttPeerPackets.test) |
| MQTT5-ACK-DEFAULTS | 3.4.2.1, 3.5.2.1, 3.6.2.1, 3.7.2.1 | Implicit Success in compact acknowledgment packets | [lr-mqtt-ack-defaults](../tests/unit/MqttPeerPackets.test) |
| MQTT5-PUBREC-REASON | 2.4, 3.5.2.1, 3.5.2.2.1 | PUBREC nondefault reason with no property block | [lr-mqtt-pubrec-reason](../tests/unit/MqttPeerPackets.test) |
| MQTT5-PUBREL-REASON | 2.4, 3.6.2.1, 3.6.2.2.2 | PUBREL nondefault reason and Reason String | [lr-mqtt-pubrel-reason](../tests/unit/MqttPeerPackets.test) |
| MQTT5-DISCONNECT-EXPIRY | 3.14.2.1, 3.14.2.2.2, 3.14.2.2.4 | DISCONNECT reason and session properties wire fields | [lr-mqtt-disconnect-expiry](../tests/unit/MqttPeerPackets.test) |
| MQTT5-AUTH | 3.15.2.1, 3.15.2.2.2–3 | AUTH reason, method and binary data wire fields | [lr-mqtt-auth](../tests/unit/MqttPeerPackets.test) |
| MQTT5-DISCONNECT-FLAGS | 3.14.1, 3.14.2.1, 3.14.2.2.1, 3.14.4 and 4.13.1 | Reserved DISCONNECT flags on an active connection | [lr-disconnect-broker](../tests/protocol/mqtt/Mqtt5DisconnectFlags.test), [lr-disconnect-client](../tests/protocol/mqtt/Mqtt5DisconnectFlags.test) |
| MQTT5-1.5.4-1 | 1.5.4 | UTF-8 structure and surrogate exclusions | [mqtt5-text-matrix](../tests/unit/Mqtt5FieldBoundaries.test) |
| MQTT5-1.5.4-2 | 1.5.4 | U+0000 exclusion | [mqtt5-text-matrix](../tests/unit/Mqtt5FieldBoundaries.test) |
| MQTT5-1.5.4-3 | 1.5.4 | Preservation of U+FEFF | [mqtt5-bom-matrix](../tests/unit/Mqtt5FieldBoundaries.test) |
| MQTT5-1.5.7-1 | 1.5.7 | Validity of both strings in a UTF-8 String Pair | [mqtt5-text-matrix](../tests/unit/Mqtt5FieldBoundaries.test) |
| MQTT5-2.1.3-1 | 2.1.3 | Reserved bits of fixed headers | [mqtt5-reserved-matrix](../tests/unit/Mqtt5FieldBoundaries.test) |
| MQTT5-SEND-QUOTA | §§3.3.4 and 4.9 | Limit outstanding QoS 1 and 2 publications in each direction | [campaign61-mqtt5-quota-initial](../tests/protocol/mqtt/Mqtt5FlowControl.test), [campaign61-mqtt5-quota-hold](../tests/protocol/mqtt/Mqtt5FlowControl.test), [campaign61-mqtt5-quota-release](../tests/protocol/mqtt/Mqtt5FlowControl.test) |
| MQTT5-CONTROL-PROGRESS | §§3.3.4 and 4.9 | Process other control traffic at zero publication quota | [campaign61-mqtt5-quota-controls](../tests/protocol/mqtt/Mqtt5FlowControl.test) |
| MQTT5-RESUME-QUOTA | §§3.3.1.1, 4.4 and 4.9 | Resend outstanding QoS 1 publications under the new connection limit | [campaign61-mqtt5-quota-resume](../tests/protocol/mqtt/Mqtt5FlowControl.test) |
| MQTT5-MAX-PACKET-SEND | §§3.1.2.11.4 and 3.2.2.3.6 | Respect the negotiated maximum when sending PUBLISH | [campaign61-mqtt5-size-send](../tests/protocol/mqtt/Mqtt5NegotiatedProperties.test) |
| MQTT5-ALIAS-LIFETIME | §§3.1.2.11.5, 3.2.2.3.8, 3.3.2.3.4 and 3.3.4 | Bound aliases, resolve mappings and discard them on reconnect | [campaign61-mqtt5-alias-send](../tests/protocol/mqtt/Mqtt5NegotiatedProperties.test), [campaign61-mqtt5-alias-receive](../tests/protocol/mqtt/Mqtt5NegotiatedProperties.test), [campaign61-mqtt5-alias-reset](../tests/protocol/mqtt/Mqtt5NegotiatedProperties.test) |
| MQTT5-QUEUED-EXPIRY | §3.3.2.3.3 | Omit expired queued messages and reduce the remaining lifetime of a live message | [campaign61-mqtt5-expiry-queue](../tests/protocol/mqtt/Mqtt5NegotiatedProperties.test), [campaign61-mqtt5-expiry-remaining](../tests/protocol/mqtt/Mqtt5NegotiatedProperties.test) |

### rfc4944

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC4944-ADDR-1 | 6 | Stateless autoconfiguration uses a 64-bit prefix | [gk-J-pio](../tests/protocol/6lowpan/LowpanNdOptionInput.test) |
| RFC4944-DISPATCH-1 | 5 | Stacked headers follow the prescribed mesh, broadcast, fragmentation order | [gk-J-stack](../tests/protocol/6lowpan/LowpanTransitFragments.test) |
| RFC4944-DISPATCH-2 | 5 | Encapsulation header and dispatch for protocol datagrams | [lowpan-053](../tests/unit/LowpanUncompressedDispatch.test), [lowpan-100](../tests/module/LowpanNativeUncompressedExchange.test), [lowpan-113](../tests/module/LowpanUncompressedExchange.test), [lowpan-dispatch-plain](../tests/module/LowpanUncompressedUdp.test) |
| RFC4944-FRAG-1 | 5.3 | Oversized datagrams use fragmentation, with eight-octet alignment except for the last fragment | [lowpan-017](../tests/protocol/6lowpan/LowpanNativeFragmentBoundaries.test), [lowpan-037](../tests/unit/LowpanFragmentation.test) |
| RFC4944-FRAG-2 | 5.3 | Subsequent fragments carry the subsequent-fragment header | [gk-J-data](../tests/module/LowpanNativeUdpFragments.test) |
| RFC4944-FRAG-3 | 5.3 | The fragment datagram size describes the uncompressed IP packet | [lowpan-017](../tests/protocol/6lowpan/LowpanNativeFragmentBoundaries.test) |
| RFC4944-FRAG-4 | 5.3 | All fragments share a tag, incremented for successive datagrams with wrap at 65535 | [gk-J-tags](../tests/module/LowpanNativeUdpFragments.test) |
| RFC4944-FRAG-5 | 5.3 | Subsequent-fragment offsets count eight-octet units from the start of the datagram | [lowpan-017](../tests/protocol/6lowpan/LowpanNativeFragmentBoundaries.test) |
| RFC4944-LEGACY-1 | 10.3.1 | Legacy HC1 carries Hop Limit after the encoding fields | **unsupported** — LowpanLayer.ned selects IPHC or no compression. There is no HC1 encoder to place Hop Limit after the encoding fields. |
| RFC4944-LINK-1 | 2 | IPv6 packets use IEEE 802.15.4 data frames | [gk-J-data](../tests/module/LowpanNativeUdpFragments.test) |
| RFC4944-LINK-2 | 3 | Multicast broadcast frames carry the destination PAN identifier | [lowpan-017](../tests/protocol/6lowpan/LowpanNativeFragmentBoundaries.test), [lowpan-099](../tests/module/LowpanNativeUdp.test) |
| RFC4944-LINK-3 | 3 | Multicast broadcast frames use short destination address 0xffff | [lowpan-017](../tests/protocol/6lowpan/LowpanNativeFragmentBoundaries.test), [lowpan-099](../tests/module/LowpanNativeUdp.test) |
| RFC4944-MESH-1 | 5.2 | The V bit identifies the originator address width | [lowpan-041](../tests/unit/LowpanMeshWire.test) |
| RFC4944-MESH-2 | 5.2 | The F bit identifies the final destination address width | [lowpan-041](../tests/unit/LowpanMeshWire.test) |
| RFC4944-MESH-3 | 5.2 | Each forwarder decrements Hops Left and stops forwarding at zero | [lowpan-015](../tests/protocol/6lowpan/LowpanMeshForwarding.test) |
| RFC4944-MESH-4 | 11 | Transmission through a mesh forwarder includes originator and ultimate destination addresses | [lowpan-015](../tests/protocol/6lowpan/LowpanMeshForwarding.test) |
| RFC4944-MTU-1 | 4 | The IPv6 link MTU is 1280 octets | [lowpan-066](../tests/module/LowpanForwardedPtb.test), [lowpan-068](../tests/module/LowpanFragmented1280.test), [lowpan-070](../tests/module/LowpanIphc1280.test), [lowpan-076](../tests/module/LowpanNative1280.test), [lowpan-087](../tests/module/LowpanNativeForwardedPtb.test) |
| RFC4944-REASM-1 | 5.3 | Reassembly identifies a datagram by source, destination, size and tag | [lowpan-018](../tests/protocol/6lowpan/LowpanNativeIdentityIsolation.test), [lowpan-105](../tests/module/LowpanPeerReceive.test) |
| RFC4944-REASM-2 | 5.3 | An overlapping fragment with a different size or offset discards accumulated fragments | [gk-J-restart](../tests/module/LowpanNativeFragmentInput.test) |
| RFC4944-REASM-3 | 5.3 | Incomplete reassembly is discarded on timeout, with a maximum timeout of 60 seconds | [lowpan-108](../tests/module/LowpanReassemblyExpiry.test) |

### rfc5246

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC5246-ABBREVIATED | 7.3 | Session ID echo and abbreviated cipher change sequence | [dtls-060](../tests/protocol/dtls/Rfc6347ResumptionSessionId.test) |

### rfc5746

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC5746-INITIAL-SIGNAL | §§3.2–3.4 and 3.6 | Signal support on the initial DTLS 1.2 handshake | [dtls12-renegotiation-client-signal](../tests/protocol/dtls/Rfc5746Initial.test), [dtls12-renegotiation-server-signal](../tests/protocol/dtls/Rfc5746Initial.test) |
| RFC5746-INITIAL-ALERT | §§3.2, 3.4 and 3.6 | Send fatal handshake_failure for a nonempty initial renegotiated_connection | [dtls12-renegotiation-nonempty](../tests/protocol/dtls/Rfc5746Initial.test) |

### rfc6282

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC6282-ADDR-1 | 3.2.2 | IID bits that do not match the link-layer mapping cannot be elided | [gk-J-iid](../tests/unit/LowpanDispatchAndIid.test) |
| RFC6282-ADDR-2 | 3.1.1 | Stateless unicast SAM/DAM selects 128, 64, 16 or zero inline address bits | [lowpan-039](../tests/unit/LowpanIphcAcceptMatrix.test), [lowpan-071](../tests/module/LowpanIphcReceiveMatrix.test) |
| RFC6282-ADDR-3 | 3.1.1 | Stateful destination address combinations include reserved selectors | [gk-J-selectors](../tests/unit/LowpanDispatchAndIid.test) |
| RFC6282-DISPATCH-1 | 5 | LOWPAN_IPHC preempts the old ESC value and reserves 0x40 as its replacement | [gk-J-pages](../tests/unit/LowpanDispatchAndIid.test) |
| RFC6282-FRAG-1 | 2 | A header that does not fit in the first RFC 4944 fragment is not compressed | [lowpan-009](../tests/protocol/6lowpan/LowpanExtensionNhc.test) |
| RFC6282-IPHC-1 | 3.1.1 | HLIM selects an inline value or the constants 1, 64 and 255 | [iphc-inline](../tests/module/LowpanIphc1280.test), [lowpan-071](../tests/module/LowpanIphcReceiveMatrix.test), [lowpan-076](../tests/module/LowpanNative1280.test) |
| RFC6282-IPHC-2 | 3.1.1 | CID zero omits the extension and uses context zero for context-based compression | [lowpan-051](../tests/unit/LowpanStatefulContexts.test) |
| RFC6282-IPHC-3 | 3.1.1 | CID one places an extension octet immediately after DAM | [lowpan-039](../tests/unit/LowpanIphcAcceptMatrix.test), [lowpan-051](../tests/unit/LowpanStatefulContexts.test), [lowpan-071](../tests/module/LowpanIphcReceiveMatrix.test) |
| RFC6282-IPHC-4 | 3.1.1 | SAC one and SAM zero encode the unspecified source address | [lowpan-071](../tests/module/LowpanIphcReceiveMatrix.test) |
| RFC6282-IPHC-5 | 3.2 | IPv6 Payload Length is elided and reconstructed from lower-layer information | [lowpan-071](../tests/module/LowpanIphcReceiveMatrix.test) |
| RFC6282-LEGACY-1 | 2 | New implementations should not transmit RFC 4944 HC1-compressed packets | [gk-J-udp-length](../tests/module/LowpanNativeUdpFragments.test) |
| RFC6282-MCAST-1 | 3.1.1 | Stateless eight-bit multicast compression reconstructs ff02::00XX | [lowpan-mcast](../tests/unit/Rfc6282MulticastHeader.test) |
| RFC6282-MCAST-2 | 3.1.1 | Stateless multicast DAM selects literal, 48-bit, 32-bit or 8-bit forms | [lowpan-071](../tests/module/LowpanIphcReceiveMatrix.test) |
| RFC6282-NH-1 | 3.1.1 | NH selects inline Next Header or a LOWPAN_NHC encoding | [lowpan-071](../tests/module/LowpanIphcReceiveMatrix.test) |
| RFC6282-NHC-1 | 4.2 | Decompressed extension headers are padded to a multiple of eight octets | [lowpan-044](../tests/unit/LowpanNhcChains.test) |
| RFC6282-NHC-2 | 4.2 | Extension headers exceeding 255 octets after the compressed Length field cannot use LOWPAN_NHC | [lowpan-036](../tests/unit/LowpanExtensionNhcWire.test) |
| RFC6282-NHC-3 | 4.2 | An encapsulated IPv6 header uses EID seven, NH zero and LOWPAN_IPHC | [lowpan-009](../tests/protocol/6lowpan/LowpanExtensionNhc.test), [lowpan-044](../tests/unit/LowpanNhcChains.test) |
| RFC6282-TF-1 | 3.1.1 | TF selects four, three, one or zero inline octets for ECN/DSCP and Flow Label | [lowpan-038](../tests/unit/LowpanIphc.test), [lowpan-071](../tests/module/LowpanIphcReceiveMatrix.test) |
| RFC6282-UDP-1 | 4.3.2 | Checksum elision requires upper-layer authorization under an allowed integrity case | [gk-J-udp-length](../tests/module/LowpanNativeUdpFragments.test) |
| RFC6282-UDP-2 | 4.3.2 | The compressor verifies the UDP checksum with additional integrity protection in place and drops failures | **unsupported** — LowpanUdpNhcCodec.cc copies the checksum into NHC. There is no elision path with additional integrity protection and pre-elision verification. |
| RFC6282-UDP-3 | 4.3.2 | The decompressor restores an elided checksum and rejects missing or failed additional integrity protection | [gk-J-no-integrity](../tests/module/LowpanHeaderInput.test) |
| RFC6282-UDP-4 | 4.3.3 | UDP port mode zero carries both ports in full | [lowpan-nhc-vectors](../tests/unit/LowpanUdpNhc.test), [lr-wire-nhc](../tests/unit/PeerHeaders.test) |
| RFC6282-UDP-5 | 4.3.3 | UDP port mode one elides the destination port high byte 0xf0 | [lowpan-nhc-vectors](../tests/unit/LowpanUdpNhc.test), [lr-wire-nhc](../tests/unit/PeerHeaders.test) |
| RFC6282-UDP-6 | 4.3.3 | UDP port mode two elides the source port high byte 0xf0 | [lowpan-nhc-vectors](../tests/unit/LowpanUdpNhc.test), [lr-wire-nhc](../tests/unit/PeerHeaders.test) |
| RFC6282-UDP-7 | 4.3.3 | UDP port mode three elides the common 0xf0b prefix of both ports | [lowpan-044](../tests/unit/LowpanNhcChains.test), [lowpan-nhc-compatibility](../tests/module/LowpanUdpNhc.test), [lowpan-nhc-native](../tests/module/LowpanNativeUdp.test), [lowpan-nhc-vectors](../tests/unit/LowpanUdpNhc.test), [lr-wire-nhc](../tests/unit/PeerHeaders.test) |
| RFC6282-UDP-8 | 4.3.3 | UDP Length is elided and inferred from lower layers | [gk-J-udp-length](../tests/module/LowpanNativeUdpFragments.test) |

### rfc6347

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC6347-RETRY-SEQUENCE | 4.2.2 | Same message sequence in a fresh record on retransmission | [dtls-057](../tests/protocol/dtls/Rfc6347ResumptionLoss.test) |
| RFC6347-INITIAL-RECORD | RFC 6347 §4.1 | A first OpenSSL handshake record yields the expected content type, wire version, zero epoch and sequence, and 119-byte length. | [lr-wire-record](../tests/unit/PeerHeaders.test) |
| RFC6347-HANDSHAKE-RANGE | RFC 6347 §4.2.2 | A first unfragmented ClientHello header carries message sequence zero and a full range. | [lr-wire-handshake](../tests/unit/PeerHeaders.test) |

### rfc6520

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC6520-LENGTH | 4 | Oversized heartbeat payload length and valid payload echo | [dtls-015](../tests/protocol/dtls/Rfc6347HeartbeatMalformedLength.test) |

### rfc6690

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC6690-CORE-1 | 1.2, 4 | Discovery response and link format | [gk-G-core](../tests/protocol/coap/Rfc6690ObservableLinks.test) |
| RFC6690-CORE-2 | 4.1 | Filtering the discovery resource | [gk-G-filter](../tests/protocol/coap/Rfc6690ObservableLinks.test) |
| RFC6690-CORE-3 | 2 and RFC 7641 §6 | Advertising observable resources | [gk-G-obs](../tests/protocol/coap/Rfc6690ObservableLinks.test) |

### rfc6762

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC6762-MULTICAST-ID | §18.1 | Send a zero multicast response ID and ignore the received ID | [thread-mdns-response-id-send](../tests/protocol/thread/Rfc6762MulticastResponseId.test), [thread-mdns-response-id-receive](../tests/protocol/thread/Rfc6762MulticastResponseId.test) |

### rfc6775

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC6775-ABRO-1 | 8.1.1 | Border routers using multihop distribution include ABRO and increment its version on information changes | [gk-J-origin](../tests/protocol/6lowpan/LowpanNdOptionInput.test) |
| RFC6775-ABRO-2 | 8.1.3 | Routers using RA-based multihop distribution silently ignore advertisements without ABRO | [gk-J-distributor](../tests/protocol/6lowpan/LowpanNdOptionInput.test) |
| RFC6775-ARO-1 | 4.1, 6 | An ARO registration includes SLLAO and registers the NS source address | [gk-J-base-register](../tests/protocol/6lowpan/LowpanRegistrationExchange.test) |
| RFC6775-ARO-2 | 6.5 | A base ARO request with invalid Length or nonzero Status is silently ignored | [gk-J-aro-invalid](../tests/protocol/6lowpan/LowpanNdOptionInput.test) |
| RFC6775-ARO-3 | 6.5 | An ARO without SLLAO or with an unspecified NS source is ignored | [gk-J-sllao](../tests/protocol/6lowpan/LowpanNdOptionInput.test) |
| RFC6775-ARO-4 | 6.5.1, 5.2 | Conflicting EUI-64 ownership returns duplicate status without modifying the cache | [lowpan-023](../tests/protocol/6lowpan/LowpanNeighborRegistration.test) |
| RFC6775-ARO-5 | 6.5.2, 5.5–5.6 | Base registration errors use the EUI-64-derived link-local destination | [lowpan-023](../tests/protocol/6lowpan/LowpanNeighborRegistration.test) |
| RFC6775-ARO-6 | 6.5.3 | A full cache returns status two when registration requires a new entry | [lowpan-023](../tests/protocol/6lowpan/LowpanNeighborRegistration.test) |
| RFC6775-ARO-7 | 6.5.3 | Zero registration lifetime deletes the existing neighbor entry and elicits an NA | [lowpan-016](../tests/protocol/6lowpan/LowpanMultihopRegistration.test), [lowpan-023](../tests/protocol/6lowpan/LowpanNeighborRegistration.test) |
| RFC6775-ARO-8 | 6.5.3 | Expired registration removes the neighbor entry | [lowpan-016](../tests/protocol/6lowpan/LowpanMultihopRegistration.test), [lowpan-023](../tests/protocol/6lowpan/LowpanNeighborRegistration.test) |
| RFC6775-CTX-1 | 4.2 | A 6CO context longer than 64 bits has option Length three | [lowpan-003](../tests/protocol/6lowpan/LowpanContextAdvertisements.test) |
| RFC6775-CTX-2 | 4.2 | A context with C clear is unavailable for compression but should remain usable for decompression | [gk-J-c-clear](../tests/unit/LowpanDispatchAndIid.test) |
| RFC6775-CTX-3 | 4.2 | A zero Valid Lifetime removes a context immediately | [gk-J-withdraw](../tests/protocol/6lowpan/LowpanNdOptionInput.test) |
| RFC6775-CTX-4 | 7.2 | Multiple border routers use consistent context information and CIDs | **outside** — RFC 6775 §§7.2 and 8.1 assign consistent configuration across border routers to their manager. LowpanContextAdvertisements.cc checks conflicts locally. The profile includes no manager for multiple border routers. |
| RFC6775-HOST-1 | 5.1 | Hosts do not multicast Neighbor Solicitations | [gk-J-rs](../tests/protocol/6lowpan/LowpanRegistrationExchange.test) |
| RFC6775-HOST-2 | 5.3 | Router Solicitations include SLLAO and use a specified source address | [gk-J-rs](../tests/protocol/6lowpan/LowpanRegistrationExchange.test) |
| RFC6775-HOST-3 | 5.4 | Hosts ignore Prefix Information Options with the on-link flag set | [gk-J-pio](../tests/protocol/6lowpan/LowpanNdOptionInput.test) |
| RFC6775-HOST-4 | 5.5.1 | Registration NS messages include SLLAO and cannot use the unspecified source address | [gk-J-rs](../tests/protocol/6lowpan/LowpanRegistrationExchange.test) |
| RFC6775-HOST-5 | 5.5.3 | A duplicate-address result stops use of the address and removes other registrations | [gk-J-duplicate](../tests/protocol/6lowpan/LowpanNdOptionInput.test) |
| RFC6775-ROUTER-1 | 6.1 | Routers do not advertise the on-link flag in PIOs | [lowpan-029](../tests/protocol/6lowpan/LowpanRouterDiscovery.test) |
| RFC6775-ROUTER-2 | 6.3 | An RS SLLAO cannot overwrite an existing neighbor entry | [gk-J-rs-binding](../tests/protocol/6lowpan/LowpanNdOptionInput.test) |
| RFC6775-ROUTER-3 | 6.3 | Router Advertisements include the router's SLLAO | [lowpan-029](../tests/protocol/6lowpan/LowpanRouterDiscovery.test) |

### rfc7252

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC7252-CC-1 | 4.7 | Outstanding exchanges per peer | [gk-G-nstart](../tests/protocol/coap/Rfc7252CongestionAdmission.test) |
| RFC7252-CON-1 | 4.2 | Stable Message ID and exponential backoff | [radio-053](../tests/protocol/coap/Rfc7252ConfirmableRetry.test), [radio-093](../tests/protocol/coapdtls/Rfc7252DtlsReliabilityAndRekey.test) |
| RFC7252-CON-2 | 4.2 | ACK and RST identifiers | [radio-058](../tests/protocol/coap/Rfc7252MalformedDatagrams.test), [radio-062](../tests/protocol/coap/Rfc7252ResetAndEmpty.test) |
| RFC7252-COND-1 | 5.10.8–5.10.8.2 | Conditional requests | [radio-061](../tests/protocol/coap/Rfc7252OptionsAndConditions.test) |
| RFC7252-DTLS-1 | 6.2, 9.1, 12.7 | Secure URI scheme and port | [gk-G-secure](../tests/protocol/coapdtls/Rfc7252DtlsHandshakeAndExchange.test) |
| RFC7252-DTLS-2 | 9.1 | Multicast limits over DTLS | [gk-G-multicast](../tests/protocol/coapdtls/Rfc7252DtlsHandshakeAndExchange.test) |
| RFC7252-DTLS-3 | 9.1.1, 9.1.2 | Interaction identity across DTLS sessions | [radio-094](../tests/protocol/coapdtls/Rfc7252DtlsSessionIsolation.test) |
| RFC7252-DUP-1 | 4.5 | Duplicate handling | [radio-056](../tests/protocol/coap/Rfc7252DuplicateSuppression.test), [radio-060](../tests/protocol/coap/Rfc7252NonConfirmable.test) |
| RFC7252-ERR-1 | 4.2, 4.3 | Response to message format errors | [radio-057](../tests/protocol/coap/Rfc7252MalformedDatagrams.test) |
| RFC7252-FMT-1 | 3 | Fixed header layout | [radio-059](../tests/protocol/coap/Rfc7252MessageEncoding.test) |
| RFC7252-FMT-2 | 3 | Reserved token lengths | [radio-057](../tests/protocol/coap/Rfc7252MalformedDatagrams.test) |
| RFC7252-FMT-3 | 3.1 | Option order and extended delta and length fields | [radio-059](../tests/protocol/coap/Rfc7252MessageEncoding.test), [coap-option-extensions](../tests/unit/CoapOptionBoundaries.test) |
| RFC7252-FMT-4 | 3.1 | Reserved option field values | [radio-057](../tests/protocol/coap/Rfc7252MalformedDatagrams.test), [coap-option-reserved](../tests/unit/CoapOptionBoundaries.test) |
| RFC7252-FMT-5 | 3 | Payload marker placement | [radio-057](../tests/protocol/coap/Rfc7252MalformedDatagrams.test), [radio-059](../tests/protocol/coap/Rfc7252MessageEncoding.test), [coap-option-reserved](../tests/unit/CoapOptionBoundaries.test), [coap-option-extensions](../tests/unit/CoapOptionBoundaries.test) |
| RFC7252-FMT-6 | 3 | Short headers and unknown versions | [radio-057](../tests/protocol/coap/Rfc7252MalformedDatagrams.test) |
| RFC7252-FMT-7 | 4.1 | Empty message length | [radio-058](../tests/protocol/coap/Rfc7252MalformedDatagrams.test) |
| RFC7252-FMT-8 | 3 | Reserved code classes | [radio-057](../tests/protocol/coap/Rfc7252MalformedDatagrams.test) |
| RFC7252-MATCH-1 | 5.3.1, 5.3.2 | Token and endpoint correlation | [radio-064](../tests/protocol/coap/Rfc7252ResponseMatching.test) |
| RFC7252-METH-1 | 5.8 | Method and response semantics | [radio-091](../tests/protocol/coapdtls/Rfc7252DtlsIpv6Certificate.test) |
| RFC7252-NON-1 | 4.3, 5.2.3 | Non-confirmable delivery | [coap-reply-types](../tests/protocol/coap/Rfc7252ReplyTypes.test) |
| RFC7252-OPT-1 | 5.4.1 | Critical and elective option handling | [coap-overlong-tag](../tests/protocol/coap/CoapBlock1ElectiveOptions.test), [radio-057](../tests/protocol/coap/Rfc7252MalformedDatagrams.test), [radio-061](../tests/protocol/coap/Rfc7252OptionsAndConditions.test) |
| RFC7252-PIGGY-1 | 5.2.1 | Piggybacked reply | [coap-reply-types](../tests/protocol/coap/Rfc7252ReplyTypes.test) |
| RFC7252-PING-1 | 4.2 | Reset on empty confirmable message | [radio-062](../tests/protocol/coap/Rfc7252ResetAndEmpty.test) |
| RFC7252-PROXY-1 | 5.10.2 | Proxy rejection | [gk-G-proxy](../tests/protocol/coap/Rfc6690ObservableLinks.test) |
| RFC7252-SEP-1 | 5.2.2 | Separate reply after empty acknowledgement | [radio-066](../tests/protocol/coap/Rfc7252SeparateResponse.test) |
| RFC7252-URI-1 | 5.10.1, 5.10.7 | URI component options | [radio-059](../tests/protocol/coap/Rfc7252MessageEncoding.test), [radio-061](../tests/protocol/coap/Rfc7252OptionsAndConditions.test) |

### rfc7641

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC7641-CANCEL-1 | 3.5–3.6, 4.1–4.2 and 4.5 | Cancellation and termination | [radio-067](../tests/protocol/coap/Rfc7641ObserveCancellation.test), [radio-068](../tests/protocol/coap/Rfc7641ObserveCancellation.test), [radio-069](../tests/protocol/coap/Rfc7641ObserveCancellation.test) |
| RFC7641-FRESH-1 | 3.3.1 | Freshness and recommended jitter before refreshing | [radio-070](../tests/protocol/coap/Rfc7641ObserveFreshness.test) |
| RFC7641-NOTIFY-1 | 3.2, 4.2 | Notification on change | [radio-071](../tests/protocol/coap/Rfc7641ObserveNotifications.test) |
| RFC7641-ORDER-1 | 3.4 | Serial number comparison and time fallback | [radio-073](../tests/protocol/coap/Rfc7641ObserveReordering.test) |
| RFC7641-REG-1 | 3.1, 4.1 | Observation registration | [gk-G-registration](../tests/protocol/coap/Rfc6690ObservableLinks.test) |
| RFC7641-REG-2 | 4.1 | Repeated registration | [gk-G-refresh](../tests/protocol/coap/Rfc6690ObservableLinks.test) |
| RFC7641-SUPER-1 | 4.5.2, 4.5 | Superseding a pending notification | [observe-timeout-supersession](../tests/protocol/coap/Rfc7641ObserveSupersession.test) |

### rfc7959

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC7959-B1-1 | 2.3, 2.5 | Sequential Block1 upload | [coap-size-estimate](../tests/protocol/coap/CoapBlock1ElectiveOptions.test), [radio-074](../tests/protocol/coap/Rfc7959Block1Upload.test), [radio-075](../tests/protocol/coap/Rfc7959Block1Upload.test), [radio-079](../tests/protocol/coap/Rfc7959BlockErrorsAndGc.test), [radio-083](../tests/protocol/coap/Rfc9175RequestTag.test), [radio-098](../tests/protocol/coapdtls/Rfc7959DtlsBlockwise.test) |
| RFC7959-B2-1 | 2.4, 4 | Sequential Block2 download | [radio-076](../tests/protocol/coap/Rfc7959Block2Download.test), [radio-077](../tests/protocol/coap/Rfc7959Block2Download.test) |
| RFC7959-COMB-1 | 2.7, 3.3 | Block1 request with Block2 response | [gk-G-combined](../tests/protocol/coap/Rfc7959BlockNegotiation.test) |
| RFC7959-ERR-1 | 2.4, 2.5, 2.9 | Incomplete and excessive uploads | [radio-079](../tests/protocol/coap/Rfc7959BlockErrorsAndGc.test) |
| RFC7959-NEG-1 | 2.2, 2.3, 2.5 and 3.2 Figure 9 | Block size reduction and byte offsets | [gk-G-offset](../tests/protocol/coap/Rfc7959BlockNegotiation.test) |
| RFC7959-OBS-1 | 2.6, 3.4 | Observation of a blockwise resource | [radio-081](../tests/protocol/coap/Rfc7959ObserveBlock2.test) |
| RFC7959-OPT-1 | 2.2 | Encoding NUM, M and SZX | [radio-075](../tests/protocol/coap/Rfc7959Block1Upload.test), [radio-076](../tests/protocol/coap/Rfc7959Block2Download.test), [radio-077](../tests/protocol/coap/Rfc7959Block2Download.test) |

### rfc8025

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC8025-NALP-1 | 4 | NALP is defined only for the first octet of the packet | [lowpan-nalp](../tests/protocol/6lowpan/LowpanPagingDispatch.test) |
| RFC8025-ORDER-1 | 4 | Mesh headers precede the first page-one paging dispatch | [lowpan-025](../tests/protocol/6lowpan/LowpanPagingDispatch.test) |
| RFC8025-ORDER-2 | 4 | RFC 4944 fragmentation headers precede the first page-one paging dispatch | [lowpan-025](../tests/protocol/6lowpan/LowpanPagingDispatch.test) |
| RFC8025-PAGE-1 | 3 | Paging dispatch uses 1111 followed by the four-bit page number | [lowpan-045](../tests/unit/LowpanPagingWire.test) |
| RFC8025-PAGE-2 | 3 | Each packet starts in the default page-zero parsing context | [gk-J-pages](../tests/unit/LowpanDispatchAndIid.test) |
| RFC8025-PAGE-3 | 3 | A selected page stays active until another paging dispatch | [gk-J-pages](../tests/unit/LowpanDispatchAndIid.test) |
| RFC8025-PAGE-4 | 4 | Page one retains the LOWPAN_IPHC encodings from page zero | [lowpan-025](../tests/protocol/6lowpan/LowpanPagingDispatch.test) |

### rfc8066

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC8066-ESC-1 | 3 | The ESC dispatch octet is 0x40 | [lowpan-045](../tests/unit/LowpanPagingWire.test) |
| RFC8066-ESC-2 | 3 | The octet immediately after ESC identifies the extension type | [lowpan-045](../tests/unit/LowpanPagingWire.test) |
| RFC8066-ESC-3 | 3 | Extensions cannot redefine existing ESC extension codes | **outside** — RFC 8066 §3 constrains authors assigning extension codes. LowpanLayer.cc rejects unsupported ESC types and defines no new extension code. |
| RFC8066-ESC-4 | 3 | An extension does not change existing dispatch semantics | **outside** — RFC 8066 §3 constrains the design of new extensions. LowpanLayer.cc implements no EET that could change an existing dispatch. |
| RFC8066-ESC-5 | 3.1 | Processing an unknown EET drops the packet | [lowpan-025](../tests/protocol/6lowpan/LowpanPagingDispatch.test) |
| RFC8066-ESC-6 | 3.1 | A router should forward an EET-bearing packet when it does not process unknown extension octets | [lowpan-025](../tests/protocol/6lowpan/LowpanPagingDispatch.test) |
| RFC8066-ORDER-1 | 3.2 | ESC dispatches precede LOWPAN_IPHC | **unsupported** — LowpanLayer.cc processInnerPacket rejects ESC with a reserved or unsupported extension type. The sender cannot construct an ESC and IPHC stack. |

### rfc8200

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC8200-CKSUM-1 | 8.1 | The UDP checksum is mandatory over IPv6. A zero checksum is discarded | [lr-ipv6-rfc8200-cksum-1](../tests/module/LowpanIpv6Errors.test) |
| RFC8200-CKSUM-2 | 8.1 | The ICMPv6 checksum covers a pseudo-header | [gk-J-icmp](../tests/protocol/6lowpan/LowpanRegistrationExchange.test) |
| RFC8200-DLV-1 | 4 | The destination demultiplexes on the next header field to the upper-layer header | [gk-J-mtu](../tests/module/LowpanNativeUdpFragments.test) |
| RFC8200-EXT-1 | 4 | Nodes en route do not process, insert, or delete extension headers | [gk-J-options](../tests/protocol/6lowpan/LowpanTransitFragments.test) |
| RFC8200-EXT-2 | 4 | The destination processes extension headers strictly in order | [gk-J-options-order](../tests/module/LowpanHeaderInput.test) |
| RFC8200-EXT-3 | 4 | An unrecognized next header should discard the packet with Parameter Problem code 1 | [gk-J-unknown-next](../tests/module/LowpanHeaderInput.test), [lr-ipv6-rfc8200-ext-3](../tests/module/LowpanIpv6Errors.test) |
| RFC8200-FRAG-1 | 4.5 | Only source nodes fragment. Routers do not | [gk-J-ip-frag](../tests/module/LowpanNativeUdpFragments.test) |
| RFC8200-FRAG-2 | 4.5 | The identification differs from any recent fragmented packet of the same source and destination | [gk-J-ip-frag](../tests/module/LowpanNativeUdpFragments.test) |
| RFC8200-FRAG-3 | 4.5 | Fragments fit the path MTU. Each but the last is a multiple of 8 octets | [lowpan-088](../tests/module/LowpanNativeIpv6Fragment.test) |
| RFC8200-FRAG-4 | 4.5 | First fragment with offset zero, M set and the upper-layer header | [gk-J-ip-frag](../tests/module/LowpanNativeUdpFragments.test) |
| RFC8200-FRAG-5 | 4.5 | Subsequent fragment offsets, identification and final M bit | [gk-J-ip-frag](../tests/module/LowpanNativeUdpFragments.test) |
| RFC8200-FRAG-6 | 4.5 | Fragments of one packet do not overlap | [gk-J-ip-frag](../tests/module/LowpanNativeUdpFragments.test) |
| RFC8200-HDR-1 | 3 | The version field is 6 | [ipv6-restored-fields](../tests/unit/Rfc6282MulticastHeader.test) |
| RFC8200-HDR-2 | 3 | The payload length counts everything after the IPv6 header, extension headers included | [ipv6-restored-fields](../tests/unit/Rfc6282MulticastHeader.test) |
| RFC8200-HDR-3 | 3 | The next header field names the header that follows | [ipv6-restored-fields](../tests/unit/Rfc6282MulticastHeader.test) |
| RFC8200-HDR-4 | 3 | The source and destination fields carry the originator and the intended recipient | [gk-J-mtu](../tests/module/LowpanNativeUdpFragments.test) |
| RFC8200-HL-1 | 3 | Each forwarding node decrements the hop limit by 1 | [lowpan-095](../tests/module/LowpanNativeRouteOver.test), [lowpan-111](../tests/module/LowpanRouteOver.test), [lowpan-flows-hop](../tests/module/LowpanNativeTwoFlows.test) |
| RFC8200-HL-2 | 3 | A forwarding node discards a packet whose hop limit was zero or reaches zero | [gk-J-expired-hop](../tests/protocol/6lowpan/LowpanTransitFragments.test) |
| RFC8200-HL-3 | 3 | The destination should not discard a packet for a hop limit of zero | [gk-J-local-zero](../tests/module/LowpanNativeFragmentInput.test) |
| RFC8200-MTU-1 | 5 | Every link has an MTU of at least 1280 octets | [gk-J-mtu](../tests/module/LowpanNativeUdpFragments.test) |
| RFC8200-MTU-2 | 5 | A node accepts packets as large as the MTU of each attached link | [gk-J-mtu](../tests/module/LowpanNativeUdpFragments.test) |
| RFC8200-MTU-3 | 5 | A node should discover the path MTU, or send no more than 1280 octets | [gk-J-mtu](../tests/module/LowpanNativeUdpFragments.test) |
| RFC8200-MTU-4 | 5 | A node accepts a fragmented packet that reassembles to 1500 octets | [gk-J-mtu](../tests/module/LowpanNativeUdpFragments.test) |
| RFC8200-MTU-5 | 5 | Fragmented packets above 1500 octets should not be sent without assurance | **unsupported** — The recommendation applies to an upper layer relying on IPv6 fragmentation. INET 4.8 UdpBasicApp exposes messageLength and dontFragment but has no check for destination reassembly capacity. LowpanNativeUdpFragments.test stops at 1452 UDP payload octets, or 1500 with headers. It does not exercise a larger send. |
| RFC8200-REASM-1 | 4.5 | A packet is reassembled only from fragments with the same source, destination, and identification | [gk-J-keys](../tests/module/LowpanNativeFragmentInput.test) |
| RFC8200-REASM-2 | 4.5 | Reassembly order, Fragment header removal and final payload length | [gk-J-ip-frag](../tests/module/LowpanNativeUdpFragments.test) |
| RFC8200-REASM-3 | 4.5 | Reassembly is abandoned after 60 seconds. Time Exceeded code 1 if the first fragment arrived | [lr-ipv6-rfc8200-reasm-3](../tests/module/LowpanIpv6Errors.test) |
| RFC8200-REASM-4 | 4.5 | A non-final fragment whose length is not a multiple of 8 is discarded, with Parameter Problem code 0 | [gk-J-bad-fragments](../tests/module/LowpanHeaderInput.test), [lr-ipv6-rfc8200-reasm-4](../tests/module/LowpanIpv6Errors.test) |
| RFC8200-REASM-5 | 4.5 | Overlapping fragments abandon the reassembly | [lr-ipv6-rfc8200-reasm-5](../tests/module/LowpanIpv6Errors.test) |
| RFC8200-REASM-6 | 4.5 | A fragment with offset 0 and M = 0 is processed as a whole packet | [gk-J-atomic](../tests/module/LowpanNativeFragmentInput.test) |
| RFC8200-REASM-7 | 4.5 | A first fragment without the upper-layer header should be discarded with Parameter Problem code 3 | [lr-ipv6-rfc8200-reasm-7](../tests/module/LowpanIpv6Errors.test) |
| RFC8200-REASM-8 | 4.5 | A fragment that would push the reassembled length past 65,535 is discarded, with Parameter Problem code 0 | [gk-J-bad-fragments](../tests/module/LowpanHeaderInput.test), [lr-ipv6-rfc8200-reasm-8](../tests/module/LowpanIpv6Errors.test) |
| RFC8200-ATOMIC-ISOLATION | §4.5 | An atomic fragment with a matching key leaves an unfinished datagram independently deliverable. | [lr-ipv6-rfc8200-atomic-isolation](../tests/module/LowpanIpv6Errors.test) |

### rfc8422

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC8422-POINT-FORMAT-ALERT | §§5.1.1–5.1.2 and RFC 5246 §7.2.2 | Reject a group 23 offer with only compressed format 1 | [dtls12-point-format-alert](../tests/protocol/dtls/Rfc8422PointFormats.test) |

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
| RFC8446-RETRY | 4.1.4 | One combined HelloRetryRequest | [dtls-138](../tests/protocol/dtls/Rfc9147CookieKeyShareRetry.test), [dtls-321](../tests/protocol/dtls/Rfc9147SecondRetrySequence.test) |
| RFC8446-UNSOLICITED | 4.1.4, 4.2, 6.2 | Alert code for an unsolicited extension in HelloRetryRequest | [dtls-unsolicited-retry](../tests/protocol/dtls/Rfc9147ForbiddenRetryPsk.test) |
| RFC8446-UPDATE | 4.6.3 | KeyUpdate request/response flags | [dtls-209](../tests/protocol/dtls/Rfc9147KeyUpdateInvalidFlag.test), [dtls-269](../tests/protocol/dtls/Rfc9147PeerRequestedUpdate.test), [dtls-328](../tests/protocol/dtls/Rfc9147SimultaneousUpdates.test) |

### rfc8505

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC8505-ADDR-1 | 5.5 | An NS with EARO is a registration only when it also includes SLLAO | [gk-J-sllao](../tests/protocol/6lowpan/LowpanNdOptionInput.test) |
| RFC8505-ADDR-2 | 5.5 | Extended registration identifies the registered address in the NS and NA Target Address | [lowpan-007](../tests/protocol/6lowpan/LowpanExtendedRegistration.test) |
| RFC8505-ADDR-3 | 5.6 | The registration source is a link-local address already registered or being registered | [gk-J-ll-first](../tests/protocol/6lowpan/LowpanRegistrationExchange.test) |
| RFC8505-ADDR-4 | 5.6 | Without an existing registered address, the first registration uses a link-local address as source and target | [gk-J-ll-first](../tests/protocol/6lowpan/LowpanRegistrationExchange.test) |
| RFC8505-CAP-1 | 4.3 | An updated router signals EARO support with the 6CIO E flag | [gk-J-caps](../tests/protocol/6lowpan/LowpanRegistrationExchange.test) |
| RFC8505-COMPAT-1 | 6 | A node uses base-compatible behavior until the router is known to support the extension | [gk-J-base-router](../tests/protocol/6lowpan/LowpanRegistrationExchange.test) |
| RFC8505-COMPAT-2 | 6 | An updated router answers both ARO and EARO requests with EARO | [gk-J-updated-reply](../tests/protocol/6lowpan/LowpanRegistrationExchange.test) |
| RFC8505-COMPAT-3 | 6.1 | Capability options accompany discovery unless already known, and an RS with 6CIO always elicits RA with 6CIO | [gk-J-caps](../tests/protocol/6lowpan/LowpanRegistrationExchange.test) |
| RFC8505-COMPAT-4 | 6.2 | An updated router accepts a valid base-only host registration and uses base DAR/DAC messages | [gk-J-base-register](../tests/protocol/6lowpan/LowpanRegistrationExchange.test) |
| RFC8505-COMPAT-5 | 6.3 | Registration to a base-only router uses a 64-bit ROVR | [gk-J-base-router](../tests/protocol/6lowpan/LowpanRegistrationExchange.test) |
| RFC8505-EARO-1 | 5.1 | An EARO carries a TID with T set | [lowpan-007](../tests/protocol/6lowpan/LowpanExtendedRegistration.test) |
| RFC8505-EARO-2 | 5.1 | A host-only registering node sets R to request reachability services | [gk-J-updated-reply](../tests/protocol/6lowpan/LowpanRegistrationExchange.test) |
| RFC8505-EARO-3 | 5.1 | EARO is backward compatible with ARO only when option Length is two | [gk-J-base-router](../tests/protocol/6lowpan/LowpanRegistrationExchange.test) |
| RFC8505-ROVR-1 | 5.3 | ROVR is scoped to one IPv6 address and cannot correlate different addresses | [gk-J-rovr](../tests/protocol/6lowpan/LowpanNdOptionInput.test) |
| RFC8505-ROVR-2 | 5.3 | Recognized different ROVR namespaces remain distinct even when values match | **unsupported** — LowpanRegistrationInfo.h sameOwner compares only verifier bytes. The profile recognizes no separate ROVR namespaces. |
| RFC8505-ROVR-3 | 5.3 | ROVR cannot be the registering-node key or registration index | **implemented** — LowpanIpv6NeighbourDiscovery.cc registrationScope and LowpanRegistrationAuthority.cc use address keys. Two global addresses sharing a verifier survive independent registration and withdrawal. That output cannot establish the choice of internal index. |
| RFC8505-STATE-1 | 5.7 | Renewal is reported by the router to the border router | [gk-J-tid](../tests/protocol/6lowpan/LowpanRegistrationExchange.test) |
| RFC8505-TID-1 | 5.2 | Each re-registration increments the transaction identifier | [gk-J-tid](../tests/protocol/6lowpan/LowpanRegistrationExchange.test) |
| RFC8505-TID-2 | 5.2 | Parallel registrations of the same transaction use the same TID | [gk-J-tid](../tests/protocol/6lowpan/LowpanRegistrationExchange.test) |

### rfc8724

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC8724-NOACK-RCS | 8.2.3 and 8.4.1.2 | Discard a No-ACK packet after an integrity check failure | [schc-multicast-crc](../tests/module/SchcMulticast.test) |
| RFC8724-NOACK-INACTIVITY | 8.4.1.2 | Refresh No-ACK inactivity on regular tiles and discard incomplete data on expiry | [schc-multicast-inactivity](../tests/module/SchcMulticast.test) |

### rfc8899

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC8899-DF | 3 item 2 | IPv4 probe DF and absence of endpoint fragmentation | [dtls-023](../tests/protocol/dtls/Rfc6347PathMtu.test), [dtls-032](../tests/protocol/dtls/Rfc6347PathMtuNoCid.test), [dtls-251](../tests/protocol/dtls/Rfc9147PathMtu.test) |
| RFC8899-PTB | 4.6.2 | Confirm a converted PTB hint before raising the budget | [dtls-025](../tests/protocol/dtls/Rfc6347PathMtuIpv4Hint.test), [dtls-254](../tests/protocol/dtls/Rfc9147PathMtuIpv4Hint.test) |

### rfc8930

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC8930-FWD-1 | 5 | First-fragment forwarding and state creation are atomic | [gk-J-expired-hop](../tests/protocol/6lowpan/LowpanTransitFragments.test) |
| RFC8930-FWD-2 | 5 | Each forwarding hop rewrites the tag using its own namespace | [gk-J-path](../tests/protocol/6lowpan/LowpanRecoveryExchange.test) |
| RFC8930-FWD-3 | 5 | Later fragments use source-address and tag state. Missing state causes a drop | [gk-J-key-miss](../tests/protocol/6lowpan/LowpanTransitFragments.test) |
| RFC8930-FWD-4 | 5 | The first fragment is transmitted before later fragments | [gk-J-path](../tests/protocol/6lowpan/LowpanRecoveryExchange.test) |
| RFC8930-GAP-1 | 5 | Consecutive fragments are separated to allow progress beyond the next hop and interference domain | [gk-J-path](../tests/protocol/6lowpan/LowpanRecoveryExchange.test) |
| RFC8930-SEC-1 | 7 | A firewall should reassemble and inspect uncompressed IP packets before forwarding fragments | **outside** — LowpanIpv6NetworkLayer.ned supplies an IPv6 router. The native forwarding profile includes no firewall performing reassembly and inspection. |
| RFC8930-SEC-2 | 7 | A firewall drops a datagram whose overlapping fragments disagree | **outside** — LowpanIpv6NetworkLayer.ned includes no firewall. A destination reassembly test cannot establish firewall handling of disagreeing overlaps. |
| RFC8930-TAG-1 | 7 | Tags should be assigned pseudorandomly to reduce prediction attacks | **implemented** — LowpanLayer.cc allocateDatagramTag uses intrand(65536) for forwarding. LowpanSelectiveRecovery.cc allocateTag uses intrand(256). One changed relay tag cannot establish pseudorandom allocation. |
| RFC8930-VRB-1 | 7 | VRB allocation is capacity-bounded and old VRBs expire on a timer | [gk-J-capacity](../tests/protocol/6lowpan/LowpanTransitFragments.test) |

### rfc8931

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC8931-ABORT-1 | 6.1.2 | A later fragment without matching VRB elicits an abort acknowledgment | [gk-J-miss](../tests/protocol/6lowpan/LowpanRecoveryExchange.test) |
| RFC8931-ABORT-2 | 6.3 | A NULL bitmap aborts transmission, except for the permitted first-fragment alternate-hop retry | [gk-J-abort](../tests/protocol/6lowpan/LowpanRecoveryExchange.test) |
| RFC8931-ACK-1 | 6 | An acknowledgment-requested fragment triggers an RFRAG-ACK of received fragments | [lowpan-030](../tests/protocol/6lowpan/LowpanSelectiveRecovery.test) |
| RFC8931-ACK-2 | 6 | ARQ use requires X on the last fragment | [gk-J-windows](../tests/protocol/6lowpan/LowpanRecoveryExchange.test) |
| RFC8931-ACK-3 | 6.2 | An acknowledgment without reverse-path state is silently dropped | [gk-J-miss](../tests/protocol/6lowpan/LowpanRecoveryExchange.test) |
| RFC8931-ARQ-1 | 6 | ARQ uses a retransmission timeout | [gk-J-timeout](../tests/protocol/6lowpan/LowpanRecoveryExchange.test) |
| RFC8931-ARQ-2 | 6 | All fragments are sent once before retries, and lost fragments are retried oldest first | [gk-J-repair](../tests/protocol/6lowpan/LowpanRecoveryExchange.test) |
| RFC8931-ECN-1 | 6 | The receiver echoes a received ECN mark at most once in the next acknowledgment | [gk-J-ecn](../tests/protocol/6lowpan/LowpanRecoveryExchange.test) |
| RFC8931-FRAG-1 | 3 | Headers outside the first recoverable fragment are not compressed | [gk-J-later-header](../tests/protocol/6lowpan/LowpanTransitFragments.test) |
| RFC8931-FRAG-2 | 4.1 | Fragment sizes fit the path minimum MTU and the first fragment reserves slack for recompression | [gk-J-coordinates](../tests/protocol/6lowpan/LowpanRecoveryExchange.test) |
| RFC8931-FRAG-3 | 5.1 | Recoverable-fragment sizes and offsets refer to the compressed datagram | [gk-J-coordinates](../tests/protocol/6lowpan/LowpanRecoveryExchange.test) |
| RFC8931-FRAG-4 | 5.1 | Sequence zero identifies the first fragment and its offset field carries datagram size | [gk-J-coordinates](../tests/protocol/6lowpan/LowpanRecoveryExchange.test) |
| RFC8931-FWD-1 | 4.4 | Changing first-fragment size adjusts the encoded datagram size | [gk-J-coordinates](../tests/protocol/6lowpan/LowpanRecoveryExchange.test) |
| RFC8931-FWD-2 | 4.4 | The first-fragment size delta is stored and applied to subsequent offsets | [gk-J-coordinates](../tests/protocol/6lowpan/LowpanRecoveryExchange.test) |
| RFC8931-FWD-3 | 6.1 | The first fragment contains the entire IPv6 header for routing | [gk-J-coordinates](../tests/protocol/6lowpan/LowpanRecoveryExchange.test) |
| RFC8931-FWD-4 | 6.1 | Retrying a datagram with smaller fragments aborts the original attempt and uses a new tag | **unsupported** — LowpanRecoverySource.cc admit partitions once. Timer retries retain the original ranges and no option restarts the datagram with smaller fragments. |
| RFC8931-PARAM-1 | 7.1 | Window size is between 1 and 32 inclusive | [gk-J-windows](../tests/protocol/6lowpan/LowpanRecoveryExchange.test) |
| RFC8931-PARAM-2 | 7.1 | Configured protocol parameter bounds are respected | [gk-J-coordinates](../tests/protocol/6lowpan/LowpanRecoveryExchange.test) |

### rfc9011

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC9011-IID-1 | 5.3 | Compute the SCHC device interface identifier from DevEUI and AppSKey | [schc-iid-figure6](../tests/unit/SchcSessionIid.test) |
| RFC9011-MULTICAST-1 | 5.6.3 and RFC 8724 §8.4.1 | Receive multicast fragments in No-ACK mode on the device | [schc-multicast-delivery](../tests/module/SchcMulticast.test), [schc-multicast-silence](../tests/module/SchcMulticast.test) |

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
| RFC9147-ACK-VECTOR | §§4 and 7 | ACK byte length and 64-bit record number fields | [dtls-ack-vector](../tests/unit/DtlsAckVector.test) |

### rfc9175

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC9175-RTAG-1 | 3 | Request-Tag 292 and separation of concurrent bodies | [coap-overlong-tag](../tests/protocol/coap/CoapBlock1ElectiveOptions.test), [radio-083](../tests/protocol/coap/Rfc9175RequestTag.test), [radio-084](../tests/protocol/coap/Rfc9175RequestTag.test), [radio-098](../tests/protocol/coapdtls/Rfc7959DtlsBlockwise.test) |
| RFC9175-TOKEN-1 | 4 | Token reuse across secure exchanges | [gk-G-tokens](../tests/protocol/coapdtls/Rfc7252DtlsReliabilityAndRekey.test) |
| RFC9175-PROXY-TAG | §3.5.3 | Client-unique Request-Tag as an option for separating proxied block-wise requests | [boundary-proxy-tags](../tests/check-profile-boundaries.py) |

### rfc9176

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RFC9176-BASE-1 | 5.3.1, 6.1 | Resolve relative targets again on update and preserve absolute targets | [rd-rebase](../tests/protocol/coap/Rfc9176RegistrationUpdate.test) |
| RFC9176-FILTER-1 | RFC 9176 6.2 and RFC 6690 4.1 | Combine an attribute prefix and another criterion in endpoint and resource lookup | [rd-filter](../tests/protocol/coap/Rfc9176RegistrationUpdate.test) |
| RFC9176-REPLACE-1 | 5, 6.1 | Replace a registration at its stable location and resolve a new link against the requester | [rd-replace](../tests/protocol/coap/Rfc9176RegistrationUpdate.test) |
| RFC9176-TYPES-1 | 5, 5.3.1, 6.2, 6.4, 9.3.1 | Expose repeated endpoint types and replace values of an updated attribute | [rd-types](../tests/protocol/coap/Rfc9176RegistrationUpdate.test) |

### rpl

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| RPL-DIO-BASE | RFC 6550 (March 2012) §§6, 6.3.1 | An unsecured DIO carries its instance, version, rank, mode, DTSN and DODAGID in the base format. | [lr-mesh-rpl-dio](../tests/unit/RplControlProfile.test) |
| RPL-DIO-CONFIG | RFC 6550 (March 2012) §6.7.6 | The DODAG Configuration option carries the selected interval, rank, objective function and lifetime fields. | [lr-mesh-rpl-config](../tests/unit/RplControlProfile.test) |
| RPL-UNKNOWN-OPTION | RFC 6550 (March 2012) §§6.7.1–6.7.2 | The RPL message decoder steps over an unknown option and accepts a single-octet Pad1. | [lr-mesh-rpl-unknown-option](../tests/unit/RplControlProfile.test) |
| RPL-DIS-SOLICITED | RFC 6550 (March 2012) §§6.2.1, 6.7.9 | The unsecured DIS codec handles the base object and decodes the Solicited Information fields. | [lr-mesh-rpl-dis](../tests/unit/RplControlProfile.test) |
| RPL-DAO-TARGET-TRANSIT | RFC 6550 (March 2012) §§6.4.1, 6.7.7–6.7.8 | The unsecured non-storing DAO encodes the acknowledgement request, sequence number, /128 Target and Transit fields. | [lr-mesh-rpl-dao](../tests/unit/RplControlProfile.test) |
| RPL-DAO-ACK-BASE | RFC 6550 (March 2012) §6.5.1 | The unsecured DAO-ACK codec carries the instance, sequence and status fields. | [lr-mesh-rpl-dao-ack](../tests/unit/RplControlProfile.test) |
| RPL-DCO-BASE | RFC 9009 (April 2021) §§4.3, 4.3.2, 5 | The unsecured DCO codec recognizes the assigned code and carries the selected base and option fields. | [lr-mesh-rpl-dco](../tests/unit/RplControlProfile.test) |
| RPL-DCO-ACK-BASE | RFC 9009 (April 2021) §§4.3.4, 5 | The DCO-ACK codec carries the supplied instance, sequence and status under the assigned code. | [lr-mesh-rpl-dco-ack](../tests/unit/RplControlProfile.test) |
| RPL-TARGET-ROVR | RFC 9010 (April 2021) §6.1 | The RPL Target codec handles the X flag and size-one ownership verifier on a /128 target. | [lr-mesh-rpl-rovr](../tests/unit/RplControlProfile.test) |
| RPL-DIO-RPI-ENABLE | RFC 9008 (April 2021) §4.1.3, Table 1 | The MOP 1 DODAG Configuration codec preserves the RPI 0x23 enable bit. | [lr-mesh-rpl-rpi-flag](../tests/unit/RplControlProfile.test) |
| RPL-DIO-COMPRESSION-ENABLE | RFC 9035 (April 2021) §3, Figure 1 | The MOP 1 DODAG Configuration codec preserves the T bit. | [lr-mesh-rpl-compression-flag](../tests/unit/RplControlProfile.test) |
| RPL-DIO-PROXY-ENABLE | RFC 9010 (April 2021) §6.2, Figure 5 | The MOP 1 DODAG Configuration codec preserves the Root Proxies EDAR/EDAC bit. | [lr-mesh-rpl-proxy-flag](../tests/unit/RplControlProfile.test) |
| RPL-COUNTER-WRAP | RFC 6550 (March 2012) §7.2 rule 2 | RPL increments wrap at both the linear and circular maxima. | [lr-mesh-rpl-counter-wrap](../tests/unit/RplControlProfile.test) |
| RPL-COUNTER-WINDOW | RFC 6550 (March 2012) §7.2 rule 3 | RPL counter ordering changes at the 16-step boundary across regions. | [lr-mesh-rpl-counter-window](../tests/unit/RplControlProfile.test) |
| RPL-SRH-6LORH | RFC 8138 (April 2017) §§3.2.2, 5.1 | The 6LoRH parser locates both ordered compressed hops in a two-entry type-0 source route. | [lr-mesh-rpl-srh-6lorh](../tests/unit/RplControlProfile.test) |
| RPL-RPI-6LORH | RFC 8138 (April 2017) §§6.1–6.3 | The RPI-6LoRH parser reads explicit instance and rank and reconstructs the zero components when elided. | [lr-mesh-rpl-rpi-6lorh](../tests/unit/RplControlProfile.test) |
| RPL-DODAG-CHOICE | RFC 6550 §§8.2.2.7 and 8.4 | DODAG choice after parent loss | [campaign-rpl-migrating-parent](../tests/check-radio-standards.py) |
| RPL-OF0-FACTOR | RFC 6552 §§4.1, 6.2, 6.3 and 7.1 | Configure the OF0 rank factor on a relay | [rpl-of0-factor](../tests/protocol/rpl/RplRankAndSourceRoute.test) |
| RPL-RH3-SWAP | RFC 6554 §§3 and 4.2 | Advance a compact three-entry type 3 route at counts 1 through 3 | [rpl-rh3-swap](../tests/protocol/rpl/RplRankAndSourceRoute.test) |
| RPL-RH3-COUNT | RFC 6554 §4.2 and RFC 4443 §§2.4 and 3.4 | Reject an excessive count and point to Segments Left | [rpl-rh3-count](../tests/protocol/rpl/RplRankAndSourceRoute.test) |
| RPL-RH3-LOOP | RFC 6554 §4.2 and RFC 4443 §3.4 | Reject separated local aliases in the routing header | [rpl-rh3-loop](../tests/protocol/rpl/RplRankAndSourceRoute.test) |
| RPL-RH3-BROADCAST | RFC 4443 §2.4(e.5) | Reject an excessive count tagged as a link-layer broadcast without an observed error | [rpl-rh3-broadcast](../tests/protocol/rpl/RplRankAndSourceRoute.test) |
| RPL-RH3-HOP | RFC 6554 §4.2 and RFC 4443 §§2.4 and 3.3 | Report expired Hop Limit on a source-routed transit packet | [rpl-rh3-hop](../tests/protocol/rpl/RplRankAndSourceRoute.test), [rpl-hop-exhaustion](../tests/protocol/rpl/RplHopLimit.test) |

### sixtisch

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| SIXTISCH-6P-ERR-VERSION | RFC 8480 (November 2018) §3.4.1 | A 6P responder returns a version-zero error Response to an unsupported version Request. | [lr-mesh-6p-version](../tests/unit/SixTischProfile.test) |
| SIXTISCH-6P-ERR-SFID | RFC 8480 (November 2018) §3.4.2 | A 6P responder returns RC_ERR_SFID echoing an unsupported SFID. | [lr-mesh-6p-sfid](../tests/unit/SixTischProfile.test) |
| SIXTISCH-6P-ADD | RFC 8137 (May 2017) §5; RFC 8480 (November 2018) §§3.1.1, 3.2.1–3.2.4, 3.3.1 | A two-step 6P ADD responder reports a usable candidate and installs the complementary receive cell after the Response ACK. | [lr-mesh-6p-add](../tests/unit/SixTischProfile.test) |
| SIXTISCH-6P-COUNT | RFC 8480 (November 2018) §§3.2.3, 3.3.4 | A 6P COUNT response gives the number of cells matching the initiator's options and neighbor identity. | [lr-mesh-6p-count](../tests/unit/SixTischProfile.test) |
| SIXTISCH-6P-LIST-EOL | RFC 8480 (November 2018) §3.3.5 | A 6P LIST reply identifies the matching cell and uses RC_EOL when it returns the last cell. | [lr-mesh-6p-list](../tests/unit/SixTischProfile.test) |
| SIXTISCH-6P-RELOCATE | RFC 8480 (November 2018) §3.3.3 | Two-step 6P RELOCATE changes the selected slot after the Response ACK. | [lr-mesh-6p-relocate](../tests/unit/SixTischProfile.test) |
| SIXTISCH-6P-DELETE | RFC 8480 (November 2018) §3.3.2 | A two-step 6P DELETE reports a peer's matching cell and removes it on success. | [lr-mesh-6p-delete](../tests/unit/SixTischProfile.test) |
| SIXTISCH-6P-CLEAR | RFC 8480 (November 2018) §3.3.6; RFC 9033 (May 2021) §3 | A 6P CLEAR ignores SeqNum mismatch, resets the neighbor counter and preserves the autonomous receive cell. | [lr-mesh-6p-clear](../tests/unit/SixTischProfile.test) |
| SIXTISCH-6P-SEQNUM | RFC 8480 (November 2018) §3.4.6 | A 6P responder keeps separate neighbor SeqNum values and wraps from 255 to 1. | [lr-mesh-6p-seqnum](../tests/unit/SixTischProfile.test) |
| SIXTISCH-MSF-AUTONOMOUS | RFC 9033 (May 2021) §3 and Appendix A | The two reference SAX examples yield the expected autonomous RX and TX coordinates and flags. | [lr-mesh-msf-autonomous](../tests/unit/SixTischProfile.test) |
| SIXTISCH-MSF-FIRST-ADD | RFC 9033 (May 2021) §§4.6 and 8 | MSF requests one TX-only cell from its selected parent and offers at least five candidates. | [lr-mesh-msf-first-add](../tests/unit/SixTischProfile.test) |
| SIXTISCH-JOIN-INFORMATION | RFC 8137 (May 2017) §5; RFC 9032 (May 2021) §2 | The Join Information codec handles an optional proxy IID, empty and 16-octet network IDs and reserved receive bits. | [lr-mesh-join-information](../tests/unit/SixTischProfile.test), [six-join-reserved](../tests/unit/SixTischJoinReserved.test) |
| SIXTISCH-6P-CONCURRENT-RESET | RFC 8480 (November 2018) §§3.4.3, 3.4.6.1, 3.4.7 and 6.2.4 Figure 38 | The responder queues RC_RESET for a second same-direction Request received before the first Response is sent. Its schedule links match the original at the checked points. | [lr-mesh-6p-concurrent-reset](../tests/unit/SixTischConcurrentRequest.test) |
| SIXTISCH-6P-THREE-STEP | RFC 8480 §§3.1.2, 3.2, 3.3.1 and 3.4.3 | Install complementary cells after a three-step ADD | [campaign-6p-peers](../tests/unit/SixTischPeerSchedules.test) |
| SIXTISCH-6P-LATE-CONFIRMATION | RFC 8480 §3.4.4 | Prevent a late confirmation from installing a cell after the wait for confirmation | [campaign-6p-timeout](../tests/unit/SixTischPeerSchedules.test) |
| SIXTISCH-6P-CLEAR-PEERS | RFC 8480 §§3.3.4, 3.3.6 and 3.4.6 | Clear negotiated cells and restart the next transaction at sequence zero | [campaign-6p-clear](../tests/unit/SixTischPeerSchedules.test) |

### tsch

| ID | Clause | Topic | Direct examples or gap |
| --- | --- | --- | --- |
| TSCH-SLOTFRAME-REPETITION | IEEE 802.15.4-2024 §§10.3.2.3.1–10.3.2.3.3 | The three-slot transmit link recurs at ASNs 4 and 7 when the five-slot link is inactive. | [lr-mesh-tsch-repetition](../tests/unit/TschProfile.test) |
| TSCH-HOPPING-FORMULA | IEEE 802.15.4-2024 §10.3.2.3.3 | The selected TSCH link uses the channel indexed by ASN plus channel offset modulo sequence length. | [lr-mesh-tsch-hopping](../tests/unit/TschProfile.test) |
| TSCH-SLOTFRAME-PRECEDENCE | IEEE 802.15.4-2024 §10.3.2.3.4 | For overlapping TSCH slotframes, a ready TX takes priority over RX, then the lower eligible handle takes priority. | [lr-mesh-tsch-precedence](../tests/unit/TschProfile.test) |
| TSCH-SYNC-IE-FORMAT | IEEE 802.15.4-2024 §10.3.9.1 | An enhanced beacon's nested Synchronization IE exposes the five ASN octets and one Join Metric octet. | [lr-mesh-tsch-synchronization-ie](../tests/unit/TschProfile.test) |
| TSCH-SLOTFRAME-LINK-IE-FORMAT | IEEE 802.15.4-2024 §10.3.9.2 | The nested Slotframe and Link IE exposes the descriptor in the TSCH beacon format. | [lr-mesh-tsch-slotframe-ie](../tests/unit/TschProfile.test) |
| TSCH-TEMPLATE-HOPPING-IE-FORMAT | IEEE 802.15.4-2024 §§10.3.9.3, 10.16.2.1 | The enhanced beacon decoder exposes nested Timeslot and Channel Hopping IEs in their defined wire forms. | [lr-mesh-tsch-template-hopping-ie](../tests/unit/TschProfile.test) |
| TSCH-TIME-CORRECTION-FORMAT | IEEE 802.15.4-2024 §10.3.8.1, Table 10-6 | The Time Correction IE carries a signed 12-bit correction and independent NACK flag. | [lr-mesh-tsch-time-correction](../tests/unit/TschProfile.test), [tsch-correction-matrix](../tests/unit/Ieee802154AckFields.test) |
