# DTLS deadlines and rejection paths · 27 December 2026

**The client sends alert 110 for an offered PSK in HelloRetryRequest.
RFC 8446 calls for 47 in this case.** The [paired fixture](../../../protocol/dtls/Rfc9147ForbiddenRetryPsk.test)
records the discrepancy. A temporary check requiring 47 failed in run 0.

All 12 cases met their fixture expectations in debug and release, including
the expected UDP bind failure. Seven fixtures and two shared helpers received
[independent reviews](reviews.csv). The [evidence](evidence.csv) replaces
seven weak claims with four standards examples and nine local checks.
The [matrix](requirements.csv) carries forward [review 14](../14/README.md)
and records the misplaced extension as related evidence only.

## Why do the two retries require different alerts?

Both clients offer a pre-shared key (PSK) with identity `inet`. A tap
replaces the server's two-byte key_share extension body and type.
The [retry helper](../../../protocol/dtls/DtlsRetryChecks.h) checks the
32-byte HelloRetryRequest random, version FE FC and nonempty cookie at
server output and client input. The fixture checks the original offer
and the exact replacement at client input before inspecting the alert.

| Extension in the edited retry | Offered by the client | Required code if sent | Observed |
| --- | --- | --- | --- |
| pre_shared_key (41) | Yes | illegal_parameter (47) | unsupported_extension (110) |
| Private extension 0xff02 | No | unsupported_extension (110) | unsupported_extension (110) |

[RFC 8446 §4.2](https://www.rfc-editor.org/rfc/rfc8446#section-4.2)
allows pre_shared_key in ClientHello and ServerHello. A recognized
extension in the wrong message has a specific alert rule. The other
case is an unsolicited response. The [cookie exception](https://www.rfc-editor.org/rfc/rfc8446#section-4.1.4)
does not apply to either replacement. [Section 6.2](https://www.rfc-editor.org/rfc/rfc8446#section-6.2)
describes unsupported_extension more broadly and clarifies that a
specified code is mandatory if an alert is sent. The comparison uses
the specific extension rule in §4.2.

The fixture requires an alert and one client error. It checks no client
establishment or delivery through the 10 ms follow-up. It does not check
peer receipt or lasting closure. A separate model correction should
change the offered-PSK case and its expectation together while keeping
the unsolicited case at 110.

## When does a competing handshake get service?

The [deadline helper](../../../protocol/dtls/DtlsArrivalDeadline.h)
starts the clock when the server receives a complete ClientHello from
port 4434. At that instant the server reports two seconds of input
processing. Its handshake timeout is one second. A second client on
port 4436 sends an otherwise fast request.

| Second arrival relative to the deadline | First server send in both DTLS versions |
| --- | --- |
| 1 ns before | At the deadline |
| 1 ns after | At the second arrival |

The server must send nothing before the second arrival. The second
client must receive the same handshake type within 10 ms of the send.
Through 2.5 seconds the first client must receive neither a type-2
handshake nor a HelloVerifyRequest. One second after establishment the
only established server handle must match the one accepted for port 4436.
These observations bound release of service without observing internal
timer state. Simultaneous arrival and expiry remain untested.

## Which retry reached the receiver?

**Cookie lifetime.** The [cookie fixture](../../../protocol/dtls/Rfc9147CookieExpired.test)
compares all cookie bytes in the original retry and the next ClientHello
at both endpoints. It matches the echo's epoch and record number. The
10 ms lifetime is local policy. [RFC 9147 §5.1](https://www.rfc-editor.org/rfc/rfc9147#section-5.1)
permits time-based invalidation and specifies illegal_parameter for an
invalid cookie. [RFC 8446 §4.2.2](https://www.rfc-editor.org/rfc/rfc8446#section-4.2.2)
requires the client to return the cookie unchanged.

| Added tap delay | Echo transit | Age from server retry output | Outcome |
| --- | ---: | ---: | --- |
| 50 ms | 52.052 ms | 54.084 ms | Fatal alert 47, no server establishment through follow-up |
| 1 ms | 3.052 ms | 5.084 ms | Both endpoints established |

Delaying only the first sequence-one send allowed another echo to arrive
after 8.159 ms of transit. Its age was already 10.192 ms. A check for
expiry alone could therefore pass without observing the intended delay.
The fixture delays every sequence-one ClientHello. It does not read the
internal cookie timestamp or test equality at the lifetime boundary.

**Heartbeat.** The [malformed request](../../../protocol/dtls/Rfc6347HeartbeatMalformedLength.test)
declares a 65,535-byte payload in a 27-byte body. The tap also flips one
token bit so that an echo of the malformed request cannot match the
valid retry. Server input must contain the exact edited bytes. A
two-second guard forbids every server send before the valid retry and
allows only one heartbeat response afterward. That response must echo
the retry's original eight bytes. This checks the observable behavior
from [RFC 6520 §4](https://www.rfc-editor.org/rfc/rfc6520#section-4).
The internal discard stage remains unknown.

## What caused the failure?

The [identity test](../../../protocol/dtls/Rfc9147NegotiationFailure.test)
follows an external PSK identity to server input. With `wrong-peer`,
the server sends fatal alert 40, the client receives it and reports a
fatal peer alert. With `inet`, both endpoints establish. The specific
alert is a local expectation for this PSK-only configuration.

The [occupied port test](../../../protocol/dtls/Rfc9147MigrationOccupiedPort.test)
requires a trace immediately before the established client requests its
driver's port 14434. The simulation must exit with status 1 and report
the exact host1 UDP bind conflict. A startup conflict on the same port
fails the trace check. Termination prevents a recovery check.

## Reproduce the checks

The [file hashes and results](affected.csv) identify the changes tested
on `7562ede0a51724bd848aed217584ea9e4d145a71` with the previously
reviewed [hello helper](../12/affected.csv). Runs used the workspace
MIoT libraries, OMNeT++ 6.5.0 and INET 4.8.0, General configuration
and seed set 0. Heartbeat and occupied port use run 0. Both deadline
fixtures, cookie expiry, retry extension and identity select runs 0 and 1.

After [building both modes](../../../../README.md#build-on-linux), run
from the repository root.

```bash
for mode in debug release; do
    cut -d, -f1 tests/reports/black-box/15/affected.csv | grep '\.test$' | MODE="$mode" xargs -n1 tests/run-test
done
```

All 16 temporary release controls compiled and were detected. Nine of
them had a passing aggregate result and failed the per-run check.

| Controls | Changes detected |
| --- | --- |
| Deadlines (4) | Move the server timeout two nanoseconds earlier or later in each version. |
| Cookies (4) | Lengthen or shorten the lifetime, delay only the first copy or change one expected retry random byte. |
| Heartbeat (2) | Restore a valid declared length to elicit an early response or invert the response payload comparison. |
| Retry extensions (2) | Require code 47 for the misplaced PSK or substitute an offered type in the unsolicited case. |
| Occupied port (2) | Force the same bind error at initialization or expect the wrong port in the diagnostic. |
| Identity (2) | Remove the successful match or expect a different fatal alert. |
