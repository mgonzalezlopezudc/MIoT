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

## Exchange packets with local peers

After building both modes, run the following from the repository root with
Mosquitto 2.0.22 and OpenSSL 3.5.5 on the path. The Python harness starts and
stops its own loopback listeners. It uses a fresh temporary directory under
`out/` for each run.

```bash
source setenv
for mode in debug release; do
    uv run --no-project --with paho-mqtt==2.1.0 --with aiocoap==0.4.18 \
        python tests/interop/exchange.py --mode "$mode" || break
done
```

[PeerExchange.test](../unit/PeerExchange.test) first checks literal request
and response vectors. The harness sends the encoded requests and saves the
actual responses. On the second run, the fixture verifies that it encoded
the same requests again and checks the replies using the MIoT decoders.

* Mosquitto accepts a fresh session and a QoS 1 publication at each MQTT
  protocol level. A separate Paho subscriber checks the first delivery on
  `lab`, including a zero byte, a byte with all bits set and the level.
* aiocoap serves a confirmable GET on `/lab`. The client checks the message
  ID, token, piggybacked 2.05 response and three content octets.
* OpenSSL receives a DTLS 1.2 ClientHello. The decoder compares the
  HelloVerifyRequest lengths and cookie bytes with the received datagram.
  The exchange stops before cookie echo or key establishment. The fixed
  ClientHello is a serializer input only.

Python owns the sockets, timing and message order. These results concern
packet handling. They do not measure simulated connection state, timeout
behavior or cryptographic interoperability.

## Replay two proxy uploads against aiocoap

From the repository root, install TShark and activate the MIoT build.
The [capture helper](../check-coap-peer.py) also supports the existing
libcoap experiment. For the aiocoap run, only TShark and the Python
dependency are needed in addition to the simulator.

```bash
source setenv
for mode in release debug; do
    uv run --no-project --with aiocoap==0.4.18 python tests/check-coap-aiocoap.py --mode "$mode" || break
done
```

The [replay](../check-coap-aiocoap.py) takes the six PUTs recorded at
the server and sends the UDP payloads in capture order to one loopback
endpoint. Both clients originally used the same Request-Tag. The
[profile checker](../check-profile-boundaries.py) separately compares
the tags and block bytes on each side of the proxy.

The peer returns four Continue replies while the callback history stays
empty. After each of the last two PUTs, the Changed reply accompanies a
new complete body in the callback history, first 178 bytes and then 173.
The comparison covers every body byte, message ID and token. The check
passes the raw replies to MIoT's CoAP decoder, which checks the response
code and Block1 option for each PUT. See the [roundtrip
example](../../examples/coap/roundtrip.md) for the packet pairs and the
limits of the check.
