# How many samples fit in one DTLS association?

A client sends a sample every half second. Increase the certificate
size to 8,192 bytes and the handshake spills across several datagrams.
The server still receives all 20 samples in ten seconds.

In [DtlsNetwork](DtlsNetwork.ned) two hosts share an Ethernet link.
The client source feeds datagrams to `DtlsApp`. The server adapter
hands them to a sink. All 20 samples use the same association, so
look at the setup traffic to see what the larger certificate cost.

![A cookie exchange and handshake precede a series of datagrams.](../../doc/src/users-guide/figures/dtls-record.svg)

After [building and activating MIoT](../../README.md#build-on-linux),
run the following commands in `examples/dtls`.

```sh
out=$(mktemp -d)
for c in Basic Certificate Fragmentation LossyHandshake ProcessingCost Ipv6; do
    miot --release -u Cmdenv -c "$c" -r 0 --result-dir="$out"
done
opp_scavetool query -l -T s \
    -f 'name =~ "associationEstablished:count" OR name =~ "packetReceived:count"' \
    "$out"/*.sca
```

## Where does the time go?

Start at `server.app[0].dtls`. In `Basic` one establishment precedes 20
received application datagrams in ten seconds. Follow the [configuration
changes](omnetpp.ini) to separate setup from delivery.

* `Certificate` replaces the pre-shared key (PSK) profile with modeled
  certificate messages. `Fragmentation` raises the certificate size to
  8,192 bytes and lowers the UDP payload limit to 500 bytes. Compare
  the handshake traffic. Both runs still deliver 20 samples.
* `LossyHandshake` adds a packet error probability of 0.15 and runs for
  30 s. The handshake can retry. Of the 60 samples due in that interval,
  50 reach the server with seed set 0.
* `ProcessingCost` reduces the sample interval to 1 ms. Output protection
  alone takes 2 ms. The server receives 4,949 datagrams and the run ends
  with work queued. Compare processing delays as well as delivery counts.
* `Ipv6` keeps the source schedule and changes the network layer.

The default model uses `EncryptedChunk` with declared UDP checksums and
Ethernet frame checks. For computed checksums use `dtls.serializeRecords`
at both ends. The [simulation bytes](../../INTEGRATION.md#dtls-on-byte-oriented-links)
contain visible data. Neither representation performs encryption,
authentication or certificate verification.

## Does a change of path require a new handshake?

The [scripted network](DtlsScenarioNetwork.ned) includes a scenario manager.
Run `miot --release -u Cmdenv -c Migration -r 0` here. The script asks for
a spare connection ID (CID) at 1 s and rebinds the client UDP socket to
port 44001 at 2 s. Each endpoint validates the path and keeps the original
association. Compare this with closing and reopening the socket.

| Configuration | What to check |
| --- | --- |
| `Reconnect` | Close at 2 s and reopen at 2.5 s. Both peers establish twice and resume on the second handshake. A sample can fall in the closed interval. |
| `EarlyData` | During resumption the client offers 32 bytes early. The server allows early data and disables cookies. Look for one accepted status. Rejection would leave any retry to the application. |
| `DeferredAuthentication` | With certificates and post-handshake authentication enabled, the server asks at 2 s. Look for one successful result on the same association. |
| `AlgorithmCost` | The certificate profile uses AES-256/SHA-384 and P-256. The 2 ms output and 1 ms input costs are model inputs. The external PSK profile requires SHA-256. |
| `Legacy` | DTLS 1.2 uses a fixed PSK/GCM profile with 37 bytes of record overhead. |
| `MixedVersions` | The dual-version client selects 1.2 with a 1.2-only server. Check delivery and 37 bytes of overhead. |
| `LegacyReconnect` | Both peers resume with a 1.2 ticket on the same reconnect schedule. |
| `LegacyMigration` | Static RFC 9146 IDs allow the rebind without a spare request. Check both path callbacks and 46 bytes of overhead. |

## How large can the next datagram be?

![An 828-byte outgoing MTU leaves 770 application bytes with a CID.](../../showcases/dtls/doc/budget.svg)

In `PathMtu` a [router](DtlsRoutedNetwork.ned) limits packets toward
the server to 828 bytes. GlobalArp and automatic routing select the path.
The IPv4 error quotes 96 bytes. The client confirms a UDP payload limit
of 800 bytes, leaving 770 for the sample. The reverse path has its own
limit. The [showcase](../../showcases/dtls/doc/index.rst) removes the CID.

## Check all sixteen configurations

From the repository root, choose new output directories. Build matching
INET and MIoT libraries for each mode you use.

```sh
out=$(mktemp -d)
python3 examples/dtls/verify.py --mode release --output "$out/release"
python3 examples/dtls/verify.py --mode release --serialize-records --output "$out/bytes"
python3 examples/dtls/verify.py --mode debug --output "$out/debug"
```

Use `--configs Migration LegacyMigration` to select only the two moves.
[verify.py](verify.py) exports engine scalars with `opp_scavetool`, checks
for missing or ambiguous results, association failures, missing delivery
and scenario-specific outcomes. Compare the endpoint values in `report.json`
with the commands, logs, scalars and CSV exports. A single seed checks
the examples. The [protocol tests](../../tests/protocol/dtls/) exercise
specific exchanges and failure cases.

For a path that changes during the run, use a matching debug build.

```sh
tests/run-test tests/protocol/dtls/{Rfc9147PathMtuMigration,Rfc6347PathMtuMigration,Rfc6347PathMtuMigrationIpv6}.test
```

These fixtures lower the router MTU and move the interface. Check that the
handle survives, the limit resets, an oversized queued packet is refused
and a fitting packet arrives. IPv4 updates the gateway and interface.
The IPv6 fixture suppresses feedback because explicit interface selection
in this checkout emits Ethernet broadcasts. It checks a conservative
limit. See the [path tests](../../tests/protocol/dtls/dtls12-paths.md)
for addresses, routes and expected budgets.
