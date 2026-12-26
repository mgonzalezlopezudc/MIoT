# Which readings reach the factory display?

The factory adds a production line. Does the display need a new
subscription? In [MqttNetwork](MqttNetwork.ned) the display asks for
`factory/+/temperature`. The plus sign matches one level of the topic
name, so the broker can forward all three readings from
`factory/line1/temperature` and any readings from a new line that
follows the same naming scheme.

![A publication reaches a broker and then a subscriber on separate connections.](../../doc/src/users-guide/figures/mqtt-delivery.svg)

After [building and activating MIoT](../../README.md#build-on-linux),
run the [configurations](omnetpp.ini) from `examples/mqtt`.

```sh
out=$(mktemp -d)
for c in General Qos1 Qos2 Retained PersistentReconnect; do
    miot --release -u Cmdenv -c "$c" -r 0 --result-dir="$out"
done
opp_scavetool query -l -T s -f 'module =~ "**.subscriber.app[*]"' "$out"/*.sca
```

## Count the readings first

Read `deliveredMessages:count` and `deliveredBytes:sum` at the
subscriber after eight seconds. The hexadecimal payload `32332e35`
spells `23.5`. Each delivery adds four bytes to the total. MQTT and
TCP headers don't count.

| Configuration | Readings | Bytes | What changes? |
| --- | ---: | ---: | --- |
| `General` | 3 | 12 | The sensor publishes at offsets 1, 3 and 5 s after connection acceptance. |
| `Qos1` | 2 | 8 | Each leg acknowledges each publication. |
| `Qos2` | 1 | 4 | Each leg uses a four-message exchange. |
| `Retained` | 1 | 4 | The display subscribes after the broker has stored the latest value. |
| `PersistentReconnect` | 2 | 8 | The broker keeps the second value for an offline display. |

The first three workloads offer different numbers of readings.
To isolate quality of service (QoS), give the publisher the same
action times and payloads in each run before comparing overhead.

## Which state survives?

In `PersistentReconnect` the display stops at 2 s and returns at 4 s.
Try the [reconnect showcase](../../showcases/mqtt/doc/index.rst) to
repeat the outage with a clean session. Compare that queue with
the [retained value](../../doc/src/users-guide/ch-mqtt.rst) available
to a new subscriber.
