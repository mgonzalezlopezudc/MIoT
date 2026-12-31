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

## Proxy, group and directory profiles

Four additional configurations exercise narrow UDP profiles built on the CoAP
exchange layer. `ReverseProxyCache` sends two GETs through `updater` to the
server. The first is forwarded; while its response remains fresh, the second is
answered by the proxy. `ReverseProxyWrite` adds a PUT between the reads, so
the second read returns the updated value. `ForwardProxyCache` does the same using Proxy-Uri,
where the client supplies the target URI; `ForwardProxyWrite` adds the PUT.
The proxy uses independent tokens and
message IDs on its two legs and acknowledges a confirmable downstream request
before returning a separate response. It caches 2.05 responses until Max-Age
expires (60 seconds when absent), reduces Max-Age on a hit, and bounds the
number of entries with `maxCacheEntries`.

The proxy forwards GET, POST, PUT and DELETE. Reverse mode accepts path
and query options. Forward mode uses Proxy-Uri. A write invalidates all
cached variants both when it starts and when it succeeds. A generation
counter prevents earlier reads from restoring an invalidated value.
In `Revalidate`, the proxy sends the stale entry's ETag upstream. A matching
2.03 Valid response lets the proxy renew freshness and return the saved body.

`ProxyDownload` forwards four Block2 responses and `ProxyUpload` forwards
three Block1 requests. The two legs preserve block boundaries, Size options
and Request-Tag. Partial representations bypass the cache. Each request body
must fit the configured preferred block size. `ProxyObserve` retains the
mapping between client and upstream tokens for subsequent notifications.
The example records two client notifications. `ForwardDownload`,
`ForwardUpload` and `ForwardObserve` exercise the same operations using
Proxy-Uri. Each block transfer completes once and the forward observation
also produces two client notifications.

