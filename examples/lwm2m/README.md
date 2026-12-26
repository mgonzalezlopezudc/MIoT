# Manage a sleeping LwM2M device

How long does a Read wait when a device sleeps? In `TimelyWake`, the server
holds the second Read for **60.002 s**. Once sent, the Read takes another
**2.030 ms**. In `Expired`, the queued Read never leaves the server.

From the MIoT root, use a fresh output directory for each run.

```sh
source setenv
make -j5 MODE=debug
cd examples/lwm2m
mkdir -p "$MIOT_ROOT/out/lwm2m"
out=$(mktemp -d "$MIOT_ROOT/out/lwm2m/TimelyWake.XXXXXXXX")
miot --debug -u Cmdenv -f omnetpp.ini -c TimelyWake -r 0 \
    --result-dir="$out" --cmdenv-express-mode=false \
    '--cmdenv-log-prefix=[%l] event=%e time=%t module=%M: ' > "$out/run.log" 2>&1
grep 'LwM2M ' "$out/run.log"
```

Switch the configuration with `-c`. Use `-f lowpan.ini -c Lowpan` to run
the wireless example. To repeat with optimization, build with
`MODE=release` and select `--release`.

## Follow one command

The device sends a confirmable CoAP Register from its local socket. The
management server learns the peer address, port and any DTLS association.
It replies with two Location-Path segments, then sends a Read back to
the same socket. In these examples the returned location is `/rd/a1`.

```mermaid
sequenceDiagram
    participant D as Device
    participant S as Management server
    D->>S: POST /rd with Queue Mode and 300 s lifetime
    S-->>D: 2.01 Created, location /rd/a1
    S->>D: GET /3/0/0
    D-->>S: 2.05 Content, MIoT
    Note over D: Offline 93 s after last transmission
    Note over S: At 120 s enqueue another Read
    D->>S: POST /rd/a1 on wake
    S-->>D: 2.04 Changed
    S->>D: GET /3/0/0
    D-->>S: 2.05 Content, MIoT
```

The following times use registration acceptance as zero. The server
received the first Read response about 2 ms later. The device starts its
wake alarm on receipt of Created. Each side independently uses CoAP's
maximum transmit wait of 93 s, derived from the default timeout,
retransmission limit and random factor. Client transmissions reset its
awake interval. The server infers availability from received traffic.

| Configuration | Second Read due | Server action | Final outcome |
| --- | ---: | --- | --- |
| AlwaysReachable | 120 s | Send immediately | Manufacturer received at 120.002 s |
| TimelyWake | 120 s | Send at Update arrival, 180.002 s | Manufacturer received at 180.004 s |
| Expired | 120 s | Discard at 300 s | Late Update gets 4.04. A new Register receives /rd/a2. |
| QueueFull | 120 s | Admit the Read and discard a third one at 121 s | Only the admitted Read leaves at wake |

These are seed 0 results on the wired topology. Sleep suppresses delivery
to the application. Radio power and energy consumption remain outside
this experiment. The queue is first-in, first-out with a configurable
limit and discards new arrivals when full. Replacement and expiry retire
the old registration's pending work.

Use the log's endpoint, location, operation number and session together.
`queueWait` measures enqueue to first transmission. The response log gives
the time from that transmission through final response. The CoAP
`retransmission:count` scalar counts retries. `commandsSucceeded`,
`commandsFailed` and `commandsDiscarded` count management outcomes.
CoAP codes in the log use wire integers. For example, 69 means 2.05
Content and 132 means 4.04 Not Found.

## Distinguish the ACK from the final response

The device takes 4 s to prepare each Read response. It first sends an empty
ACK, which stops retransmission of the request. The server keeps the
operation in flight until it receives a matching response or CoAP reports
failure. A separate confirmable response has its own ACK and retries.

In the two loss runs, [the scenario manager](LwM2mLossNetwork.ned) sets
the bit error rate on the client-to-switch link to 1 from 2 s to 110 s of
simulation time. Registration has already succeeded. The server-to-client
direction stays available. This is a deterministic outage for the
experiment. Queue Mode is off so the 93 s awake window cannot determine
the result. The 300 s registration outlasts both 260 s simulations.

| Configuration | First Read, seed 0 | Server request retries | Second Read |
| --- | --- | ---: | --- |
| Delayed | Empty ACK arrives at 1.003 s. Content arrives at 5.003 s. | 0 | Waits 3.002 s in the queue, then completes at 9.005 s. |
| LostAck | Request starts at 3.001 s during the outage. CoAP reports a confirmable exchange timeout at 76.917 s. | 4 | Scheduled after recovery, completes at 135.003 s. |
| ResponseTimeout | Empty ACK arrives at 1.003 s before the outage. The 247 s request deadline expires at 248.001 s. | 0 | Waits 246 s in the queue, then completes at 252.003 s. |

In each loss run the switch discards the original separate response and
all four retries. In `LostAck` it also discards one `CoapAck` and four
`CoapCachedAck` frames. Compare the client and server
`retransmission:count` separately. The client retries the response even
when the server has stopped retrying the request. In each loss run the
server records one command failure and one success. The deadlines use
the existing CoAP defaults, including randomized initial retry timing.

## Choose a scenario

