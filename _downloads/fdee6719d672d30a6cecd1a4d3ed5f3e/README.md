# Which readings survive a subscriber outage?

A container publishes **4.0 °C**, **12.0 °C** and **4.1 °C**. The monitor
goes offline at 2 s and returns at 7 s. Run the same workload three times
to see why receiving only the final reading on reconnect can mean two
different things.

From the MIoT project root, run

```bash
source setenv
make -j4 MODE=debug
cd examples/mqtt5
for config in History FreshOnly LostSession; do
    out=$(mktemp -d "$MIOT_ROOT/out/$config.XXXXXX")
    miot --debug -u Cmdenv -f omnetpp.ini -c "$config" -r 0 \
        --result-dir="$out" --cmdenv-express-mode=false \
        '--cmdenv-log-prefix=[%l] event=%e time=%t module=%M: ' > "$out/log" 2>&1 || break
    echo "$out"
    grep 'MQTT ' "$out/log"
done
```

All three use QoS 1 and retain the latest value. The publisher attaches
a `seq` User Property to identify each reading across connections.
The monitor receives sequence 1 before shutdown. The table shows what
arrives **after** it returns. These are run 0 results with seed set 0,
a 12 s horizon, OMNeT++ 6.5.0 and INET 4.8.0.

| Configuration | Session Present | New SUBSCRIBE | Sequences on return | RETAIN |
| --- | --- | --- | --- | --- |
| History | 1 | No | 2, 3 | 0, 0 |
| FreshOnly | 1 | No | 3 | 0 |
| LostSession | 0 | Yes | 3 | 1 |

```mermaid
sequenceDiagram
    participant P as Container
    participant B as Broker
    participant S as Monitor
    S->>B: SUBSCRIBE port/+/temperature
    B-->>S: SUBACK, QoS 1
    P->>B: 1, 4.0 °C
    B->>S: 1, 4.0 °C
    S->>B: DISCONNECT
    P->>B: 2, 12.0 °C
    P->>B: 3, 4.1 °C
    Note over B: In FreshOnly, sequence 2 expires
    S->>B: CONNECT, Clean Start clear
    alt Session Present
        B-->>S: CONNACK, then remaining queued readings
    else LostSession
        B-->>S: CONNACK, no saved subscription
        S->>B: SUBSCRIBE
        B-->>S: SUBACK, then retained sequence 3
    end
```

The broker closes the first connection at 2.002013 s and accepts the
next CONNECT at 7.006052 s. The **5.004039 s** gap outlasts the 2 s
session in `LostSession` and fits within the 30 s sessions in the other
runs. In `FreshOnly` the broker receives the spike at 3.110092 s.
Its three-second lifetime ends at 6.110092 s. Look for `MQTT expired`
and check that the broker sends no nine-byte payload to the monitor.
The recovery reaches the broker at 5.110091 s and waits 1.895961 s.
The broker rounds remaining whole seconds down and forwards an expiry
interval of 1. This model checks expiry before starting onward delivery.
A QoS handshake already in progress has its own recovery state.

## Measure bytes and delivery

Sum `bytes` on client `MQTT transmit` and broker `MQTT send` lines
by application and direction. These are MQTT control packet bytes across
all TCP connections for that client, including properties and
acknowledgements. TCP/IP headers and TCP retransmissions are excluded.
The `bytes` field on `MQTT delivered` measures application payload only.

| Configuration | Container → broker | Broker → container | Monitor → broker | Broker → monitor |
| --- | ---: | ---: | ---: | ---: |
| History | 166 | 17 | 94 | 158 |
| FreshOnly | 181 | 17 | 90 | 117 |
| LostSession | 166 | 17 | 116 | 113 |
| Aliases | 123 | 20 | 106 | 147 |

In `Aliases`, the broker sends 48, 54 and 23 bytes for the three
PUBLISH packets. It binds alias 1 on each new connection, then omits
the topic name on the final delivery. `History` sends 45, 51 and 46
bytes. `Aliases` also restricts the monitor to one outstanding
publication. Its last reading waits for the preceding PUBACK, so use
the packet sizes for the alias comparison and keep the extra wait in
mind when comparing latency.

