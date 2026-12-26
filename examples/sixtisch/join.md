# Enroll a 6TiSCH node over CoAP

Run `miot --debug -u Cmdenv -f join.ini -c Join -r 0` here after building
MIoT in debug mode. Add `--cmdenv-express-mode=false` to follow the exchange.
The pledge at `node[0]` can send its first reading only after it has verified
the join response and negotiated a transmit cell with `node[1]`.

1. The pledge synchronizes provisionally to a beacon from its configured
   time source. An eligible [RFC 9032](https://www.rfc-editor.org/rfc/rfc9032.html)
   advertisement identifies the join proxy. The pledge derives the proxy's
   link-local address from its EUI-64. The PAN ID is the network identifier.
2. The pledge sends a confirmable CoAP POST for `coap://6tisch.arpa/j`.
   A local `TschJoinTag` admits the request to this peer before enrollment.
   The first hop uses autonomous cells. The pledge sends unsecured DATA
   and ACKs. The proxy uses its normal link protection and allows an
   exception for this one pledge until protected traffic arrives or 40 s.
3. The proxy resolves the alias to the registrar at `node[2]` using a
   configured global IPv6 address. It carries the return address suffix,
   port, message ID, original token and a simulation marker in an 18-byte
   [extended token](https://www.rfc-editor.org/rfc/rfc8974.html). It forwards
   a non-confirmable POST. It keeps no response cache or per-request table.
   The registrar echoes that token, allowing the proxy to return a
   piggybacked 2.04 response with the pledge's original token and message ID.
4. The pledge verifies the modeled end-to-end context and reads the
   registrar address and two key indices from the CBOR configuration.
   The MAC checks the saved link-layer markers against the response ASNs
   before trusting the clock. MSF can now negotiate a transmit cell by 6P
   ADD. Check `node[1].app[1]` for the first UDP reading on port 9999.

In run 0 with seed set 0, the request and response on the first hop use
slotframe 1 at absolute slot numbers (ASNs) 10 and 213. The pledge verifies
enrollment at 2.138048 s. Both peers commit the ADD at 3.145904 s. Look for
slotframe 2 at ASN 315, then the first UDP delivery at 3.155840 s. The
slot offset is 12 because the slotframe repeats every 101 slots. These
times depend on this topology, hopping sequence and choice of addresses.

A second application offers an independent UDP reading at 47 s in every
configuration. Compare `node[0].app[1]` sends with `node[1].app[2]` receptions
on port 9998. Both sinks should remain empty on enrollment failure.

| Configuration | What changes |
| --- | --- |
| Join | The registrar supplies the network's two modeled key indices. |
| Withhold | The registrar records a valid request and suppresses its reply. |
| RestartRegistrar | The same suppression applies. The registrar application crashes at 7 s and restarts at 8 s. Inspect its persistent sequence and replay drops when the pledge retransmits. |
| StaleContext | The registrar and pledge have different modeled context generations. |
| WrongDataKey | The end-to-end response carries a key index that fails deferred link validation. |
| Unavailable | The proxy advertises priority 127 and the pledge waits until its discovery timeout. |

This [RFC 9031](https://www.rfc-editor.org/rfc/rfc9031.html) profile uses
one provisioned pledge, one proxy, static neighbor bindings, one registrar
and a single outstanding request. The example limits retries to one so the
exchange ends within the run. The replay window retains the highest sequence
across a simulated application restart. The OSCORE model leaves the inner
message visible and uses deterministic markers. It provides no cryptographic
security. The example omits parameter updates, rekeying, proxy selection
among multiple networks and post-join route discovery.
