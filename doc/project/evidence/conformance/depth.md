# MIoT verification depth

The [live requirement register](../../../../tests/quality/requirements.csv)
records examples and limits. It declares no achieved depth for the current
port. Earlier model reports have narrower scopes and different inputs.

The [original CoAP target](../protocol/coap/standards.md#target-level)
applies to the selected UDP and DTLS workflows on the
[original branch](../model/coap/results.md). The IEEE 802.15.4
[family survey](../protocol/ieee802154/standards.md) mapped claims without
a simulation. The [DTLS scope](../protocol/dtls/standards.md#verification-depth)
includes faults and timers for selected mechanisms without claiming a
level for the entire family. The 6LoWPAN map identifies capabilities only.
See the [depth register](depth.csv) for the corresponding model records.

For a current pass, name the profile and source editions, record its target,
and reconcile the selected catalog with the current fixtures and run hashes.
Then record the achieved [level](status.md#verification-depth) with the
remaining gaps. See the [qualification reports](../../../../tests/reports/README.md)
for independent challenges to earlier examples and their follow-ups.
