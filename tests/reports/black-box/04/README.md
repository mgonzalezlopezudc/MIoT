# DTLS and CoAP follow-up · 26 December 2026

Three fixtures failed in debug at `6899aa57782e084c02d6990a0557aa804c46167f`.
All three passed in debug and release after the [four model files](sources.csv)
changed. The test sources, helpers and claims were identical in both builds.
The [original audit](../03/README.md#expectations-and-observations) records
the failing inputs and responses.

## What changed

- [DTLS 1.2 connection IDs](../../../protocol/dtls/Rfc9146MigrationNoPermission.test).
  The receiver used to drop application data when it could not probe a
  new peer address. [RFC 9146 §6](https://www.rfc-editor.org/rfc/rfc9146.html#section-6)
  separates delivery from the decision to change the return address.
  The server now delivers marker 1 from the changed UDP port after the
  usual connection ID, record and replay checks. It confirms no new path
  and marker 2 reaches the original socket. The fallback requires an
  established association and the same local address and port.
- [DTLS 1.2 identity encoding](../../../unit/Dtls12HandshakeSerializer_1.test).
  The codec accepts the zero-length pre-shared key identity
  `00 00` in both directions. It still rejects `00 01` without the
  declared byte. [RFC 4279 §2](https://www.rfc-editor.org/rfc/rfc4279.html#section-2)
  permits that empty vector. The client still requires a nonempty
  configured identity when initiating a PSK exchange.
- [CoAP Block1 uploads](../../../protocol/coap/CoapBlock1ElectiveOptions.test).
  The server uses Size1 as an estimate for admission. The block offsets,
  actual byte count and M bit determine completion under
  [RFC 7959 §4](https://www.rfc-editor.org/rfc/rfc7959.html#section-4).
  It also ignores a nine-byte Request-Tag because the option is elective
  and exceeds the length in [RFC 9175 §3.2.1](https://www.rfc-editor.org/rfc/rfc9175.html#section-3.2.1).
  [RFC 7252 §§5.4.1 and 5.4.3](https://www.rfc-editor.org/rfc/rfc7252.html#section-5.4.3)
  govern this case. The control, a 60-byte estimate and the overlong
  tag all produced 2.31 then 2.04 and stored exactly 42 bytes.

## Verification

All 31 selected protocol and codec fixtures passed in debug. The
[native results](native.csv) cover reruns with OMNeT++ 6.5.0
and stock INET 4.8.0. A blank cell means the fixture was outside that
selection. Each row counts one fixture, including all its requested runs.
Use the [debug runner](../../../README.md#simulations) for the full set of
assertions. Release removes native `ASSERT` expressions.

Two additional debug launches of the unchanged connection ID fixture
disabled `migrationEnabled` and `heartbeatEnabled` separately on
`host2.app[0].dtls`. Both runs delivered the data and replied to the
original port. The DTLS 1.3 path policy is unchanged.

Both builds passed all 20 example simulations. The separate
[truncated capture check](../01/README.md#what-failed) still failed at
the comparison against the three expected bytes. The earlier full-suite
count remains historical.

To repeat the selected runs, build each mode as described in the
[project guide](../../../../README.md#build-on-linux). In a debug build,
run the following from the repository root. The command includes the
known capture failure and returns a nonzero status while it persists.

```bash
tail -n +2 tests/reports/black-box/04/native.csv | cut -d, -f1 | MODE=debug xargs -n1 tests/run-test
```
