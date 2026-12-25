# Sharing a DTLS association between CoAP requests

How many handshakes do three temperature reads need? In
[CoapDtlsNetwork](CoapDtlsNetwork.ned), the client opens one DTLS
association and reuses it. Each host application has two children.
`coap` records the operations and `dtls` records the transport setup.

![One cookie exchange precedes application traffic.](../../doc/src/users-guide/figures/dtls-record.svg)

After [building and activating MIoT](../../README.md#build-on-linux),
run the following commands in `examples/coapdtls`.

```sh
out=$(mktemp -d)
miot --release -u Cmdenv -c PskBasic -r 0 --result-dir="$out"
opp_scavetool query -l -T s \
    -f 'name =~ "associationEstablished:count" OR name =~ "requestCompleted:count"' \
    "$out"/*.sca
```

The client starts at 0.5 s and reads `/sensors/temp` every two seconds.
Check for one establishment at `client.app[0].dtls` and three completions
at `client.app[0].coap`. The server sees the same association from its
own end. Adding the two establishment counts would count it twice.

## Change the exchange

In [omnetpp.ini](omnetpp.ini), `PskBasic` uses a pre-shared key profile
with a cookie. Select another configuration with `-c`.

* `CertificateMutualAuth` changes both the handshake and the operation.
  The client writes `ready` to `/actuators/log` twice. The configured
  method for both requests is PUT.
* `ProcessingCost` sends five GETs. Both peers charge 2 ms to protect
  an outgoing record and set `rekeyAfterRecords` to two.
* `LossyObserveBlockwise` observes the image while a third host writes
  to it. Run 0 gives one completed request and two notifications at the
  client. One update can require several packets.
* `Ipv6` uses the two-host IPv6 topology and starts its three reads at
  5 s. The common IPv4 ARP setting has no effect on these hosts.

MIoT simulates records and delays without encryption or authentication.
See the [DTLS experiments](../dtls/README.md) to vary the transport
alone and [6LoWPAN](../lowpan/README.md) for a byte-oriented link.
