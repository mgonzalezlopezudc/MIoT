# Matter over Thread

A controller sends Toggle to a light that starts off. The light turns on,
but its reply goes missing. If the controller repeats the command, should
the light turn off again?

The [continuity study](continuity.md) follows the request and its retries
when the light also changes Thread parents. It pairs a successful retry
with a shorter retry budget and a lost reply after execution.

Run the example from the MIoT root after building the release library.

```bash
source setenv
cd examples/matter
miot -u Cmdenv -c Retry -r 1
```

The controller is the Thread child at node 0. Its parent at node 1 hosts
the light. Both run Thread attachment in app[0] and Matter in app[1].
At 5 s the controller starts the script, assuming that the two mesh-local
addresses are reachable. The controller sends to the light's mesh-local
address through the parent router locator 1024 (0x0400) configured by
the inherited Attach scenario. If you change the parent's locator, update
the controller's `nextHopAddress` as well. This example assumes a fixed
parent throughout the exchange.

UDP datagrams on port 5540 travel through IPv6,
6LoWPAN and IEEE 802.15.4. Run 0 uses packet chunks and run 1 sends raw
bytes over the radio. Both use seed 0 and stop at 12 s.

## Follow the state change

In `Retry` the light suppresses its first response before UDP transmission.
After 300 ms the controller sends the same bytes with the same exchange ID
and message counter. The light recognizes the duplicate and returns its
cached response. A subsequent Read asks for the actual state. Look for
`Matter report on=1 version=1` in the controller log. The version advances
only when the attribute changes, so a second Toggle would instead produce
state 0 and version 2.

| Configuration | Controller actions | Expected observations |
| --- | --- | --- |
| Light | Read, On, Read, Off, Read, Toggle, Read | Four reports show off, on, off, on with versions 0 through 3. |
| Retry | Toggle, Read | The light counts one command and one duplicate. The controller completes both interactions. |
| WrongSession | Toggle | Session ID 99 differs from the light's configured ID 1. Three rejected attempts leave the light off and the controller times out. |

The light records an `onOff` vector and a `finalOn` scalar. To try a
different sequence, change `actions` in [omnetpp.ini](omnetpp.ini).
For example, `on on read` starting from off should report version 1.
The controller waits for a matching response before starting the interval
to the next action. Exhausting the retry budget stops the script.

From the project root, run `python3 tests/check-matter.py` to check the
three configurations in both radio representations. Add `--mode debug`
after building the debug library to exercise that build.

## Route to a light through the mesh

`RoutedLight` puts the controller at router 3 and the light at a child of
router 1 in the [three-router line](../thread/README.md#find-a-child-across-three-routers).
The controller sends Toggle followed by Read. Both endpoints set
`resolvePeer = true`, allowing the Thread address service to choose the next
hop. Router 3 must resolve the child's mesh-local endpoint, whereas the child
returns traffic through its attached parent to router 3's routing locator.
In both packet modes the controller completes the two exchanges and the
report is `on=1 version=1`.

`RoutedSleepyLight` uses the same exchange with the light's receiver off
between polls. The retry timeout is 2 s so a normal one-second poll can
retrieve the request. `RoutedReparent` reads at 9 s, changes the child's
available parent link at 12 s, and sends Toggle after the old registration
has expired. Its long-lived cache makes the first send exercise stale-binding
invalidation; subsequent retries can resolve the replacement parent. A final
Read checks the resulting state. Both packet modes complete all three
exchanges, with one retry. These scenarios use the same plaintext,
preconfigured session as `Light`; no commissioning or discovery takes place.

Run a configuration in each packet representation, for example:

```bash
miot --release -u Cmdenv -f omnetpp.ini -c RoutedLight -r 0
miot --release -u Cmdenv -f omnetpp.ini -c RoutedLight -r 1
```

## Scope of the model

The [endpoint](../../src/miot/applications/matter/MatterEndpoint.ned)
models a controller with one preconfigured operational session, or a light with up to 16 sessions.
Each peer's outgoing session ID must match its partner's local ID.
The default application endpoint is 1, independent of the IPv6 address.
The [codec](../../src/miot/applications/matter/MatterTlv.cc) handles a
single concrete On/Off cluster (0x0006) path, attribute 0 and commands
Off, On and Toggle. It supports a fixed ordering of Matter type-length-value
fields for Read Request, Report Data, Invoke Request and successful Invoke
Response. Unsupported paths and malformed requests are discarded.

The header layout follows the Matter SDK's
[message headers](https://github.com/project-chip/connectedhomeip/blob/master/src/transport/raw/MessageHeader.h)
and [Interaction Model definitions](https://github.com/project-chip/connectedhomeip/tree/master/src/app/MessageDef).
Requests ask for an acknowledgment, which the reply carries. One cached reply per peer and a fixed retry interval model one outstanding exchange per session.
There is no standalone acknowledgment, randomized backoff or general
replay window. The loss control suppresses an application transmission,
so it does not measure radio loss.

Payloads are plaintext with 16 bytes reserved for authentication overhead.
Session IDs select the configured peer without authenticating it.
Commissioning, fabric management, PASE and CASE handshakes, discovery,
access control, subscriptions and writes are outside this example. Use
it for simulated packet delivery and state changes. It cannot communicate
with a production Matter device or establish protocol conformance.

## Discover the light across Ethernet

From `examples/thread`, run `miot --release -u Cmdenv -f border.ini -c BorderMatter`.
The wired controller waits for a local browser to resolve the service before
sending the first Read. The IPv6 routes carry the interaction through the
Ethernet border router to the attached Thread child. Compare the
[expired registration and lost reply controls](../thread/#discover-a-thread-light-from-ethernet)
to distinguish failure to discover a peer from failure to receive a reply.

## Share a light between controllers

`TwoControllers` adds router 2 as a second controller in `RoutedLight`.
Router 3 sends Toggle at 6 s, and the light suppresses that first reply.
Router 2 sends its own Toggle at 7 s, before router 3 retries at 9 s. The
light retains the first controller's cached reply independently, so the
retry must not apply its Toggle again. Each controller then reads the shared
state. Expected results are two commands, one duplicate, final state off,
and a report of `on=0 version=2` from each controller.

The light's `additionalSessions` parameter lists whitespace-separated
quadruples of peer IPv6 address, local session ID, peer session ID and next
hop address. The original `peerAddress`, `localSessionId`, `peerSessionId`
and `nextHopAddress` describe its first session. Peer addresses and local
session IDs must each be unique. The light accepts up to 15 additional sessions.
All share the same On/Off attribute and data version, while counters and
cached requests and replies belong to individual sessions. As with the
single-session model, these preconfigured identifiers do not authenticate a
peer. Run both packet representations from this directory.

```bash
miot --release -u Cmdenv -f omnetpp.ini -c TwoControllers -r 0
miot --release -u Cmdenv -f omnetpp.ini -c TwoControllers -r 1
```
