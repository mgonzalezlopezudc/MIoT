# MIoT documentation

Start with [installation and first run](../README.md), then
[read the two request times](src/users-guide/ch-reading-results.rst).
The [user guide](src/users-guide/ch-iot-overview.rst) helps you choose
a model. The [developer guide](src/developers-guide/ch-iot-extensions.rst)
shows where to follow a packet through the code.

## Showcases

| Model | Experiment |
| --- | --- |
| CoAP | [When does the temperature arrive?](../showcases/coap/doc/index.rst) |
| DTLS | [How much room is left for a sample?](../showcases/dtls/doc/index.rst) |
| MQTT | [Which readings survive a disconnect?](../showcases/mqtt/doc/index.rst) |
| MQTT-SN | [Who retries a lost publication?](../showcases/mqttsn/doc/index.rst) |
| 6LoWPAN | [Can one ping fit in a frame?](../showcases/lowpan/doc/index.rst) |
| IEEE 802.15.4 | [Who decides when to send the reply?](../showcases/ieee802154/doc/index.rst) |

## Building the documentation

Build the manual, the OMNeT++ module and message reference (NED and MSG)
and the C++ reference from the repository root. Use Python 3.13 or newer,
OMNeT++ 6.5.0 with the IDE, an INET 4.8.0 checkout, Doxygen and Graphviz.
The IDE supplies `opp_neddoc`, which needs an X display.

```bash
source ~/omnetpp-6.5.0/setenv
export OPP_NEDDOC="$(command -v opp_neddoc)"
python3 -m venv doc/_build/venv
source doc/_build/venv/bin/activate
python -m pip install -r doc/requirements.txt
INET_ROOT="$HOME/workspace/inet-4.8.0" make docs
python -m http.server --directory doc/_build/html 8000
```

Open [the local manual](http://localhost:8000/). The left navigation links
to the two references. Set `INET_ROOT` to the checkout you use for MIoT.
The build resolves external types against that checkout and links to the
INET 4.8 API. Doxygen scans [the library](../src/miot/), skipping generated
C++ files for message types. Check `doc/_build/cpp-warnings.log` for warnings.

The NED diagrams show all optional modules at once. The build renders
them a second time with more space between modules in temporary copies
of MIoT and INET. Only the diagram images and their clickable regions
change. Source listings and the models in the IDE keep their original
display settings.

If the IDE reports `SWTException: Invalid thread access`, run
`OMNETPP_DISABLE_DEADLOCK_DETECTION=1 make docs` with the same `INET_ROOT`.
This keeps the IDE's deadlock detector from opening the display first.

## Previewing changes

With the Python environment active, run `python doc/build.py --manual-only`.
This builds the guides and showcases without the IDE, INET or Doxygen.
It replaces the local site with a preview that omits both API links.
Run `make docs` to restore them. Both builds treat Sphinx warnings as errors
and prepare the site in a temporary directory before replacing the output.

## Where to make changes

* Edit the [installation](../README.md) and [integration](../INTEGRATION.md)
  pages at the repository root. The [contents](index.rst) link to the
  [user guide](src/users-guide/) and [developer guide](src/developers-guide/).
* Each [showcase](../showcases/) has a short configuration that includes
  a working [example](../examples/). Keep its question, figure and results
  in the adjacent `doc/` directory. Run the commands on the page with a
  fresh results directory before updating measurements.
* Edit API descriptions on the NED, MSG and C++ declarations. The build
  replaces the generated HTML, including the two references.

## Earlier versions

The [migration notes](src/migration-guide/development/) and
[protocol evidence](project/evidence/) describe work on the original INET
branches. Consult the [integration notes](../INTEGRATION.md) for the
standalone library and the source revisions from which it was extracted.
