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

The script saves each captured PUT beside the raw UDP reply and then runs
an OMNeT++ codec probe. For each of the six replies, MIoT must decode an ACK
with the expected code, the corresponding PUT's message ID and token, an
empty payload and one Block1 option. The decoded Block1 values represent
64-byte blocks with numbers 0, 0, 1, 1, 2 and 2. The more-blocks flag is set
for the first four replies and clear for the final two.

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
and generated probe source. Python determines the replay timing and hands
the replies to the codec after the simulation has ended. The check covers
assembly and decoding. It does not exercise a simulated client's response
handling, retransmission timers or server storage.
