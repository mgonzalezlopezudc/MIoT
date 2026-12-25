# Which readings reach the factory display?

A sensor on line 1 publishes three temperatures. A display wants
every line's temperature. The broker in [MqttNetwork](MqttNetwork.ned)
matches the filter `factory/+/temperature` to the publisher's topic
`factory/line1/temperature`. The plus sign consumes the line name.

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

The table gives `deliveredMessages:count` and `deliveredBytes:sum` at
the subscriber in eight seconds. The payload `32332e35` is hexadecimal
for the four characters `23.5`. The byte count excludes MQTT and TCP
headers.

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
