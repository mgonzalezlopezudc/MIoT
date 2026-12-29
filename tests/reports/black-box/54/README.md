# Review 54 · Protocol evidence, Thread services, SCHC and energy

This follow-up revisits the [43 remaining findings](resolution.csv) from
[qualification 52](../52/findings.csv). [Review 53](../53/README.md)
addressed the first 17. The changes start from `f5e4975`. The two
reviews together account for all 60 findings, including cases where a
narrower claim better describes what the simulation can establish.

The [native results](native.csv) cover 40 affected fixtures and the
Thread message codec in both debug and release. The [scenario results](scenarios.csv)
include 84 Thread, 31 SCHC and 14 energy runs per build. The [review records](reviews.csv)
identify the exact combinations of fixture and [claims](claims.csv) checked
by independent reviewers. The [additional inputs](inputs.csv) identify
the reviewed example configurations and analysis helper.

The [register](requirements.csv) retains all 606 decisions from review 53.
Of these, 581 have direct examples. Eighteen evidence digests changed
because a linked test or claim changed. No requirement gained or lost a
direct example. This targeted review does not recompute the full-suite
challenge counts.

## What changed in the checks

**DTLS.** A ClientHello event filter can reject a candidate without
failing the test. The fallback cases now save the offer observations
and require them at an establishment checkpoint. The final-flight
check gives both late Finished inputs a 200 ms observation window and
matches the earlier ACK to its record. Several service-cost checks
count delay samples, which cannot identify the work charged to a
particular request.

**6LoWPAN and IEEE 802.15.4.** A hook can log a queue decision even if
the forwarding path ignores it. The route-over test now checks the
source acceptance time and matches each router acceptance to a completed
packet by fragment offset and the configured 1 ms delay. The lifetime
case checks the prepared 6 ms deadline and excludes an immediate drop
at submission. An infeasible frame may be rejected before the deadline.
The reassociation case requires the stale foreign-PAN command at the
receiving MAC before evaluating the retained address.

**Messaging.** MQTT wildcard cases use distinct payloads and check
delivery history after each unsubscribe. MQTT-SN now requires a valid
reply for B before a new C publication in the stale-reply scenario.
The sleepy drain checks ACK receipt at the gateway before its next
send. CoAP admission is exercised with 50 and 250 ms peer delays,
and cancellation matches the four-byte reset to the notification ID.

## What the new experiments establish

The [Thread service checks](../../../../examples/thread/README.md#use-ordinary-udp-applications)
exercise the attachment, forwarding and resolution path with INET UDP
applications. The six transaction scenarios distinguish simultaneous
polls, retirement in flight, delayed confirmation, address reuse,
reparenting and the expiry boundary. UDP counts and timing leave
payload identity unchecked.

The [SCHC downlink cases](../../../../examples/schc/README.md#recover-a-fragmented-downlink)
compare frame bytes before the MIC, check RX1 and RX2 timing, and
trace each successful reconstruction to UDP delivery. The uplink
timer and abort cases check the All-1 fragment number on the wire.

The [energy comparison](../../../../examples/energy/calibration/README.md)
uses matched idle and unmetered controls. All five loaded configurations
deliver one 16-byte reading within 250 ms. The sleepy Thread model
uses 11.69 µC above sleep per empty poll, about 34% below the separate
17.63 µC hardware reference. Device profiles cover different electrical
loads, so the results cannot rank battery life across protocols.

As negative controls, seven altered Thread traces failed verification.
Changing the received SCHC ACK request from `80` to `81` in a copy of
the lost-final log also failed, as did substituting 150 mW for the
Thread sender's recorded radio power. These controls exercise the
analysis of saved data. They do not change the simulated protocols.
