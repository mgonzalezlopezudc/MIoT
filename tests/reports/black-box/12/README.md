# DTLS early data and resumption · 26 December 2026

**All 16 cases passed in debug and release.** Thirteen fixtures and two
shared helpers received [independent reviews](reviews.csv). Reviewers
traced each test before seeing the proposed claims and checked the final
source and claim fingerprints. The [evidence](evidence.csv) replaces
13 weak claims with five standards examples and 15 local regression checks.

## When does early admission lead to delivery?

An application can ask to send data before a resumed connection finishes
its handshake. A positive status means the server agreed to process early
data. It does not confirm receipt of a particular datagram. In the first
three cases below the client gets a positive status and the server driver
reports only ordinary marker 47 by the final checkpoint.

| Case | What reaches the server |
| --- | --- |
| [Before ClientHello](../../../protocol/dtls/Rfc9147EarlyDataBeforeHello.test) | The early record arrives first. Its sequence matches the record at the tap. The tap delays ClientHello by 50 ms and the early record by 1 ms. |
| [After Finished](../../../protocol/dtls/Rfc9147EarlyDataLate.test) | The matching early record arrives after Finished, establishment and ordinary delivery. The marker check follows 100 ms later. |
| [Lost](../../../protocol/dtls/Rfc9147EarlyDataLoss.test) | The tap matches and drops the early record. The server sees ClientHello and no application record with epoch bits 1 during a two-second guard. |

Two further cases exercise the rules in [RFC 8446 §4.2.10](https://www.rfc-editor.org/rfc/rfc8446#section-4.2.10).

- **Suite selection.** The [paired runs](../../../protocol/dtls/Rfc9147EarlyDataChangedSuite.test)
  start with suite 0x1301. The tap restricts the new offer to one suite.
  Both runs resume using the first identity, which matches the issued
  ticket. An early application record reaches the server in both runs.
  Keeping 0x1301 permits early acceptance and the server delivers marker
  46. Selecting 0x1303 requires rejection. The server omits the early
  indication from EncryptedExtensions and delivers only ordinary marker 47.
  The tap edits a typed offer without recomputing its binder. This tests
  the simulated negotiation and callbacks.
- **Cookie retry.** The [retry test](../../../protocol/dtls/Rfc9147EarlyDataHrr.test)
  identifies HelloRetryRequest by its fixed random field. The next
  ClientHello must copy the [cookie](https://www.rfc-editor.org/rfc/rfc8446#section-4.2.2)
  byte for byte and omit the original early indication. Both peers report
  resumption. The test checks the offer and the rejection callback without
  requiring arrival of an early application record.

In the [connection ID test](../../../protocol/dtls/Rfc9147ConnectionIdEarlyData.test),
the client requests a spare identifier before closing the original
connection. Otherwise the two peers can choose identical values, hiding
a direction error. The test requires distinct new values and checks one
ordinary record in each direction against the recipient's advertised ID.
[The extension](https://www.rfc-editor.org/rfc/rfc9146#section-3) defines
the direction. The eight-byte length and distinct values are local choices.

## What did the peer actually offer on retry?

| Comparison | Observation |
| --- | --- |
| [DTLS 1.3 ticket processing](../../../protocol/dtls/Rfc9147ResumptionReceiveDeadline.test) | A delay sample coincides with ticket arrival. With a 500 ms timeout, the 100 ms run offers the ticket and resumes. The 1 s run shows no detected PSK extension and both peers report full setup. Neither service completion nor expiry is directly visible. |
| [Legacy ticket in 1.3](../../../protocol/dtls/Rfc6347ResumptionCrossVersionLegacyTicket.test) and [modern ticket in 1.2](../../../protocol/dtls/Rfc6347ResumptionCrossVersionModernTicket.test) | Two clients receive distinct tickets. The server sees the other version's ticket on retry. The client sees a Certificate and both peers report full setup. The trace cannot identify the cause of fallback. |
| [Original or changed ticket](../../../protocol/dtls/Rfc6347ResumptionUnknownTicket.test) | The server receives the expected 16 bytes in both runs. Only the unchanged identity resumes. Flipping one bit adds a second ServerHelloDone and ClientKeyExchange. |
| [Malformed ticket](../../../protocol/dtls/Rfc6347ResumptionMalformedTicket.test) | The tap appends 0x7f to the ticket array while leaving the chunk length unchanged. The client sees 17 bytes before one error. The same bytes reach the server on retry with an injected session ID. Both peers report full setup. This result is specific to the modeled malformed input. |

The [lost renewal](../../../protocol/dtls/Rfc6347ResumptionLoss.test)
also checks two different numbering rules. [RFC 6347 §4.2.2](https://www.rfc-editor.org/rfc/rfc6347#section-4.2.2)
keeps the handshake message sequence on retransmission and requires a new
record sequence. The first renewal at the tap and the next server send
must carry the same 16 bytes and message sequence. The first ticket at
client input after reopening must match the new record.

With tickets disabled, the [session ID fixture](../../../protocol/dtls/Rfc6347ResumptionSessionId.test)
saves the original server ID and checks it in both resumed hellos.
It follows [RFC 5246 §7.3, figure 2](https://www.rfc-editor.org/rfc/rfc5246#section-7.3)
at the receiving endpoints. The server sends ChangeCipherSpec then
Finished, followed by the same pair from the client. The typed headers
show the transition from epoch zero to one. The fixture does not verify
Finished contents.

The [matrix](requirements.csv) carries forward the topics from
[review 11](../11/README.md) and adds four local entries for early data,
CID direction, retransmission numbering and abbreviated setup. The
[evidence](evidence.csv) identifies the clauses and limits for each
new example. None of these examples establishes full RFC conformance.

## Reproduce the checks

The [file hashes and results](affected.csv) identify the test changes on
`0818a6bc6557517e79f6ec51889d1b08934c4ae0` with the previously reviewed
[DTLS 1.3 ticket helper](../11/affected.csv). Runs used the workspace
MIoT libraries with OMNeT++ 6.5.0 and INET 4.8.0. All runs used General
and seed set 0. The suite, processing delay and changed-ticket comparisons
each select runs 0 and 1. The other ten fixtures select run 0.

After [building both modes](../../../../README.md#build-on-linux), run
from the repository root.

```bash
for mode in debug release; do
    cut -d, -f1 tests/reports/black-box/12/affected.csv | grep '\.test$' | MODE="$mode" xargs -n1 tests/run-test
done
```

All 13 temporary release controls compiled and failed as intended.

| Controls | Changes detected |
| --- | --- |
| Early arrival, late arrival and loss | Let ClientHello arrive first, expect the wrong record sequence or deliver the dropped record. |
| Suite, retry and CID | Require an early indication with the changed suite, flip a saved cookie byte or expect the original client CID on the reply. |
| Processing delay and both cross-version offers | Expect a ticket after slow processing or change the substituted identity in either direction. |
| Four DTLS 1.2 cases | Expect the old renewal record number, remove the extra malformed byte, alter the saved session ID or restore the original ticket in the changed run. |

For the three paired controls the first run passed and the second failed.
The per-run checker rejected each even though the aggregate output contained
a success marker.