## Choose another experiment

Use the same command with `-c` and a name from [omnetpp.ini](omnetpp.ini).

| Configuration | What to look for in run 0 |
| --- | --- |
| SlowConsumer | One send credit. PUBREC advances QoS 2 to PUBREL. PUBCOMP frees credit for the next QoS 1 delivery. |
| PacketLimit | An 18-byte copy exceeds the subscriber limit. The following 17-byte packet fits and arrives. |
| FilterLimit | The client skips a subscription that exceeds the broker's 40-byte limit. It then obtains a grant for the short filter and receives all three jobs. |
| Takeover, RefusedTakeover | A new connection with the same identifier replaces the first. The old connection receives reason 0x8e. If the replacement allows only four bytes, the broker cannot send CONNACK and the original client keeps receiving the jobs. |
| BrokerRestart | The broker stops at 2 s and restarts at 3 s. Both clients resume before the Will is due. There are no Will deliveries. |
| SharedWorkers | Three jobs match two shared filters in group team. The two workers receive four and two deliveries. Inspect Subscription Identifiers 7 and 8. |
| RequestResponse | Binary correlation data distinguish the replies. The later request completes first in 0.308061 s, the earlier in 0.608076 s. One has no responder. Repeated User Properties arrive in order. |
| Mixed, ReverseMixed | The subscriber or publisher uses level 4. All three messages arrive. Inspect the subscriber's deliveredMessages count in both cases. |
| Assigned | Two empty client identifiers become miot1 and miot2. The monitor reuses miot2 and resumes its session. |
| Idle, NoPing | The broker overrides a requested 60 s keepalive. With 10 s both clients send PINGREQ near 10.104 s. With zero neither pings during this run. |
| DelayedWill, SuppressWill, EndSession | The publisher requests Will publication on orderly shutdown. Delivery occurs near 4.004 s after a 2 s delay. Resuming before a 10 s delay cancels it. A zero expiry override instead delivers near 2.004 s. |
| Echo, UnsupportedMethod | One simulated AUTH challenge succeeds. An unsupported method receives reason 0x8c while the monitor remains connected. |
| Redirect, RedirectLoop | A Server Reference sends both clients to broker port 1884. The one-hop limit stops a return trip to 1883. |

## Configure the profile

Set `protocolLevel = 5` on clients and `acceptLevel5 = true` on the
broker. The defaults preserve level 4 for existing examples and the
MQTT-SN gateway. The level 5 client applies `cleanStart` to its first
connection. It keeps application subscription intent separately from
confirmed grants and attempts to resume on reconnect. A broker refuses
a request to resume an existing session at another level. Clean Start
can replace it. The model stores state in memory and loses it on crash.

Workload times are offsets from the first accepted CONNACK. Write
`payload` and `correlation` as hexadecimal bytes and `expiry` in integer
seconds. Set `responseTopic` on a request and a nonnegative
`responseDelay` on a subscriber to turn it into a responder. A
subscription can use `subscriptionId`, `noLocal`, `retainAsPublished`
and `retainHandling`. Repeated `userProperty` children keep their order.
Shared delivery uses round robin per complete shared filter, favoring
connected members. A lost session permits reassignment of an unfinished
QoS 1 delivery. The broker discards unfinished QoS 2 work on session loss.

This is a selected [MQTT 5.0](https://docs.oasis-open.org/mqtt/mqtt/v5.0/os/mqtt-v5.0-os.html)
profile over TCP. Explicit client IDs use 1–23 ASCII alphanumeric bytes.
The application issues single-filter requests. The broker accepts
multiple filters per request. Server references use a host and port.
MIoT-Echo models one initial challenge with fixed data. It provides
no credential protection, TLS or reauthentication. A raw capture
starting after CONNECT needs external version context for unambiguous
decoding. See the [plan](../../doc/project/plans/mqtt-5.md) for the
clause mapping and further fault and boundary experiments.
