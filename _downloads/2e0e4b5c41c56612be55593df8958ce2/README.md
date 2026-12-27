# Reading a temperature over CoAP

The controller receives four packets but gets only two temperatures.
In [CoapNetwork](CoapNetwork.ned) the server needs half a second to
answer each GET. It sends an empty acknowledgement right away so the
controller can stop retrying. Look for the temperature in the second
reply to each request.

![A delayed read has an empty ACK and a later response.](../../showcases/coap/doc/response.svg)

After [building and activating MIoT](../../README.md#build-on-linux),
run these commands in `examples/coap`.

```sh
out=$(mktemp -d)
miot --release -u Cmdenv -c SeparateResponse -r 0 --result-dir="$out"
opp_scavetool query -l -T s -f 'module =~ "**.client.app[*]"' "$out"/*.sca
```

The controller asks for `/sensors/temp` at 1 s and 4 s. It sends two
GETs and acknowledges two responses. At `client.app[0]` compare four
sends and four receptions with two completed requests. The first read
takes 502.02576 ms. The [showcase](../../showcases/coap/doc/index.rst)
removes the server delay while keeping the request schedule.

## Which part of the read changes?

Choose another [configuration](omnetpp.ini) with `-c`. The resource
paths, methods, formats and initial values are in [resources.xml](resources.xml).

| Configuration | What to follow |
| --- | --- |
| `NonConfirmable` | Five periodic GETs ask for a reply without a message retry timer. |
| `ConfirmableLoss` | One retry brings the send count to six for five completed reads in run 0. |
| `ResourceDiscovery` | The query at `/.well-known/core` selects links with resource type `temperature`. |
| `Observe` | One initial response and three writes by the updater give four notifications. The last three carry the same text. |
| `Block1Upload` | The client sends three PUTs to transfer one firmware image. |
| `Block2Download` | Three 64-byte blocks and a final 13 bytes deliver the manual. |
| `ObserveBlockwise` | Follow the GETs used to finish a version of the observed image. |
| `Ipv6` | Two hosts exchange GETs on a direct link after IPv6 configuration. |

The [CoAP chapter](../../doc/src/users-guide/ch-coap.rst) explains the
message ID and token. To keep the resource and change the transport,
continue with [CoAP over DTLS](../coapdtls/README.md).
