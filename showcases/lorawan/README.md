# LoRaWAN in the field

Open [the offline replay](replay/index.html) in a browser. Select a study
and use **Key moment** to compare two runs at the same instant.

| Study | What changes between runs? | Qtenv packet guide |
| --- | --- | --- |
| [Water meters](replay/index.html#water) | The distant meter uses a slower radio rate to report a possible leak. | [Find the missing gateway report](doc/water.rst) |
| [Refrigeration](replay/index.html#cold) | The probe sends alarm changes between routine temperature reports. | [Trace the alert and acknowledgement](doc/cold.rst) |
| [Waste collection](replay/index.html#bins) | Twelve bins spread their uploads across five minutes before dispatch. | [Measure a collision](doc/bins.rst) |

Read the [field guide](doc/index.rst) for the deployment references,
simulated workloads, measurements and limits. After [building MIoT](../../README.md#build-on-linux),
run all six simulations from the repository root.

```bash
source setenv
python3 showcases/lorawan/verify.py --mode release
```

The runner prints the output directory. Compare its `traces.js` with
[the saved data](replay/traces.js) before replacing the replay after an
intentional change. To experiment with the inputs in [omnetpp.ini](omnetpp.ini),
run a single configuration in Qtenv.

```bash
cd showcases/lorawan
miot --release -u Qtenv -c Staggered -r 0
```
