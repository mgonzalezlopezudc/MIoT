# Review 48 · Two MQTT 3.1.1 rules missed by the identifier scan

The body and the summary appendix both contain **141 distinct statement
identifiers** after combining two spellings of the DUP marker. The earlier
scan recognized 139. It required a hyphen before the last number and
dots everywhere else. It also read a line break inside one identifier.
The [local worksheet](../../../../doc/project/evidence/conformance/README.md)
now compares the body, appendix and register independently. Running it with
the earlier register reported exactly the two IDs below.

## What the broker sees

The [admission fixture](../../../protocol/mqtt/Mqtt311Admission.test) uses
a scripted TCP peer. It passed in [debug and release](native.csv).
Its [claims](claims.csv) and [reviews](reviews.csv) include the existing
admission cases as well as both additions.

| Printed ID | Trigger | Required observation and local choices |
| --- | --- | --- |
| `MQTT-3.1.2.7` in §3.1.2.4 | A clean client publishes a retained QoS 1 value, receives PUBACK and closes. A different clean client subscribes at QoS 0. | The retained value survives the first session. The fixture accepts SUBACK before or after the retained delivery. The exact single replay is a fixture choice. The observation covers a session boundary only. |
| `MQTT-3-8.3-4` in §3.8.3 | After a successful CONNECT and ping, send one valid filter and change only its Requested QoS byte. Repeat on a fresh connection for each possible byte. | The broker must close for all 253 malformed values. The test also requires silence before closure. The three valid controls require the requested grant and a new ping response. Those exact grants and deadlines are local expectations. |

The initial retained-message check failed at 8.06108736 s. In the diagnostic
run the application received data at 7.8651144 s and 8.06914032 s.
The second delivery fell just beyond the 200 ms checkpoint. Allowing 600 ms
for both replies preserved the exact bytes and the two permitted orders.
Neither checkpoint comes from MQTT.

The [updated register](requirements.csv) has 606 decisions, including 582
with direct examples. Both new links follow the [full audit](../47/README.md)
and have separate per-file reviews. They do not change the historical
results in that qualification.
