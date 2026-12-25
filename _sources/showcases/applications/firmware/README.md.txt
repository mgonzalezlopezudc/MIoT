# Firmware download

<iframe class="replay-preview" title="Firmware download comparison" src="../replay/index.html?preview#firmware"></iframe>

<a href="../replay/index.html#firmware">Play both runs</a> · [Simulation settings](omnetpp.ini) · [Trace analysis](scenario.py)

A client pulls a 512-byte firmware resource over CoAP Block2 on a native IEEE 802.15.4 6LoWPAN link. Block2 retrieves a resource using successive requests for chunks. Both runs establish a modeled DTLS 1.3 association with a pre-shared key and a cookie exchange. Byte-oriented DTLS simulation mode transports the record bytes and a simulation tag through 6LoWPAN.

| Block payload limit | CoAP responses | Firmware 6LoWPAN fragments | Radio frames | Time to complete |
|---|---:|---:|---:|---:|
| 32 B | 16 | 0 | 94 | 273.34 ms |
| 256 B | 2 | 8 | 50 | 149.25 ms |

Completion time runs from the first request attempt through CoAP reassembly and includes the 76.64 ms DTLS setup. The frame timeline uses both radios' transmission state changes and includes handshake traffic and MAC acknowledgements. Firmware fragment counts use the server's 6LoWPAN trace after the handshake. Each 256-byte block requires four fragments, but the savings from eliminating fourteen CoAP request/response exchanges outweigh that extra airtime on this link.

The workload is a synthetic resource downloaded over a single preconfigured hop in one seeded run. The replay shows transfer and reassembly through the CoAP client.
