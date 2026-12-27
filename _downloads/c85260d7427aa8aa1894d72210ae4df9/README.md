# Following a reading through an MQTT-SN gateway

The observer receives `24.0` even though the link dropped every
packet when the sensor first sent that reading. To find the retry,
look on the UDP side of [MqttSnNetwork](MqttSnNetwork.ned). The sensor
waits for the gateway's acknowledgement. By the time the sensor's
timer expires, the link has recovered.

![The sensor talks to the gateway over UDP. The gateway and observer use MQTT over TCP.](../../showcases/mqttsn/doc/network.svg)

After [building and activating MIoT](../../README.md#build-on-linux),
run these commands from `examples/mqttsn`.

```sh
out=$(mktemp -d)
miot --release -u Cmdenv -c Qos1Loss -r 0 --result-dir="$out"
opp_scavetool query -l -T s -f 'name =~ "deliveredMessages:count"' "$out"/*.sca
```

## Count each direction separately

The observer receives temperatures. The sensor receives a command.
In [omnetpp.ini](omnetpp.ini) the hexadecimal payloads `32332e35`
and `32342e30` spell `23.5` and `24.0`. The command `01` is one binary
byte. All runs below use seed set 0 and end at 8 s.

| Configuration | Observer deliveries | Sensor deliveries | Event to inspect |
| --- | ---: | ---: | --- |
| `General` | 2 | 1 | The gateway forwards a QoS 0 publication in each direction. |
| `Qos1` | 2 | 1 | The gateway registers a concrete topic after a wildcard subscription. |
| `Qos2` | 1 | 1 | Each hop completes its own four-message exchange. |
| `Qos1Loss` | 2 | 1 | The outgoing bit error rate is one from 1.15 to 1.35 s. |
| `SleepingSensor` | 0 | 1 | The sensor polls the gateway for the queued command. |
| `Connectionless` | 2 | 0 | Predefined topic 5 lets the sensor publish at QoS −1 without CONNECT. |
| `Discovery` | 2 | 1 | Local IPv4 discovery precedes the QoS 1 exchange. |
| `Wireless` | 2 | 1 | The stationary sensor uses Wi-Fi, IP and UDP. |

The [retry showcase](../../showcases/mqttsn/doc/index.rst) compares
two runs with identical publication times. In `SleepingSensor` the
application asks the gateway to buffer messages. To study energy use,
add a radio power model. The wireless example uses no native ZigBee
binding.

See the [user guide](../../doc/src/users-guide/ch-mqtt-sn.rst) for
topic formats and the [original verification record](../../doc/project/evidence/model/mqttsn/coverage.md)
for the binary payload checks.
