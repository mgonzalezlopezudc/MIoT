# Review 49 · IEEE 802.15.4 follow-up and Thread polling

Nine revised fixtures address the **11 priority-one IEEE 802.15.4 findings**
in [qualification 47](../47/findings.csv). These findings affected all 13
IEEE decisions for which every linked example was [challenged](../47/coverage.csv)
at `eed9b6b`. This follow-up covers those findings and the new Thread
examples. It leaves the original audit intact, including the 22 other
priority-one findings.

## What changed in the observations

| Finding in review 47 | What the revised fixture requires |
| --- | --- |
| `gk-I-addresses`, `gk-I-oversize` | The PAN coordinator sends the source-omitted frames and the device sends the destination-omitted frames. The fixture checks which MAC emits the frame and exercises both sides of the 127-octet limit. |
| `gk-I-beacon-access` | Busy and successful confirmations identify their own beacon requests. An extra confirmation after refusal fails the run. |
| `gk-I-ppdu-busy` | Noise alone changes from busy to idle after the threshold changes. A readback confirms 1 W before the 18 assessments during frame reception. |
| `gk-I-realignment` | The next transmission used to check the original channel and interval must be a periodic root beacon. A DATA frame at the expected time cannot satisfy the check. |
| `gk-I-grants`, `gk-I-removal` | A transmitted beacon contains the three contiguous grants. Device removal forbids a zero-start descriptor from submission onward. Coordinator removal advertises it four times and omits it on the fifth transmission. |
| `radio-018`, `radio-020` | DATA attempts at the transmitter retain the sequence number across ACK loss. The expiry indication identifies a device-transmit grant at beacon orders 0, 8 and 9. |
| `gk-I-poll-retry` | Separate cases delay the second poll until 25 or 56 ms. Each retransmission follows a new request. An autonomous retry after 50 ms would fail the longer case. |
| `radio-047` | A 6 ms simulation limit allows observation of the full 4 ms silence interval after the zero backoff draw in the forced-busy case. |

The [register](../../../quality/requirements.csv) retains the 606 decisions
from [review 48](../48/README.md), including 582 with direct examples.
Of 39 revised rows, 38 change only the evidence fingerprint. The remaining
row also clarifies what scanner tuning reveals about a busy channel.
No new full-suite coverage percentage follows from this targeted review.

## Thread and continuous integration

The [eight configurations](../../../../examples/thread/README.md#deliver-to-a-sleepy-child)
ran in both radio representations with seed 0. The [32 run records](scenarios.csv)
measure delays from the parent's UDP submission and list multiple results
in time order. Run 0 uses structured packets and run 1 uses serialized bytes.
The measured delays agree across both representations and builds. A queued probe reached
the child after 905.824 ms with 128 persistence units. With 32 units the
transaction expired after 491.52 ms. The always-listening control took
3.168 ms. The checker also distinguishes a repeated empty poll after
poll ACK loss from a second PHY reception after DATA ACK loss. Removing
the parent ACK timeout event from a copy of the latter log made the
checker fail on the missing timeout.

The cases cover two queued probes alongside direct traffic, a one-frame
limit and child retirement. They stop at 7.5 s. Packet names, modules
and timing correlate the ACKs. The checker does not decode their fields,
exhaust retries, verify the explicit overflow status or test address
reuse and multiple sleepy children.

## Evidence and reproduction

The [42 claims](claims.csv) and [12 independent reviews](reviews.csv)
pin the changed inventory entries by source and claim fingerprint.
[Additional inputs](inputs.csv) identify the separately reviewed Makefile
and scenario configuration by source hash. The [native results](native.csv)
cover the nine changed fixtures and the existing Thread MLE codec control.
The working tree was based on `141b9f8`. Generated runs stay under `out/`.

Run from the repository root with OMNeT++ 6.5.0 and INET 4.8.0.

```bash
source setenv
for mode in debug release; do
    make check MODE="$mode" || exit 1
    make check-iot MODE="$mode" || exit 1
    tail -n +2 tests/reports/black-box/49/native.csv | cut -d, -f1 |
        MODE="$mode" xargs -n1 tests/run-test || exit 1
done
```

The full scenario target includes the four scripts in `check-iot-smoke`
and five additional scripts. The workflow review checks the configured
selection for ordinary, scheduled and manual jobs. Local results do not
establish that a hosted job ran or restored the expected cache.
