# MQTT-SN topic isolation and recovery

Two clients used the same topic number for different names. Each received the right byte. Separate cases checked a broker outage and reuse of the unsubscribe identifier after subscribing again.

## Evidence

Each native fixture passed in debug and release. Blank cells denote support files.
The [source hashes and results](affected.csv) identify the tested inputs.
The [claim register](evidence.csv) distinguishes direct examples from local
checks. Each [independent review](reviews.csv) binds the file and its claims.
The reviewers used the listed file snapshots with dependencies from
`6a5961db331d247d243e3af48503faf94cc73aa3` or the listed companion snapshots.

## Negative controls

- `mqtt-108` rejected `check("secondSensor.app[0]", 'B') → check("secondSensor.app[0]", 'A')`.
