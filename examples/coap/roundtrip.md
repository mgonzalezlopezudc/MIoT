# Checking CoAP upload replies with aiocoap

The `ConcurrentProxyUploads` example sends two images to the same server
through one proxy socket. Each image needs three blocks, so a server-side trace
contains alternating PUTs with Block1 numbers 0, 0, 1, 1, 2 and 2. A Block1
option tells the receiver which part of an upload a datagram carries, how large
the blocks are and whether more data follows.

The [roundtrip check](../../tests/check-coap-aiocoap.py) takes those six UDP
payloads from the capture and sends them in order to an aiocoap resource at
`/firmware/image`, using one IPv4 loopback socket. After each of the first four
PUTs, the peer sends a 2.31 Continue reply and the resource has received no
complete image. The fifth PUT completes the first 178-byte image and the sixth
completes the second 173-byte image. The peer sends a 2.04 Changed reply for
each, and the script compares both images byte for byte with their inputs.

The script checks each reply's ACK type, response code, message ID, token,
empty payload and sole Block1 option. The option values represent 64-byte
blocks with numbers 0, 0, 1, 1, 2 and 2. The more-blocks flag is set for the
first four replies and clear for the final two.

A second simulation starts the two clients together and replaces the server
with a scripted UDP peer. Before sending a saved aiocoap reply, the peer
compares the corresponding PUT from the proxy byte for byte with the capture.
It delays the second upload's final reply by 250 ms of simulation time. While
that upstream ACK is pending, the first client must have completed with a
separate 2.04 Changed response from the proxy and the second must still be
waiting. At the end, each client must have one such response and no failed
or aborted requests.

After building and activating MIoT, run from the repository root with TShark
and uv on the path. Use a fresh output directory for each run.

```bash
source setenv
mkdir -p out
work=$(mktemp -d out/coap-roundtrip.XXXXXXXX)
for mode in release debug; do
    uv run --no-project --with aiocoap==0.4.18 python tests/check-coap-aiocoap.py \
        --mode "$mode" --output-dir "$work/$mode" || break
done
```

In the output, `0.out` and `0.in` are the first captured PUT and the reply
received from aiocoap. The other five pairs follow the same naming scheme.
The directories also contain the original packet capture, simulation results
and generated fixture. The loopback exchange and the simulated response
handling run in separate stages. The 250 ms hold exercises overlapping
exchanges before the configured retransmission deadline.
