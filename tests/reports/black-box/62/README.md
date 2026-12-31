# Review 62 · Protocol boundaries and CoAP follow-up

Two revisions follow the [frozen qualification](../61/README.md).
The [register](requirements.csv) at the second revision contains 620
topics, 593 with direct examples. The [local runs](checks.csv) give the
fixture hashes, revisions and results. The only model change since the
qualification is the Bluetooth disconnect correction.

## Boundary checks at 35c4191a

[Nine reviews](boundary-reviews.csv) cover [44 claims](boundary-claims.csv)
at `35c4191a97d5b04946f655830afc8a29b7d4850e`. The [hosted jobs](https://github.com/mgonzalezlopezudc/MIoT/actions/runs/52991245853)
passed [811 native fixtures](native.csv) per mode, with 811 named success
markers and 811 aggregate successes in each log. The basename counts
match the full inventory, including both occurrences of each repeated
name. Local checks covered 14 files per mode using the [revised
libraries](libraries.sha256).

* The original BLE endpoint failed the unknown destination channel
  test by remaining silent. It now returns Command Reject with Invalid
  CID. A known destination with the wrong source still gets no reply.
  A valid pair then receives the matching response. After the fix,
  the previous reconfiguration check failed on the additional reject
  packet after the 65-byte probe. The revised check requires its bytes
  as well as the preceding disconnect.
* RPL retained the original root via a second eligible parent. The
  enhanced BLE setup distinguished two Pending responses from a
  restarted timer and covered link termination. The restricted access
  checks included adjacent association IDs and the wrong page. These
  profile examples leave the three partial register entries open.
* The CoAP ingress probe initially expected the wrong token length on
  a reserved code. Both builds rejected that expectation. The corrected
  probe checks the actual one-byte token. Six aiocoap replies now enter
  the running proxy exchange, with a delayed final ACK and separate
  client completion checks.
* The MQTT fixtures exercise a second subscription option, quota on
  both roles, reconnect, packet sizes, expiry and alias state.
  [Review 63](../63/README.md) revisits permitted response orders.
* The 6P checks compare the two negotiated schedules on success,
  conflict, confirmation loss, timeout, late delivery and CLEAR.

The first failures above are diagnostic observations. The execution
table lists the final saved inputs. It does not combine initial failed
attempts with the reviewed results.

## CoAP follow-up at dfc26285

[Seven reviews](followup-reviews.csv) cover [12 claims](followup-claims.csv)
at `dfc262854e3ad7164be1d981506cea97d50f78f4`. The [hosted jobs](https://github.com/mgonzalezlopezudc/MIoT/actions/runs/52993299931)
passed 41 selected fixtures and the radio checks per build. All five
revised CoAP fixtures also passed in a clean local build using the
[separate library hashes](followup-libraries.sha256).

| Earlier challenge | New observation |
| --- | --- |
| radio-052 | Compare complete discovery links, accepting either order in the specified list. |
| radio-053 | Match the entire retransmitted IPv4 GET and check the IPv6 completion and late Reset separately. |
| radio-060 | Count the first and duplicate NON arrivals and distinguish them from handler execution. |
| radio-067 | Establish a registration before testing explicit cancellation or Reset. Check delivery of the cancellation stimulus. |
| radio-070 | Establish the successful initial Observe response before timing the next refresh. |

The cancellation locator now includes RFC 7641 §4.5. The freshness test
samples three seeds, which cannot establish a delay distribution. The
workflow runs the radio checks in both simulation jobs. The shared
validator remains pinned to `bc7df386279140d975f961ad8df1c8a27d6c7645`.
