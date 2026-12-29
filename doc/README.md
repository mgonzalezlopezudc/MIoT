# Building and editing the MIoT documentation

The first temperature read takes 83.904 ms. To find out where the
time went, start with the trace in the manual. Look up the client's
timers in the NED reference, then follow the packet into the C++
method that reports the result. A full build links all three.

To run the example first, see [installation](../README.md) and
[reading the results](src/users-guide/ch-reading-results.rst). To check
the diagrams and text alone, use the [manual preview](#previewing-changes).

## Showcases

The [application gallery](../showcases/applications/README.md) compares pairs
of runs. Each scene uses its own README as the manual page. After
editing an experiment, use `python3 showcases/applications/run.py --check`
to verify the recorded data and open the local replay to check the visuals.

| Model | Experiment |
| --- | --- |
| RPL | [A broken radio link above the valley](../showcases/applications/alpine) |
| MQTT 5 | [Two cooks sharing a stream of orders](../showcases/applications/ramen) and [fireworks after a disconnect](../showcases/applications/fireworks) |
| 6TiSCH | [Tracking a manta ray](../showcases/applications/manta) |
| LwM2M | [A sleeping observatory controller](../showcases/applications/observatory) |
| Bluetooth LE | [Bike computer](../showcases/applications/cadence), [espresso scale](../showcases/applications/espresso) and [baggage reader](../showcases/applications/baggage) |
| LoRaWAN | [Water meters, refrigeration and waste collection](../showcases/lorawan/doc/index.rst) |
| CoAP | [When does the temperature arrive?](../showcases/coap/doc/index.rst) and [the photo finish](../showcases/applications/finish) |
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

After a full build, use `python doc/build.py --preview` for repeated edits
to a chapter or figure. Open `doc/_build/preview/html/index.html`. The
first run builds the manual. Later runs reuse Sphinx's saved work and
link to the last full build's NED and C++ pages. The preview has its
own output directory, so you can keep serving `doc/_build/html`.

When only the contents of existing stylesheets or scripts in `doc/_static/`
change, run `make preview-assets` and hard-refresh the preview in your
browser. This copies those files into the existing preview without rebuilding
the HTML or changing its asset version strings. Use the normal preview build
for other edits.

Use `make docs` to see API changes and before publishing. The preview
updates in place and may keep old pages or navigation after a file
removal, heading change or failed build. Delete `doc/_build/preview`
to start a fresh preview.

## Where to make changes

* Edit the [installation](../README.md) and [integration](../INTEGRATION.md)
  pages at the repository root. The [contents](index.rst) link to the
  [user guide](src/users-guide/) and [developer guide](src/developers-guide/).
* Each [showcase](../showcases/) has a short configuration that includes
  a working [example](../examples/). Keep its question, figure and results
  in the adjacent `doc/` directory. Run the commands on the page with a
  fresh results directory before updating measurements.
* Edit API descriptions on the NED, MSG and C++ declarations. For the
  reference introductions, edit [the NED title page](../src/miot/miot-index.ned)
  and [the C++ main page](mainpage.dox). The build replaces the generated HTML.

## Capturing a page in Chromium

For a repeatable screenshot, run `doc/find-playwright` from the repository
root. It lists Python interpreters with a Playwright package in the local
documentation environment, `.venv` or a sibling project's documentation
environment. The search only checks these paths and runs none of the
interpreters. Choose a trusted installation, or install Playwright once
in the documentation environment you created above.

```bash
doc/_build/venv/bin/python -m pip install playwright
doc/_build/venv/bin/python -m playwright install --only-shell chromium
```

Set `browser_python` to the interpreter you chose. With the local server
running on port 8000, capture the CoAP chapter at phone width.

```bash
browser_python=doc/_build/venv/bin/python
"$browser_python" -m playwright screenshot --viewport-size 390,844 \
    http://localhost:8000/users-guide/ch-coap.html doc/_build/coap-mobile.png
```

## Adding a diagram

Give the reader a question to follow through the drawing. In the
[CoAP chapter](src/users-guide/ch-coap.rst), the opening illustration
shows an empty acknowledgement. The [exchange diagram](src/users-guide/figures/coap-identifiers.svg)
then lets the reader match the two message IDs and the token.

Keep each chapter’s opening landscape and its exact generation prompt
together in `figures/landscapes/` under the [user guide](src/users-guide/figures/landscapes/),
[developer guide](src/developers-guide/figures/landscapes/) or
[migration guide](src/migration-guide/figures/landscapes/). Use a 2:1 WebP
and matching filenames such as `coap.webp` and `coap.prompt.txt`. Prefix
developer images and prompts with `dev-` and migration pairs with
`migration-` so the image names stay distinct in Sphinx’s `_images/`.
Use the `chapter-scene` figure class and pair the scene with a short
question about the chapter.

Keep editable SVG diagrams beside the chapter in `figures/`. Reuse the
[device icons](../images/README.md) for sensors and actuators and
the [vector icons](src/icons/) for roles such as the broker and gateway.
Use a relative path from the diagram, for example
`<image href="../../icons/broker.svg" x="30" y="20" width="64" height="64"/>`
in a guide's `figures/` directory. The build embeds these images in
guide and showcase SVGs for offline viewing. For interactive diagrams
in a guide's HTML, use paths such as `../_static/icons/gateway.svg`.
For a detailed diagram, label each panel and explain the relationship
between panels in the caption. Include an alternative description with
the result a reader should take from the drawing.

## Earlier versions

The [migration notes](src/migration-guide/development/) and
[protocol evidence](project/evidence/) cover interfaces and measurements from the
original INET branches. The manual groups the migration notes by protocol.
The [integration notes](../INTEGRATION.md) list the source revisions
used to build the standalone library.