In `ConcurrentProxyUploads`, two client sockets start PUTs at the same time
with the same initial Request-Tag. The server sees a single proxy socket.
Without another discriminator, the server can combine blocks from different
bodies. Following [RFC 9175 §3.5.3](https://www.rfc-editor.org/rfc/rfc9175.html#section-3.5.3),
the proxy preserves each original tag and appends a tag identifying the
downstream socket. It keeps this mapping across token changes. To avoid
reusing a tag while an origin might still hold an incomplete upload, the
proxy retains entries until it stops. The default limit is 1,024 distinct
upload clients. `ConcurrentProxyLimit` sets it to one, so the second client
gets 5.03 Service Unavailable while the first finishes.

To check the bodies with an independent server, install TShark and the
libcoap tools (`coap-server-notls` and `coap-client-notls`). After building
MIoT, run `python3 tests/check-coap-peer.py --mode release` from the repository
root. The script replays six captured PUTs in order over a single UDP socket
on loopback. It reads the resource after each final block and compares the
entire body, first 178 bytes and then 173. The first upload creates a
resource on the fresh libcoap server. MIoT starts with that resource
already present, so both modeled writes return Changed. The replay omits
capture timing and the simulated client does not process libcoap responses.

The [aiocoap roundtrip](roundtrip.md) feeds all six loopback replies into
MIoT's CoAP decoder and checks their Block1 fields and request identities.

The model omits block resizing, shared subscriptions, general
client preconditions, authentication and encrypted forwarding. Use trusted
simulation peers.

`GroupGet` sends one non-confirmable multicast GET to two servers. Each member
joins the configured group, suppresses unsupported requests and waits for a
random interval up to `leisure` before sending its unicast response. The client
counts one response per endpoint while retaining the token for the exchange
lifetime. `GroupPut` sets the same resource on both servers and receives
two 2.04 Changed replies. `GroupPost` appends to the log on each server and receives two Changed
responses. `GroupDelete` removes the log and receives two Deleted responses. The
example uses one Ethernet LAN and a one-second leisure. It omits group
security, blockwise multicast, Observe and multicast routing across domains.

`ResourceDirectory` registers an absolute link using POST `/rd?ep=sensor&lt=60`
and retrieves stored links from `/rd-lookup/res`. A successful registration
returns its location as Location-Path. An empty POST to that location
refreshes the lifetime and can update the base and endpoint attributes.
DELETE removes the registration. Registering the same endpoint in the
same sector again from the same source replaces its links and parameters
at the existing location. The directory expires entries when it next
receives a request.

For example, an update with `base=coap://new.example` changes the lookup
result for `</temp>` to `<coap://new.example/temp>`. An absolute target
keeps its original authority. With no explicit base, the directory uses
the request scheme, source address and any nondefault port. The supported
bases have a CoAP or CoAPS scheme and authority, with no path, query,
fragment or IPv6 link-local literal. The target parser accepts
root-relative paths and absolute `coap://` targets.

Use repeated `et` parameters for multiple endpoint types. Each updated
key replaces its previous values. Omitted keys survive an update. Extra
attributes use nonempty names made of letters, digits and `-._~`, with
nonempty values excluding controls, quotes and backslashes. Reserved
selectors cannot double as extension names. The directory applies
`maxRegistrationBytes` separately to the registration payload and to the
base value plus each retained `key=value` extension, including repeated
keys. A metadata update over budget returns 4.00 and leaves the previous
values available.

`DirectoryDiscovery` advertises registration, resource lookup and endpoint
lookup via `/.well-known/core?rt=core.rd*`. `DirectoryFilter` selects resources
by endpoint name and `DirectoryExpired` queries after lease expiry.
`DirectoryPage` registers three root-relative links against a coap:// base.
Filtering for `rt=temp` before applying `page=1&count=1` returns the second
temperature resource, `<coap://sensor.example/inside>;rt=temp`.
`DirectoryEndpoints` selects `rt=water` and returns
`</rd/1>;ep="sensor";base="coap://sensor.example";rt="core.rd-ep"`.
`DirectorySector` tests the combined endpoint, sector, interface, resource
type and resolved target filters. A trailing asterisk selects a prefix,
and each term in a quoted resource type list is compared separately.
The 59-byte match disappears when the caller uses the wrong sector in
`DirectoryOtherSector`. A trailing comma followed only by whitespace
invalidates the entire registration in `DirectoryBadLink`.
The parser handles a subset of link-format attributes. Request freshness,
arbitrary relative URI resolution and authenticated ownership remain open. The example uses the
source address and port for ownership.

The designs draw on [RFC 7252](https://www.rfc-editor.org/rfc/rfc7252.html)
for CoAP exchanges, proxying and freshness,
[RFC 7390](https://www.rfc-editor.org/rfc/rfc7390.html) for group communication,
and [RFC 9176](https://www.rfc-editor.org/rfc/rfc9176.html) for directory
operations. The limitations above define the implemented subset.

## When a newer temperature overtakes an outstanding notification

By default the server retries the outstanding representation and queues
the latest state. For a confirmable Observe relationship, setting
`supersedeOnTimeout = true` selects the optional policy in
[RFC 7641 section 4.5.2](https://www.rfc-editor.org/rfc/rfc7641.html#section-4.5.2).
A timeout with a newer pending representation spends the next retry on
the latest value. The server chooses a new message ID and retains the
retry count, congestion slot and doubled timeout. A late acknowledgment
for the old ID can no longer finish the replacement exchange. With no
pending update the ordinary retransmission path still applies.

The [scripted peer](../../tests/protocol/coap/Rfc7641ObserveSupersession.test)
receives 21 at 1.5 s, then withholds the acknowledgment as the temperature
changes to 22 and 23. With a deterministic two-second initial timeout it
receives 23 at 3.5 s. At 4 s the peer acknowledges the earlier 21.
It receives a retry of 23 at 7.5 s. This example checks the peer's
observation window and cannot establish the exact time at which the
server removes the observer.

```bash
source setenv
MODE=release tests/run-test tests/protocol/coap/Rfc7641ObserveSupersession.test
```
