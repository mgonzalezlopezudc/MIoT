# Stadium light show

<iframe class="replay-preview" title="Stadium light show comparison" src="../replay/index.html?preview#stadium"></iframe>

<a href="../replay/index.html#stadium">Play both runs</a> · [Simulation settings](omnetpp.ini) · [Trace analysis](scenario.py)

Twenty-four MQTT wristbands in six seating sectors receive three color cues from a show controller. Each publication carries an absolute execution time and an RGB color. The MQTT broker forwards the same publications in both runs. The modeled sector paths impose 4–70 ms of one-way delay on the wristband links to represent uneven distribution delays.

The replay reads actual MQTT application delivery times. `Immediate` changes the color upon delivery. `Timed` holds the color until the specified beat, with local timer errors of −1.2 to +1.2 ms. A cue that misses its local trigger time lights on arrival. The playback model assumes pre-synchronized clocks and instantaneous LEDs.

| Actuation policy | MQTT deliveries | Worst flash spread | Beats within 5 ms |
|---|---:|---:|---:|
| On receipt | 72/72 | 66.15 ms | 0/3 |
| Timed | 72/72 | 2.40 ms | 3/3 |

Flash spread is the interval between the first and last wristband firing for a cue. Every cue in this run arrives at least 58.76 ms before its beat, so local timer error determines the timed spread.
