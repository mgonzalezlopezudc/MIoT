# PCAP reader follow-up · 26 December 2026

**Both current capture fixtures passed in debug and release.** Stock
INET 4.8.0 still pads a three-byte capture of a five-byte ACK with two
zeros. The [MIoT reader](../../../../INTEGRATION.md#read-truncated-pcap-records-with-inet-480)
returns only the three captured bytes and marks them incomplete.

## What was measured

The [earlier run](../01/README.md#what-failed) stopped at the first
truncated record. Its later radiotap checks never ran. Two independently
reviewed fixtures now distinguish the stock and opt-in reader contracts.
Both use explicit runtime comparisons in both builds.

| Fixture | Observations | Debug | Release |
| --- | --- | --- | --- |
| [Ieee802154Capture_1](../../../unit/Ieee802154Capture_1.test) | Stock INET writes and reads one complete ACK per link type, 195 and 230. Both preserve the 1.25 s timestamp, protocol, FCS indication and bytes through MIoT frame decoding and re-encoding. | Pass | Pass |
| [MiotPcapReader](../../../unit/MiotPcapReader.test) | The adapter returns complete and shortened payloads with the expected metadata. It strips synthetic radiotap headers, reads consecutive records in each byte order and rejects the selected malformed records. | Pass | Pass |

A shared writer and reader bug could survive the complete-frame check.
The second fixture also constructs classic PCAP byte streams independently
of the writer. It checks the stripped bytes of a synthetic radiotap
payload without interpreting the payload as an 802.11 frame.
These are focused regression results. The full suite was not rerun
for this report.

## Repeat the checks

The runs used OMNeT++ 6.5.0 and INET 4.8.0 at
`d32fbda99f64004f9797f40da6626b1b390cf033`. The [input hashes](sources.csv)
identify the MIoT changes relative to `eaecb5860b6ad87f30d95caeff58571a5a9a7c90`.
Run from the MIoT root with both dependency builds available.

```bash
source setenv
for mode in debug release; do
    make -j4 MODE="$mode" || break
    MODE="$mode" tests/run-test tests/unit/Ieee802154Capture_1.test \
        tests/unit/MiotPcapReader.test || break
done
```

## Reproduce the stock INET failure

Use a checkout containing the original fixture revision. Export that
fixture under `out/` so the current tests stay in place.

```bash
source setenv
probe=$(mktemp -d "$MIOT_ROOT/out/stock-pcap.XXXXXXXX")
git show eaecb5860b6ad87f30d95caeff58571a5a9a7c90:tests/unit/Ieee802154Capture_1.test \
    > "$probe/Ieee802154Capture_1.test" &&
    MODE=debug tests/run-test "$probe/Ieee802154Capture_1.test"
```

The command exited with status 1 and printed
`Truncated PCAP: captured=3, returned=5` before and after the MIoT
adapter was built. The original fixture constructs INET's reader directly.
The failure shows why callers need to select the adapter explicitly.
