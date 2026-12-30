# The midnight ramen counter

<iframe class="replay-preview" title="The midnight ramen counter comparison" src="../replay/index.html?preview#ramen"></iframe>

<a href="../replay/index.html#ramen">Play both runs</a> · [Simulation settings](omnetpp.ini) · [Network](RamenNetwork.ned) · [Trace analysis](scenario.py)

Six customers order one bowl each. The terminal sends exactly six orders.
By closing time the two cooks have made twelve bowls. Start the replay and
watch ticket **1**. How many times does it light up?

## Which cook gets the ticket?

The terminal publishes each order number once on the MQTT topic
`ramen/orders`. Both cooks have a permanent connection to the broker
during service. Only their subscription filters change.

| Run 0 | Filter at both stations | Cook 1 receives | Cook 2 receives |
| --- | --- | --- | --- |
| A · Independent subscriptions | `ramen/orders` | 1, 2, 3, 4, 5, 6 | 1, 2, 3, 4, 5, 6 |
| B · One shared group | `$share/kitchen/ramen/orders` | 1, 3, 5 | 2, 4, 6 |

In A, the broker forwards each order to both subscribers. Both copies
are intentional. In B, `kitchen` names a shared subscription group.
The broker picks one member per order. MIoT alternates the two connected
members in this run. Both runs use MQTT 5 with quality of service 0,
so this comparison needs no publication acknowledgements or retries.

## Trace the first two orders in Qtenv

![The order terminal and both cooking stations have separate links to a switch. The broker decides where the orders go.](qtenv-ramen.png)

Run `miot --release -u Qtenv -c Shared -r 0` from this folder. Press
**Ctrl+F5**, enter 2.7 s and filter **Message/Packet Traffic** for
`ramen/orders`.

<a href="../replay/packets/ramen.png">
  <img src="../replay/packets/ramen.png" alt="In Shared, four hops carry the first order to station zero. The next four carry the second order to station one.">
</a>

Follow the switch's outgoing hops. The first publication reaches the broker
through events #401 and #408. The broker sends a copy at #419. Event #426
takes it to `station[0]`, the first cook. Repeat the exercise from #472
to #497. This time the last hop goes to `station[1]`. The four rows for
each order describe two connections with a switch on each path.

If Qtenv displays **MQTT 3.1.1**, that is the protocol's
[fixed display name](../../../src/miot/applications/mqtt/MqttProtocol.cc).
The terminal and both subscribers record `protocolLevel = 5`. The broker
records `acceptLevel5 = true`.

## Read the counter at 11.1 s

Each station records its delivered payloads as bytes. The one-byte ASCII
values identify the orders. The analysis pairs them with 18-byte terminal
handoffs by position in the schedule. The first handoff occurs at 1.108 s
and the rest follow at 1.5 s intervals.

The replay gives each cook **2.2 s per ticket** in arrival order. In A
the next ticket arrives while the pot is still full. In B each cook gets
three seconds between orders. Choose **Key moment**. Both cooks in A are
working on order 5 while all six bowls in B are ready.

| Illustrated result | Bowls ready by closing | Last bowl ready |
| --- | ---: | ---: |
| Independent subscriptions | 12 | 14.312 s |
| One shared group | 6 | 10.812 s |

The simulator measures messages. The cooking times and bowls show what
those deliveries would mean under this kitchen rule. A slower cook could
build up a queue even with a shared subscription. The run exercises no
disconnects, order cancellations or customer pickups.

## Reproduce the comparison

With a release build, run both 18 s simulations from the repository root.
The output directory holds the raw recordings and `ramen.json`.

```bash
source setenv
output=$(mktemp -d)
python3 showcases/applications/run.py ramen --output "$output"
```
