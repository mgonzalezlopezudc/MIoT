# MIoT application showcases

Open [the gallery](replay/index.html) in a browser and start the stadium
replay. Choose **Key moment**. Half the wristbands on the left have
changed colour. On the right, every wristband is waiting for the beat.
Step through the deliveries to see how the same messages produce two
different light shows. All comparisons work offline.

Open **Packet exchange in Qtenv** under the measurements to inspect
the packets from run 0. Select a capture for the full-size view.
Each guide below pairs a Qtenv network capture with the packet records
and explains why the chosen protocol helps in that setting. **Sending
Time** gives the start of a hop in seconds. Follow **Relevant Hops**
to distinguish a packet crossing a switch from a new application message.

| Experiment | Question |
| --- | --- |
| [The broken mountain link](alpine) | Can a gust reach the valley display after a relay link fails? |
| [The midnight ramen counter](ramen) | Why do six orders produce twelve bowls? |
| [A window for meteors](observatory) | Will a command survive until a sleeping controller wakes? |
| [Fireworks on the harbour](fireworks) | Should a returning display play every cue it missed? |
| [Manta after dark](manta) | Can a tracker lose the ray even when every update arrives? |
| [The photo finish](finish) | Who asks again when the first photo request disappears? |
| [Stadium light show](stadium) | Can different receivers change colour together? |
| [Wildfire alarms](fire) | How many simultaneous alarms reach the gateway? |
| [Refrigerated container](port) | Does the monitor learn about a spike during an outage? |
| [Conveyor sorting](conveyor) | Does the reply make the diverter deadline? |
| [Greenhouse](greenhouse) | Can a short hot spell fall between polls? |
| [Drone flyby](drone) | How much data fits in a short radio contact? |
| [Streetlight outage](blackout) | When does control notice a failed link? |
| [Firmware download](firmware) | Can larger blocks save time despite fragmentation? |
| [Rising river](river) | What does an extra five seconds of warning cost? |
| [Parking guidance](parking) | Does the sign still point to an empty space? |
| [Bike computer](cadence) | Can a Bluetooth LE cadence sensor capture a two-second sprint? |
| [Espresso by weight](espresso) | How much coffee flows while the machine waits for the next Bluetooth LE reading? |
| [Baggage reader](baggage) | Can an active scanner learn the tag name before the bag leaves? |

## From sunset to the meteor shower

Watch [MIoT after dark](replay/after-dark.mp4), a 24-second tour of
the three comparisons, or play them at your own pace.

Start with [the mountain replay](replay/index.html#alpine). Step through
reading 11 after the link fails. At [the ramen counter](replay/index.html#ramen),
count the tickets for order 1. In [the observatory](replay/index.html#observatory),
watch the deadline pass while the controller sleeps. Each comparison uses
one pair of recorded runs. The guides explain how the replay turns those
events into wind speeds, bowls of ramen and a moving dome.

Run all six configurations with a release build from the repository root.

```bash
source setenv
output=$(mktemp -d)
python3 showcases/applications/run.py alpine ramen observatory --output "$output"
```

## When is a late packet still useful?

Start with the [30-second film](replay/three-stories.mp4), then step
through each replay.

Watch the [harbour display](replay/index.html#fireworks) play five cues
at once. Then follow the [manta tracker](replay/index.html#manta) as old
positions arrive. At the [finish line](replay/index.html#finish), the
camera can wait. A second request still retrieves the same photo.

Run those six configurations from the project root with a release build.

```bash
source setenv
output=$(mktemp -d)
python3 showcases/applications/run.py fireworks manta finish --output "$output"
```

## Run just the Bluetooth LE experiments

From the repository root with a release build, run the three pairs and keep
their result files in a fresh directory.

```bash
source setenv
output=$(mktemp -d)
python3 showcases/applications/run.py cadence espresso baggage --output "$output"
```

The bike computer and espresso machine each connect to one sensor and
subscribe to its measurements. The baggage reader asks each passing tag
for a name during discovery. It never needs a connection.

![The computer or machine discovers the sensor value and enables notifications before receiving readings.](ble-subscription.svg)

In Qtenv, **Message/Packet Traffic** shows when a radio starts sending.
**Log** shows what the receiver decodes. Open the guides to
follow the [subscription](cadence/README.md#how-the-computer-subscribes),
the [weight that stops the shot](espresso/README.md#follow-the-reading-that-stops-the-pour)
or the [request for a bag name](baggage/README.md#follow-the-scan-on-channel-37).
The diagram groups discovery messages and omits empty radio packets.

## Repeat the experiments

After [building the release library](../../README.md), check every
pair from the project root.

```bash
source setenv
python3 showcases/applications/run.py --check
```

The check runs both configurations and compares their outcomes and extracted
traces with [the gallery data](replay/traces.js). To keep the event logs,
scalars, vectors and extracted JSON for just the drone and firmware
experiments, choose a fresh directory.

```bash
output=$(mktemp -d)
python3 showcases/applications/run.py drone firmware --output "$output"
```

Each folder contains the network configuration and a Python analysis that
separates measured protocol events from the workload and decision rules.
For example, the greenhouse uses real CoAP arrival times and a prescribed
temperature trace. A vent opening does not change the trace. Results describe
these workloads and seed 0.

After reviewing an intentional change, regenerate all saved measurements
with `python3 showcases/applications/run.py --refresh`. Reopen the gallery
and repeat the check. The replay uses seconds internally and expands brief
intervals such as the two radio hops in the mountain scene.
