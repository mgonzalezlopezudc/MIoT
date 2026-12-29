# Choosing a protocol experiment

Start with the question the simulation should answer. The access experiments
measure how long a report waits for a shared channel, while the routing
experiments follow packets across a network. The application experiments
show how a cache, a directory or a multicast request changes the number of
messages a device must send.

## Run one configuration

Build MIoT and source [the environment](../setenv) in the repository root.
For example, to follow two simultaneous RPL flows, run

```bash
cd examples/rpl
out=$(mktemp -d)
miot --release -u Cmdenv -c ConcurrentInstances -r 0 --result-dir="$out" \
    --cmdenv-express-mode=false >"$out/events.log" 2>&1
grep 'app.*packetReceived:count' "$out"/*.sca
```

The two sinks each report 44 received packets. Check the RPL Packet
Information in the event log to distinguish the two flows. A delivery
count alone cannot tell you which routing instance a relay used.

The following observations are from local release runs with OMNeT++
6.5.0 and INET 4.8.0. Use the indicated directory and configuration in
the command above. Thread formation uses `-f formation.ini`, with run 0 for packet
objects and run 1 for serialized frames. Access uses seed 1 and the other
examples below use seed 0. Keep a separate output directory for each run.

| Question | Directory and configurations | What to look for |
| --- | --- | --- |
| Can an idle device obtain an uplink grant? | [access](access/) · `NbIot`, `LteM`, `Coverage`, `Contention` | Each ordinary workload delivers 48 reports. Forcing two devices to select the same preamble on every attempt results in two access drops. |
| Can an exchange fit inside its Wi-Fi HaLow slot? | [access](access/) · `Halow`, `Robust`, `ShortSlots` | The first two runs deliver 48 reports each. The shortest slots leave all 48 queued after four seconds. |
| Which Thread partition survives? | [thread](thread/#form-a-partition-and-replace-a-missing-leader) · `Formation`, `LostLeader` | All three routers first select Leader 3. When its advertisements stop, routers 1 and 2 form a partition led by router 1. |
| Can a child attach with an older dataset? | [thread](thread/) · `ActiveDataset`, `StaleParent` | The child installs the network name at timestamp 7 and two UDP replies arrive. In the reverse case the child stays detached. |
| Can two roots share a channel? | [rpl](rpl/#two-roots-on-one-channel) · `TwoRoots`, `ConcurrentInstances`, `MulticastFlood` | Compare fixed membership with two simultaneous upward routing instances. In the multicast case a subscriber three links away receives 44 datagrams. |
| What happens when a relay hears a duplicate? | [ble](ble/#modeled-mesh-advertising-and-flooding) · `ManagedFlood`, `FloodGroup`, `FloodLocalDestination`, `FloodTtlZero`, `FloodTtlOne` | In ManagedFlood the destination accepts one message and counts two repeats. A unicast addressed to the middle node stops there. |
| How does a small L2CAP frame carry a longer datagram? | [ble](ble/) · `CreditChannel`, `Ipv6Compressed`, `Ipv6Segmented` | Compare credit grants and reconstructed SDUs. The receiver checks the UDP checksum for both IPv6 payloads. |
| When can a proxy skip the origin? | [coap](coap/#proxy-group-and-directory-profiles) · `ForwardProxyCache`, `ReverseProxyCache`, `ForwardProxyWrite`, `ReverseProxyWrite` | Two GETs need one origin request. Adding an intervening PUT changes the returned value from 21C to 23C and the origin sees three requests. |
| Who answers a group read? | [coap](coap/) · `GroupGet` | The client records two responding endpoints for one multicast request. |
| What can a client discover after a registration expires? | [coap](coap/) · `ResourceDirectory`, `DirectoryDiscovery`, `DirectoryFilter`, `DirectoryExpired` | The directory advertises registration and two lookup interfaces. The filtered lookup returns a 51-byte link before expiry and zero bytes afterwards. |

## Interpreting the results

The [field studies](../showcases/field/) compare packet-level examples.
The shared access models above accept reports on indexed gates. Their
companion `NbRadio`, `LteRadio` and `S1g` examples carry UDP through
INET radios. `MeshRadio` uses BLE advertising over a shared medium and
`InetIpv6` connects two INET IPv6 stacks through L2CAP.

For Thread, use `-f routing.ini -c AutoRole` for promotion and demotion,
`-f formation.ini -c PendingDataset` for delayed activation and
`-f commissioning.ini -c ProvisionedAttach` for unsigned admission.
With `-f border.ini -c BorderMatter`, a wired controller learns a light's
address using multicast DNS before sending a command over the border router.

RPL offers both flooding and a mode-3 multicast DAO tree. Try `RootCrash`
to observe a change of root and `ConcurrentDownward` to route toward
destinations owned by separate instances. The CoAP guide covers forwarded
blocks, notifications, ETag validation, group writes and directory paging.
The [evidence table](../doc/project/evidence/field-studies.md) distinguishes
local model choices from standards coverage.

For a repeatable comparison of the seven access examples, run
`python3 tests/check-access.py --mode release` from the repository root.
The check compares collector and access counters at the time limit.
It cannot distinguish a lost packet replaced by a duplicate from two
distinct deliveries.
