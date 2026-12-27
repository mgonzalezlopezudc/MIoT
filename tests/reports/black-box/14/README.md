# DTLS fragmentation, reassembly and malformed handshakes · 26 December 2026

**All 25 cases passed in debug and release.** Nine revised fixtures cover
12 cases. Another 13 unchanged [callers](callers.csv) exercise or compile
the fragment helper. Each of the [nine fixtures and four helpers](affected.csv)
received an [independent review](reviews.csv) before the final source and
claim fingerprints were recorded. The [evidence](evidence.csv) replaces
ten weak claims with eleven standards examples and 13 local checks.

## How much of the ClientHello arrived?

A successful connection can start with an incomplete offer. In the
[large identity test](../../../protocol/dtls/Rfc9147VersionNegotiationLargeHello.test),
the client offered DTLS 1.3 and 1.2 to a 1.2-only server. With a 57-byte
UDP payload limit, the server challenged the client for a cookie. A
diagnostic run observed 320 of the declared 566 initial bytes at server
input. The client then sent a shorter legacy ClientHello. The test checks
the 400-byte pre-shared key (PSK) identity in the later ClientKeyExchange.

| UDP limit | Cookie required | Where the test checks the identity |
| --- | --- | --- |
| 57 bytes | No | The complete initial offer contains `inet`. |
| 57 bytes | Yes | The fragmented retry completes and ClientKeyExchange contains 400 copies of `x`. |
| 82 bytes | No | The complete initial offer contains 400 copies of `x`. |

Disabling the cookie requirement alone at 57 bytes still produced a
challenge for the large offer. The paired runs change both settings.
They do not isolate either setting's effect. The challenge case allows
a complete or partial first offer and does not check the cookie contents.

The [helper](../../../protocol/dtls/DtlsFragmentedOffer.h) compares the
initial byte streams at client output and server input. In the two direct
runs it requires contiguous, nonoverlapping ranges with the same handshake
message number and total length, as described in
[RFC 9147 §5.5](https://www.rfc-editor.org/rfc/rfc9147#section-5.5).
It checks the legacy version FE FD and the configured preference FE FC
then FE FD in the supported_versions extension
([§5.3](https://www.rfc-editor.org/rfc/rfc9147#section-5.3) and
[RFC 8446 §4.2.1](https://www.rfc-editor.org/rfc/rfc8446#section-4.2.1)).
Each direction sends one ChangeCipherSpec through establishment. Markers
111 and 112 check the first application byte in each direction.

## Where is the reassembly boundary?

The [DTLS 1.2 certificate case](../../../protocol/dtls/Rfc6347ReassemblyLimit.test)
uses a 4,000-byte certificate in a 4,006-byte handshake body. At client
input the first fragment starts at zero and carries 1,175 bytes. With
1,000 or 4,005 bytes available, the client must send fatal alert 50 and
report the reassembly diagnostic within 100 ms. With 4,006 bytes, both
peers must establish within 500 ms. The middle case can hold the first
fragment but cannot hold the full body. These are local budget and timing
checks. They do not measure memory use or identify which arrival caused
rejection.

The [mutation helper](../../../protocol/dtls/DtlsFragmentTestUtils.h)
checks the success of each header edit. It independently counts the
rebuilt chunks backwards from the Ethernet frame check sequence to
verify DTLS, UDP and IPv4 lengths. It assumes one record in an unpadded
frame and does not recompute checksums.

## Which record gets acknowledged or delivered?

- **KeyUpdate.** The server receives two altered fragments with distinct
  record numbers. One test declares a two-byte message. The other places
  a byte at offset one in a one-byte message. Neither receives an ACK
  before the complete retry. A six-second guard excludes both altered
  record numbers from subsequent ACKs. The next ACK after the intact
  retry must name its epoch and number, then marker 90 must arrive.
  [RFC 9147 §7](https://www.rfc-editor.org/rfc/rfc9147#section-7)
  and [§8](https://www.rfc-editor.org/rfc/rfc9147#section-8) support the
  ACK check for the intact update. The test cannot observe buffering.
  Complete ACK silence before that retry is a local expectation.
- **Record 100.** A malformed handshake reaches the server with epoch
  bits 3 and number 100. The first drop follows in zero or one millisecond,
  depending on input service. The server then delivers valid data at
  number 100 and drops a second valid use of that number. The harness
  checks both application inputs and exactly one marker through a 20 ms
  follow-up. [Section 4.5.1](https://www.rfc-editor.org/rfc/rfc9147#section-4.5.1)
  supports the duplicate check. Reuse after malformed handshake input is
  a local regression check. The observations reveal neither internal
  replay state nor the outcome of cryptographic processing.

## Does each connection use its own negotiated parameters?

The [profile helper](../../../protocol/dtls/DtlsCertificateProfile.h)
checks each server independently. A correct value from another connection
can no longer satisfy a missing observation.

| Server | Suite | Group | Modeled signature bytes | Finished bytes |
| --- | --- | --- | ---: | ---: |
| 0 | AES-256-GCM, SHA-384 | secp256r1 | 256 | 48 |
| 1 | ChaCha20-Poly1305, SHA-256 | X25519 | 64 | 32 |
| 2 | AES-128-GCM, SHA-256 | secp256r1 | 256 | 32 |

The selected hash determines the Finished length
([RFC 8446 §4.4.4](https://www.rfc-editor.org/rfc/rfc8446#section-4.4.4)
and [Appendix B.4](https://www.rfc-editor.org/rfc/rfc8446#appendix-B.4)).
The tests inspect typed lengths without verifying signatures or Finished
contents. Under the 512-byte cap each server sends contiguous fragments
covering a 521-byte Certificate. In the larger profile, all three full
1,178-byte payloads arrive before the clients try 1,179 bytes. Each client
then reports one limit error. The servers still have one delivery each
100 ms later.

The [matrix](requirements.csv) carries forward [review 13](../13/README.md)
and adds a topic for Finished length. Examples cover only the roles and
conditions in the [evidence rows](evidence.csv).

## Reproduce the checks

The reviewed sources were tested against
`272258d3917cd6a77fe0fa2418889f1cadf1b811` with the workspace MIoT
libraries, OMNeT++ 6.5.0 and INET 4.8.0. All cases use General and seed
set 0. The budget fixture selects runs 0 through 2 and the large offer
selects 0 and 1. The other 20 fixtures select run 0.

After [building both modes](../../../../README.md#build-on-linux), run
from the repository root.

```bash
for mode in debug release; do
    cut -d, -f1 tests/reports/black-box/14/{affected,callers}.csv |
        grep '\.test$' | MODE="$mode" xargs -n1 tests/run-test
done
```

All 17 temporary release controls compiled and were detected.

| Controls | Changes detected |
| --- | --- |
| Envelope and budget (2) | Add one to the UDP length or give the middle case the full budget. |
| KeyUpdate (3) | Change the declared total, offset or expected ACK number. |
| Current handshake (3) | Use number 101 for valid data in either timing profile or expect the wrong duplicate drop code. |
| Version negotiation (4) | Change either expected identity, change the first expected version or allow the sender one extra byte. |
| Certificate profiles (5) | Change the expected group, signature length, Finished length or certificate total, or make the oversize probe fit. |

In the budget control only run 1 failed. The per-run checker rejected
the result even though the aggregate output reported success.
