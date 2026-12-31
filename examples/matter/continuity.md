# Matter interactions during Thread recovery

When the Thread light moves to another parent router, its mesh-local IPv6
address stays the same, but the controller may still send packets through the
old parent. The application sees this as a missing response. Whether it
finishes the interaction depends on when it retries and whether the light
already executed the command.

Run the continuity check from the MIoT root with a built library.

```bash
source setenv
python3 tests/check-thread-continuity.py --mode release
```

Use `--mode debug` for the debug build. Each invocation runs eight profiles
with seed 0, once using packet chunks and once sending raw bytes over the
radio. The checker prints a fresh directory under `out/` containing each
command, the timestamped simulator trace and scalar results. The scenario
settings come from [RoutedReparent](omnetpp.ini) and
[BorderMatter](../thread/border.ini). The checker supplies the profile
overrides at launch.

## A retry replaces a stale locator

In `RoutedReparent`, the controller at router 3 reads the light at 9 s. The
reply reports that the light is off at data version 0. The child's locator is
1025, assigned by parent router 1024. The path-loss schedule changes which
parent the child can reach at 12 s. Around 21.7 s, the child takes locator
2049 from router 2048. The old parent still has a registration for locator
1025 until about 33.0 s.

The controller's cache lifetime is 150 s, so the first Toggle, at about
49.2 s, uses a binding to the old parent even though that parent's child
registration has expired. The controller receives a no-route error quoting
the light's IPv6 address and its address service invalidates the binding.
The attempt two seconds later resolves the same address through parent
2048. The light applies one Toggle, and the final Read reports that it is on
at data version 1. Moving the link cut beyond the simulation provides the
paired control. All three interactions complete through the original
attachment without invalidation or retry.

Application recovery also has a deadline. An override schedules Toggle four
seconds after the warm-up Read and allows two retries. The initial attempt
and both retries use the original attachment while the link is unavailable.
Exchange 2 stops the script at about 19.2 s, before the child rejoins. The
controller sends no final Read and the light stays off. Moving the cut
beyond the run with the same application schedule completes all three
interactions. In this example, a restored Thread attachment can help an
outstanding exchange only while the application still has an attempt left.

## An outstanding Toggle can finish after reattachment

A second pair of profiles starts Toggle at 9 s, gives the address cache a
25 s lifetime and sets a 40 s retry interval. In the first profile the light
applies Toggle and suppresses its first reply. By the time the controller
retries at 49 s, the child has reattached and the controller resolves its
address through the new parent. The light recognizes a duplicate and sends
the cached reply. Read then reports version 1 and state on. The command
count stays at one. With reply suppression disabled, both interactions
finish before the 12 s cut and the later move produces no Matter retry.

The duplicate log identifies the peer, and the trace connects it to the
only outstanding request. Together with the command count and final Read,
this checks that the first command took effect only once. The sample
follows one scripted controller and one light with a preconfigured session.

## Discovery expiry can prevent the first request

The wired controller in `BorderMatter` needs a service address before it
begins the script. The child light registers with the border router shortly
after 5 s. The browser sends the query at 7 s, so the ordinary 60 s lease is
valid when the query reaches the registrar. The browser resolves the light
and the controller completes Read, Toggle and Read.

`BorderMatterExpired` changes the lease to 1 s. The registration expires
before the same query reaches the registrar. The registrar records no
answer, the browser records no discovery and the controller sends no Matter
requests. This is a service lease at the border router. In the reparenting
case, the time-limited entry is the Thread parent's registration for the
child's locator and the controller already has the light's IPv6 address.
