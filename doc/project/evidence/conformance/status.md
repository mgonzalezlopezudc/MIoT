# MIoT conformance by profile

The [register](../../../../tests/quality/requirements.csv) contains **638 requirements**. Each appears once, including entries that cite several [editions](../standard/index.md). Counts describe the selected register. Different projects use different units, so these totals cannot measure relative compliance.

| Dimension | Register counts |
| --- | --- |
| Applicability | outside 12 · selected 626 |
| Sources | pinned 638 |
| Evidence | example 614 · none 23 · related 1 |
| Execution | recorded 614 · unlinked 24 |
| Verdict | missing 10 · unassessed 628 |

An example records a reviewed observation for selected inputs. Partial scope can refer to a profile limit. Neither establishes a requirement verdict. Recorded means each direct example file matches a [reviewed run](../../../../tests/reports/README.md) by SHA-256. The reader uses review 57 and paired debug and release results from review 60 onward. The [offline capture checks](../../../../tests/reports/black-box/61/sender.csv) match both the checker and the originating fixture. Some means only a subset matches. Inspect the exported run records for outcomes. A file match establishes neither a common build nor execution of every branch.

Selected means the register addresses that behavior within its stated scope. A pin identifies the archived edition. Unlinked means this report has no matching run record. Missing denotes an absent or unexposed capability. Unassessed preserves an open verdict, including rows outside the selected profile.

## Verification depth

| Profile | Scope | Target | Achieved |
| --- | --- | --- | --- |
| [CoAP over UDP and DTLS](depth.md#application-protocols) | live messaging and extensions | edge | undeclared |
| [MQTT 3.1.1](depth.md#application-protocols) | live client and broker over TCP | core | undeclared |
| [MQTT 5.0](depth.md#application-protocols) | live client and broker over TCP | core | undeclared |
| [MQTT-SN 1.2](depth.md#application-protocols) | live sensor and gateway | core | undeclared |
| [LwM2M 1.2.2](depth.md#application-protocols) | live UDP registration and reads | core | undeclared |
| [DTLS](depth.md#transport-and-network) | live 1.2 and 1.3 protocol state | edge | undeclared |
| [IPv6 and 6LoWPAN](depth.md#transport-and-network) | live adaptation and forwarding | core | undeclared |
| [RPL](depth.md#transport-and-network) | live routing control and recovery | core | undeclared |
| [IEEE 802.15.4](depth.md#radio-and-scheduling) | live MAC and PHY service | core | undeclared |
| [TSCH and 6TiSCH](depth.md#radio-and-scheduling) | live cell scheduling and 6P | core | undeclared |
| [Bluetooth LE 5.4](depth.md#radio-and-scheduling) | live link layer and enhanced channels | core | undeclared |
| [LoRaWAN 1.0.4](depth.md#radio-and-scheduling) | live Class A exchanges | core | undeclared |
| [IEEE 802.11-2024 HaLow](depth.md#radio-and-scheduling) | live restricted access windows | survey | undeclared |
| [CoAP over UDP and DTLS](../model/coap/coverage.md#achieved-level) | original CoAP branch | edge | edge |
| [IEEE 802.15.4](../model/ieee802154/conformance.md#scope-and-result) | INET survey 2026-09-18 | survey | survey |
| [DTLS](../model/dtls/coverage.md) | original model ledger | undeclared | undeclared |
| [6LoWPAN](../protocol/6lowpan/standards.md) | capability inventory | undeclared | undeclared |

Each [declaration](depth.csv) applies only to its [documented scope](depth.md). Record the target before a pass. An achieved level requires catalog coverage and the observations specified for that level. A failing run can contribute to depth. A passing example alone cannot establish it.

| Level | Evidence needed within the declared scope |
| --- | --- |
| 1 Survey | Identify editions and map the model claims, including obsolete claims. |
| 2 Core | Catalog all mandatory normal paths and boundaries. Run each check and record a verdict. |
| 3 Edge | Cover all mandatory statements, including prohibitions, with fault and negative checks. |
| 4 Dynamics | Cover timers and control loops with explicit tolerances and appropriate measurements. |
| 5 Complete | Cover all options and states, with no unverified behavior left in scope. |

## Register breakdown

The group follows the local register. Run links count rows with at least one matching record. The last column preserves local classifications.

| Group | Rows | Selected | Run links | Local status |
| --- | ---: | ---: | ---: | --- |
| ble54 | 16 | 16 | 16 | example 16 |
| ieee80211-2024 | 1 | 1 | 1 | example 1 |
| ieee802154 | 97 | 97 | 96 | example 96 · unsupported 1 |
| lorawan104 | 11 | 11 | 11 | example 11 |
| lwm2m122 | 7 | 7 | 7 | example 7 |
| mqtt-sn-v1.2 | 21 | 21 | 21 | example 21 |
| mqtt311 | 141 | 134 | 131 | example 131 · outside 7 · unsupported 3 |
| mqtt5 | 44 | 44 | 44 | example 44 |
| rfc4944 | 20 | 20 | 19 | example 19 · unsupported 1 |
| rfc5246 | 1 | 1 | 1 | example 1 |
| rfc5746 | 2 | 2 | 2 | example 2 |
| rfc6282 | 26 | 26 | 25 | example 25 · unsupported 1 |
| rfc6347 | 3 | 3 | 3 | example 3 |
| rfc6520 | 1 | 1 | 1 | example 1 |
| rfc6690 | 3 | 3 | 3 | example 3 |
| rfc6762 | 1 | 1 | 1 | example 1 |
| rfc6775 | 22 | 21 | 21 | example 21 · outside 1 |
| rfc7252 | 26 | 26 | 26 | example 26 |
| rfc7641 | 7 | 7 | 7 | example 7 |
| rfc7959 | 7 | 7 | 7 | example 7 |
| rfc8025 | 7 | 7 | 7 | example 7 |
| rfc8066 | 7 | 5 | 4 | example 4 · outside 2 · unsupported 1 |
| rfc8200 | 33 | 33 | 32 | example 32 · unsupported 1 |
| rfc8422 | 1 | 1 | 1 | example 1 |
| rfc8446 | 11 | 11 | 11 | example 11 |
| rfc8505 | 19 | 19 | 17 | example 17 · implemented 1 · unsupported 1 |
| rfc8724 | 2 | 2 | 2 | example 2 |
| rfc8899 | 2 | 2 | 2 | example 2 |
| rfc8930 | 9 | 7 | 6 | example 6 · implemented 1 · outside 2 |
| rfc8931 | 18 | 18 | 17 | example 17 · unsupported 1 |
| rfc9011 | 2 | 2 | 2 | example 2 |
| rfc9147 | 17 | 17 | 17 | example 17 |
| rfc9175 | 3 | 3 | 3 | example 3 |
| rfc9176 | 4 | 4 | 4 | example 4 |
| rpl | 23 | 23 | 23 | example 23 |
| sixtisch | 16 | 16 | 16 | example 16 |
| tsch | 7 | 7 | 7 | example 7 |

## Reproduce

From the project checkout, use the shared tool to check this summary and export one row per register entry into a new CSV. The command uses local evidence without starting a simulation. Refresh this page with `--write` after reviewing changes.

```sh
../standards-tools/bin/standards-conformance . --export out/conformance-register.csv
```
