# Review 67 · CoAP resource directory

**Four RFC 9176 topics now have direct examples.** The
[registration fixture](../../../protocol/coap/Rfc9176RegistrationUpdate.test)
checks 33 request and response pairs in one IPv4 network. Its
[debug and release runs](checks.csv) passed. The directory receives
requests from two UDP ports on one host. The owner registers and updates
links while the other port queries the visible state.

## What the exchange distinguishes

The two targets initially have the same authority. One is supplied as
`/temp` relative to the registration base, the other as an absolute URI.
After an update, the former resolves under the new authority and the
latter retains its original URI. A directory that rewrites both targets
would fail the absolute link comparison.

Endpoint lookup exposes two endpoint types. The next update replaces
both values. Matching and nonmatching prefixes give different results
with the same companion criterion. A replacement registration then uses
the original location and a base derived from the UDP source address
and nondefault port. These are the [four new register entries](requirements.csv).
Together with the [earlier register](../66/requirements.csv), the live
total is 600 topics with direct examples out of 624. The 24 remaining
topics have unchanged scope.

Two [regression claims](claims.csv) concern local decisions. A request
from the other port and two invalid bases are rejected. A fresh lookup
after each rejection checks the retained target. With a 96-byte metadata
budget, the owner can store an extension at the limit. Increasing its
value by one byte fails, the previous value still matches and the longer
one does not.

## Reproduction and limits

The [input hashes](inputs.sha256) identify the local candidate based on
`d775d3abef34e94eaa7c0fb7fe39e677d46c8c3b`. The two
[review records](reviews.csv) cover the fixture and the register separately.
The reviewers checked the test and its bindings from source. Execution
used OMNeT++ 6.5.0 and INET 4.8.0 at `d32fbda99f`. With each corresponding
MIoT library built, run the following from the checkout root.

```sh
MODE=debug tests/run-test tests/protocol/coap/Rfc9176RegistrationUpdate.test
MODE=release tests/run-test tests/protocol/coap/Rfc9176RegistrationUpdate.test
```

General run 0 uses seed set 0 and a six-second limit. Each request
follows the previous observation by 50 ms, with a 200 ms response
deadline. The fixture checks piggybacked acknowledgments, the token,
message identifier and payload. The numeric location and attribute
order are model conventions. The fixture does not establish timer
renewal, authenticated ownership, absence of extra output, rollback of
all state or isolation between registered endpoints.

The [nine existing directory examples](examples.csv) ran in each build
from `examples/coap` with run 0, seed set 0 and a 20-second limit. To
reproduce a row, substitute its configuration and build mode below.

```sh
miot --release -u Cmdenv -f omnetpp.ini -c DirectoryEndpoints -r 0 --cmdenv-express-mode=false
```

The example table records the numeric CoAP codes and the second reply's
payload at UDP socket dispatch. The malformed registration returns 128
(4.00), and the other registrations return 65 (2.01). Each lookup returns
69 (2.05). The example runs supplement the fixture and carry no additional
standards verdicts.
