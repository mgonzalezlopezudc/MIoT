# MQTT 5 DISCONNECT validation

**The client and broker now send Malformed Packet for every nonzero
DISCONNECT flag combination in the tested profile.** This closes a gap
identified by the [MQTT 5 inventory](../../../../doc/project/evidence/conformance/mqtt5.csv).
The [register](requirements.csv) adds one decision to review 34. It now
has 572 entries with a reviewed example out of 597.

[OASIS MQTT Version 5.0](https://docs.oasis-open.org/mqtt/mqtt/v5.0/os/mqtt-v5.0-os.html)
§3.14.1 requires validation of reserved flags. Section 4.13.1 distinguishes
the server obligation to close from the recommended error notification.
MIoT follows that recommendation with reason 0x81. Section 3.14.2.2.1
allows zero Property Length to be inferred from the Remaining Length.

## Exercise both roles

[Mqtt5DisconnectFlags](../../../protocol/mqtt/Mqtt5DisconnectFlags.test)
uses two separate TCP streams. A successful CONNACK precedes the broker
probe. A QoS 0 publication shows that the client accepted the scripted
server's CONNACK. Each peer sends a two-octet DISCONNECT. Sixteen runs
select flags 0 through 15 in both directions. The runner requires the
protocol completion marker for every run.

At `1d4d8db` the broker probe received zero bytes instead of three on the
first invalid form in both builds. A diagnostic copy omitted the broker
checkpoint to allow the later client check to run. The client probe also
received zero bytes in both builds. Both receivers already detected the
invalid header. The generic decoding exception led to silent closure.

[2671fb8](https://github.com/mgonzalezlopezudc/MIoT/commit/2671fb8)
uses the reason-coded error path for this MQTT 5 condition. The shared
decoder reports 0x81 and each endpoint uses its existing phase and
packet-size checks. No change was made to MQTT 3.1.1.

The final [source snapshots](affected.csv) and [claims](evidence.csv)
received separate [black-box reviews](reviews.csv). Both builds passed
the native fixture. Changing the expected reason to 0x82 in a release
copy failed the stream comparison. Valid zero flags produce no response
and either a close or a failure callback. With nonzero flags the probe
requires exactly E0 01 81 and a peer close with no failure at the checkpoint.
The probe does not establish callback ordering, final TCP teardown,
behavior under a restrictive packet-size limit or every legal way to
encode a reason.
