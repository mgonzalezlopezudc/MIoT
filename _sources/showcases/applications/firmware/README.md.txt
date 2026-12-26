# Firmware download

<iframe class="replay-preview" title="Firmware download comparison" src="../replay/index.html?preview#firmware"></iframe>

<a href="../replay/index.html#firmware">Play both runs</a> · [Simulation settings](omnetpp.ini) · [Trace analysis](scenario.py)

Each small firmware block fits without fragmentation. Each large
response needs four link fragments. Yet the client finishes the
512-byte download sooner with large blocks.

On this single IEEE 802.15.4 hop, raising the CoAP block limit from
32 to 256 bytes cuts the download from **273.34 to 149.25 ms**. Count
the requests as well as the fragments to see where the time goes.

## How a firmware block crosses the link

The Constrained Application Protocol (CoAP) client sends a GET request for
`/firmware/image`. CoAP Block2 gives the server a way to return a large
resource in numbered chunks with a flag that says whether more data follows.
The client can request the next block as soon as the current one arrives.
The client can fetch the image a piece at a time and choose how
much to request in each exchange.
[MIoT CoAP server](../../../src/miot/applications/coap/CoapServer.cc)

Both runs establish a modelled Datagram Transport Layer Security (DTLS) 1.3
association with a pre-shared key and a cookie exchange. The handshake takes
76.64 ms. Both block sizes use one association for the whole download, so
extra blocks incur additional record headers and exchanges without repeating
the handshake. MIoT models the DTLS record overhead with plaintext bytes and
a simulation tag. The timing measures transfer costs. The model
doesn't encrypt the firmware.
[MIoT DTLS record protection](../../../src/miot/transportlayer/dtls/DtlsRecordProtection.cc)

6LoWPAN adapts the IPv6 traffic to IEEE 802.15.4 by compressing headers and
fragmenting packets that exceed the link frame budget. For the first 256-byte
block, the server produces a CoAP response at 287.68 ms. Its 6LoWPAN layer
makes four fragments. The receiver reassembles the IPv6 packet before the
CoAP response reaches the client at 320.42 ms. The client then fetches the
second block.
[MIoT 6LoWPAN adaptation](../../../src/miot/linklayer/lowpan/LowpanLayer.cc)

## Count the frames in Qtenv

![The firmware server at node 1 sends the first data fragment to the client at node 0.](qtenv-firmware.png)

The red bar shows one transmission during the first large response in
`LargeBlocks`. To see how much work one CoAP block creates, follow the
two radio directions separately.

<a href="../replay/packets/frames.png">
  <img src="../replay/packets/frames.png" alt="Node 1 sends four data frames with sequence numbers 110 through 113. Node 0 acknowledges each frame.">
</a>

Events #437, #459, #481 and #504 send three 124-byte frames and one
54-byte frame. Each return `ACK` repeats the preceding data sequence
number (`DSN`). These are link acknowledgements for four fragments of
**one** response. The frame lengths include protocol overhead. Adding
them would overstate the 256 bytes of firmware delivered to CoAP.

## Where the airtime goes

| Block payload limit | CoAP responses | Firmware 6LoWPAN fragments | Radio frames | Time to complete |
|---|---:|---:|---:|---:|
| 32 B | 16 | 0 | 94 | 273.34 ms |
| 256 B | 2 | 8 | 50 | 149.25 ms |

The larger block eliminates fourteen CoAP request and response exchanges. The
trade-off is that all four fragments of a response must arrive for CoAP to
use the block. The experiment does not vary the loss rate. Summed radio
airtime falls from 171.84 to 92.93 ms, including both nodes, DTLS handshake
traffic and link acknowledgements. The fragment column counts server
fragments generated for the firmware after the handshake.

The replay follows the measured traffic through CoAP reassembly of the
synthetic image. Completion is the instant the client finishes the download.
The workload covers transfer over a single preconfigured hop at seed 0.
