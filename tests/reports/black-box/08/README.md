# CoAP and CoAP over DTLS · 26 December 2026

**All 13 revised fixtures passed in debug and release.** The
[13 independent reviews](reviews.csv) cover [27 claims](evidence.csv).
Thirteen demonstrate specific standards rules and 14 check local behavior.
The earlier versions had 16 weak claims. Each reviewer first traced one
fixture and its test helpers, then checked the proposed claims against
the final source and applicable specifications.

## What the tests distinguish

- **Two uploads can finish with the right final value even if the first
  write was wrong.** The [protected blockwise test](../../../protocol/coapdtls/Rfc7959DtlsBlockwise.test)
  sends 1024 A bytes and 1024 C bytes to the same resource. It checks
  both uploads start on one association before either finishes. Each
  uses its own stable Request-Tag. The test compares the resource after
  every 256-byte block, including both final writes.
  [RFC 9175 §3.3](https://www.rfc-editor.org/rfc/rfc9175#section-3.3)
  separates operations with different tag lists. Accepting both uploads
  and committing each atomically are choices in this scenario.
- **A retry must correspond to the earlier message.** The
  [notification test](../../../protocol/coap/Rfc7641ObserveNotifications.test)
  compares message ID, token, body and entity tag (ETag) while the Observe
  value advances. The [protected PUT](../../../protocol/coapdtls/Rfc7252DtlsReliabilityAndRekey.test)
  must repeat the same CoAP bytes at offsets 0.5 and 1.5 seconds.
  [RFC 7252 §4.2](https://www.rfc-editor.org/rfc/rfc7252#section-4.2)
  specifies doubling. The short initial timeout is a local choice.
  The probe sees CoAP sends before DTLS protection.
- **An empty table after stop means little unless it held state first.**
  The [DTLS lifecycle test](../../../protocol/coapdtls/CoapDtlsLifecycle.test)
  requires one observer and a partial upload before stop. In a separate
  phase it reads back the changed temperature of 99C before crash and
  the initial 20C after restart. The session changes, so reuse of a
  message ID cannot establish that the duplicate cache was cleared.
- **A delayed response has to reach the restarted client.** The
  [UDP lifecycle test](../../../protocol/coap/CoapLifecycle.test)
  holds a real reply at the original server and checks its arrival after
  restart. The client must neither complete nor continue that transfer
  before the next GET. This leaves an overlapping new exchange untested.

## Finding a standards example

Search the [matrix](requirements.csv) by topic. Each example ID links
a catalog entry to a particular check. Look up revised IDs in
[this review](evidence.csv) and unchanged IDs in [review 03](../03/evidence.csv).
A related test exercises the topic without demonstrating the rule.
The counts include earlier evidence and retain the original catalog scope.
They measure examples, not full protocol compliance.

| Catalog | Examples in review 03 | Examples now | Related only | Unlinked | Total |
| --- | ---: | ---: | ---: | ---: | ---: |
| [RFC 7252 · CoAP](https://www.rfc-editor.org/rfc/rfc7252) | 17 | 19 | 3 | 4 | 26 |
| [RFC 7641 · Observe](https://www.rfc-editor.org/rfc/rfc7641) | 3 | 4 | 1 | 2 | 7 |
| [RFC 7959 · Blockwise transfer](https://www.rfc-editor.org/rfc/rfc7959) | 4 | 5 | 1 | 1 | 7 |
| [RFC 9147 · DTLS 1.3](https://www.rfc-editor.org/rfc/rfc9147) | 13 | 13 | 0 | 0 | 13 |
| [RFC 9175 · Request-Tag and token reuse](https://www.rfc-editor.org/rfc/rfc9175) | 1 | 1 | 0 | 1 | 2 |

Four entries gained their first examples. They cover the fixed header,
extended option fields, notification of changes and the block number,
more-blocks flag and size exponent (NUM, M and SZX). For DTLS, the
[handshake probe](../../../protocol/coapdtls/Rfc7252DtlsHandshakeAndExchange.test)
checks the cookie echo in typed messages before the first GET. The
[Observe probe](../../../protocol/coapdtls/Rfc7641DtlsObserve.test) checks
six ordered deliveries across a change in record epoch bits. That local
check leaves acknowledgment of the key update unverified.

## Run results

The input was `f6f5d5fd3dd117c46e695d801360ad6d4e267ffa` with the
[listed fixture revisions](affected.csv), OMNeT++ 6.5.0 and INET 4.8.0.
The source hashes identify the tested files. The review fingerprints
also cover the claims. Each build ran General run 0 with seed set 0
for each fixture. The [earlier full debug run](../05/README.md#run-results)
predates these changes.

After [building both modes](../../../../README.md#build-on-linux), run
from the repository root.

```bash
for mode in debug release; do
    tail -n +2 tests/reports/black-box/08/affected.csv | cut -d, -f1 | MODE="$mode" xargs -n1 tests/run-test
done
```

## Negative controls

Each temporary release copy changed one observation, stimulus or expectation.
All 13 compiled and failed at a relevant check. These controls demonstrate
that the comparisons execute in release.

| Fixture | Change rejected |
| --- | --- |
| CoapLifecycle | Flip one bit of the expected token for the held reply. |
| Rfc7252CongestionAdmission | Move the expected expiry one simulation tick later. |
| Rfc7252MessageEncoding | Expect 300 s bytes in place of 300 r bytes. |
| Rfc7252ResponseMatching | Expect eight 01 bytes after token wrap. |
| Rfc7641ObserveCancellation | Move just the last expected retry one second later. |
| Rfc7641ObserveNotifications | Flip a bit of the saved ETag before matching the retry. |
| Rfc7959Block1Upload | Shift the expected block number by five bits instead of four. |
| Rfc7959Block2Download | Expect 31 payload bytes in a negotiated 32-byte block. |
| CoapDtlsLifecycle | Expect 31 retained bytes before stop. |
| Rfc7252DtlsHandshakeAndExchange | Require a different cookie in the second ClientHello. |
| Rfc7252DtlsReliabilityAndRekey | Expect the first retry at 501 ms. |
| Rfc7641DtlsObserve | Change only the fourth expected temperature. |
| Rfc7959DtlsBlockwise | Expect 1024 X bytes at the first concurrent commit. |
