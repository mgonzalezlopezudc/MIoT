# Review 46 · Loopback interoperability

MIoT encoded six requests, then decoded the actual replies returned by
local peers in both debug and release. A separate Paho subscriber checked
the binary publications. The [native fixture](native.csv) also passed
without external software using fixed responses.

[Reproduce the exchanges](../../../interop/README.md#exchange-packets-with-local-peers).
The [peer inventory](peers.csv) preserves the ten offline comparisons
from [review 34](../34/README.md) and adds three live comparisons.
See the [claims](claims.csv) and [reviews](reviews.csv) for the checks
in each file.

| Local peer | What crossed loopback | Where the check stops |
| --- | --- | --- |
| Mosquitto 2.0.22 and Eclipse Paho 2.1.0 | MQTT 3.1.1 and 5.0 CONNECT and QoS 1 PUBLISH, the corresponding acknowledgements and subscriber deliveries | First matching exchange at each level, without reconnect or retry |
| aiocoap 0.4.18 | A confirmable CoAP GET and piggybacked 2.05 response | One resource, token and message ID |
| OpenSSL 3.5.5 | A DTLS 1.2 ClientHello and HelloVerifyRequest | The actual cookie is decoded and compared byte for byte. The client never returns the cookie or establishes keys. |

The Python harness drives the sockets and ordering. The simulated endpoint
state machines, radio timing and production cryptography are outside this
experiment.
