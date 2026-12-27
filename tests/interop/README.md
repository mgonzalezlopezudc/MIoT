# Reproduce the reference packets

The native tests use fixed bytes so the normal suite can run offline. These
optional generators reconstruct the external inputs. They never update a test.
See [review 34](../reports/black-box/34/peers.csv) for the corresponding
fixture, observation and limit in each protocol.

Run from the root with Python 3.12, uv, TShark and text2pcap 4.6.4 and
OpenSSL 3.5.5. The OpenSSL build and local configuration can affect the
ClientHello length. The receiver binds only to IPv4 loopback. The other
generators use no network connection. uv may download Python packages.

```bash
mkdir -p out
dest=$(mktemp -d out/peers.XXXXXXXX)
t=tests/interop
uv run --no-project --with paho-mqtt==2.1.0 python "$t/paho_packets.py" >"$dest/paho.txt"
uv run --no-project --with aiocoap==0.4.18 python "$t/coap_packets.py" >"$dest/coap.txt"
uv run --no-project --with scapy==2.6.1 python "$t/ble_packets.py" >"$dest/ble.txt"
uv run --no-project --with scapy==2.6.1 python "$t/lorawan_packets.py" >"$dest/lorawan.txt"
uv run --no-project --with scapy==2.8.0 python "$t/peer_headers.py" >"$dest/headers.txt"
python3 "$t/mesh_packets.py" "$dest/mesh" >"$dest/rpl.txt"
(cd "$dest" && sha256sum -c ../../tests/reports/black-box/34/packets.sha256)
```

The digests identify the reviewed capture outputs. Compare any differences
with the literal octets in the linked fixtures and with the specified
edition before changing an expectation. The generators do not exercise
MIoT. To replay a packet against MIoT, run the linked native file, for
example `MODE=release tests/run-test tests/unit/PeerHeaders.test` after
sourcing `setenv` and building the release libraries.

* Paho uses a controlled transmit queue. The client library assigns packet
  identifiers as the script issues calls. Do not reorder operations.
* aiocoap warns about setting transport fields explicitly. The pinned encoder
  accepts those values and makes the MID, type and token reproducible.
* The DTLS capture omits the body including the random bytes. It compares
  only the record and handshake headers. The other seven lines in
  `headers.txt` come from Scapy's immediate ACK and UDP NHC encoders.
* The BLE adapter supplies the preamble and adjusts multi-octet arguments for
  Scapy's field order. The LoRaWAN adapter supplies the simulated trailer.
  TShark checks eight positive frames before the generator prints the set.
* Inspect `mesh/*-tshark.txt` as well as the binary captures. A successful
  dissector exit can include undecoded or malformed fields. In particular,
  the extended RPL Target and the Join Information contents lack independent
  field-level confirmation. The captures use explicit script inputs.