| Configuration | What to look for |
| --- | --- |
| Factory, Refresh | Read Manufacturer and De-register. Refresh sends empty Updates at approximately 20 s and 40 s for a 25 s lifetime. |
| Delayed, LostAck, ResponseTimeout | [Compare a separate response, ACK loss and response loss](#distinguish-the-ack-from-the-final-response). |
| Management | [The command list](management.xml) sets and unsets attributes, creates an instance, writes 17 and attempts a mixed write. The next Read still returns 17. Execute resets it to zero. Four intentional error responses cover the mixed write, Security access, Read format and Write format. |
| Secure | Model a pre-shared-key DTLS handshake. On the server, compare the nonzero session IDs for contact and downlink. The device has its own local ID. |
| Reporting | The initial level is 95. A sample of 80 at 3 s crosses the threshold. The device sends 80 at 10 s and again at 70 s relative to Observe, then 96 at 80 s. Compare the client send times with server arrivals. |
| ReportingZero, ReportingShort | A maximum period of zero or below the 10 s minimum suppresses periodic reports. |
| TwoObservers | The updater host acts as a second server. Its Device Read succeeds and its reboot attempt gets 4.03. Only this server receives the final level of 79 after the primary cancels. |
| DeleteObserved | Deleting an observed local instance ends the relation with a 4.04 response. |
| Send, Muted | The client sends a single battery record to /dp unless the server sets Mute Send. |
| Firmware, FirmwarePush | [Pull](firmware.xml) with CoAP Block2 from the updater or [push](push.xml) via Block1. State progresses through Downloading, Downloaded and Updating. After 2 s of simulated installation, a new Register and Reads show result 1 and version 2.0. |
| FirmwareStorage, FirmwareIntegrity, FirmwareInstall | Storage exhaustion, integrity failure and installation failure give results 2, 5 and 8. Version remains 1.0. |
| Bootstrap, BootstrapMismatch, BootstrapInterrupted | [Provision](bootstrap.xml) the management account over UDP. Different Short Server IDs cause Finish to fail. With no Finish the client discards staged data after 247 s and retries with the original bootstrap peer. |
| Lowpan | In [lowpan.ini](lowpan.ini), native 6LoWPAN reports three successful client data frame transmissions and two server transmissions. Two client fragments carry the registration. The reverse Read takes 14.048 ms. |

In command XML, `after` is an offset from acceptance of Register. List
commands in time order. The default method is GET. Set `observe` to 0
for registration and 1 for cancellation. A command with `field` children
encodes their absolute paths as SenML CBOR. New registrations recreate
Observe commands and commands marked `repeat="true"`. Ordinary Updates
preserve existing observations. On a firmware reboot the simulated object
values and accounts survive. The registration and observations are rebuilt.
The model uses a fixed successful version and explicit failure parameters.
It never runs downloaded code.

## Resource and format profile

The examples use the OMA LwM2M 1.2.2
[Core](https://www.openmobilealliance.org/release/LightweightM2M/V1_2_2-20240613-A/HTML-Version/OMA-TS-LightweightM2M_Core-V1_2_2-20240613-A.html)
and [Transport Bindings](https://www.openmobilealliance.org/release/LightweightM2M/V1_2_2-20240613-A/HTML-Version/OMA-TS-LightweightM2M_Transport-V1_2_2-20240613-A.html)
as references. The advertised protocol version is 1.2. Core Appendix E
defines the standard object versions below. The simulation implements
a subset of each.

| Object | Supported paths and operations |
| --- | --- |
| Security 0 v1.2 | Factory URI, bootstrap flag, security mode, modeled key slots and Short Server ID. Hidden from registration and management. |
| Server 1 v1.2 | Read ID 0, read/write lifetime 1, notification storing flag 6, UDP binding 7 and Mute Send 23. Execute Update Trigger 8. |
| Access Control 2 v1.1 | Fixed Device ACL in TwoObservers. The owner manages the device. The other server can read Device and configure observation attributes. |
| Device 3 v1.2 | Read Manufacturer 0, Firmware Version 3, Available Power Sources 6/0, Battery Level 9, Error Code 11/0 and Supported Binding 16. Reboot 4 restarts registration. |
| Firmware Update 5 v1.2 | Write Package 0, read/write Package URI 1, Execute Update 2 or Cancel 10, read State 3, Result 5 and Delivery Method 9. |
| Local object 33600 v1.0 | Multiple instances. Resource 0 is a non-negative integer, 1 resets it and 2 stores opaque bytes. POST to the object creates, POST to the instance merges and PUT replaces. DELETE removes the instance. |

| Content-Format | Modeled use |
| --- | --- |
| 0, text/plain | Single-resource reads, writes and notifications. Boolean values use 0 and 1. |
| 40, application/link-format | Registration and Discover with numeric paths. |
| 42, application/octet-stream | Opaque local resource and firmware upload. |
| 112, application/senml+cbor | Absolute names with one integer, printable ASCII string, Boolean or binary value. Definite-length containers only. |

The fixed secondary account requires an always-reachable factory UDP
client with immediate Reads. The model supports a single observation per
resource per server, integer thresholds and one management command in
flight per registration. It does not implement a general ACL editor,
offline notification storage, composite methods, the complete OMA format
set or arbitrary Bootstrap object layouts. Loss of a DTLS association
requires fresh registration. The DTLS model simulates record overhead and
session handling without providing real credential protection.
