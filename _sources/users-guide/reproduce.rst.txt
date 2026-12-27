Reproduce an experiment
=======================

A result is useful when someone can connect it to the inputs and
observations that produced it. Start with the :doc:`setup and first run
</README>` and :doc:`reading a simulation result <ch-reading-results>`.
This appendix provides a short record-keeping pattern and an index to the
standalone examples.

Run and read one result
-----------------------

With a release build available, start at the repository root. This run
uses CoAP over DTLS to perform three Reads. It writes the output and log
to a fresh directory, then queries its scalar results.

.. code-block:: bash

   source setenv
   mkdir -p "$MIOT_ROOT/out/reproduce"
   run_dir=$(mktemp -d "$MIOT_ROOT/out/reproduce/coapdtls.XXXXXX")
   cd "$MIOT_ROOT/examples/coapdtls"
   miot --release -u Cmdenv -f omnetpp.ini -c PskBasic -r 0 \
       --result-dir="$run_dir" > "$run_dir/run.log" 2>&1
   opp_scavetool query -l -T s \
       -f 'name =~ "associationEstablished:count" OR name =~ "requestCompleted:count"' \
       "$run_dir"/*.sca
   echo "$run_dir"

Check that the simulation completed successfully in ``run.log`` before
interpreting the query. In the verified run, ``client.app[0].coap``
records three completed requests. ``client.app[0].dtls`` and
``server.app[0].dtls`` each record one association establishment. The
peers observe the same association, so adding those two counts would
count that conversation twice. The count alone does not measure its
setup time or demonstrate real encryption. The :doc:`DTLS lab <lab-dtls>`
explains the simulated security profile.

Keep the run identifiable
-------------------------

``-f`` selects an INI file, ``-c`` a named configuration and ``-r`` a
run number within its expanded configuration. In this example
``PskBasic`` requests three Reads and inherits ``seed-set = 0``. A run
number is not inherently a seed. An INI can use run numbers to select
parameter combinations or repetitions. Inspect the effective run
configuration and the recorded result attributes rather than assuming
the mapping. Choose a set of seeds suited to the question. A single
reproducible run is not evidence of variation across seeds.

Keep the command, working directory, selected configuration and run,
seed mapping, simulator and dependency versions, build mode, time limit,
input files and local changes alongside the raw log, scalar and vector
files. Record the repository revision and any uncommitted changes.
Revision alone cannot reproduce a modified checkout. Preserve workload
XML and included INI files as well as analysis scripts and their version.
Keep derived tables and plots separately, so a later reader can trace
them back to the untouched observations.

For a comparison, use fresh output directories and match topology,
traffic, duration, seed set and measurement definitions unless one of
those is the variable under study. Compare corresponding runs and report
all seeds, including missing or failed runs. Matching a seed makes the
setup repeatable. Changes in event order can still change which random
numbers each model component consumes, so it does not guarantee identical
random conditions throughout.

If a result differs, first check normal completion and the module, metric,
unit and observation interval. Then compare effective parameters,
inputs, seeds, versions and local changes. Follow the relevant events in
the log or vectors to find where the runs diverge. Do not silently replace
a baseline or discard a surprising run. Explain the difference, or
state what remains unresolved.

Find a standalone example
-------------------------

Choose the lab for the explanation and the repository link for the
latest standalone instructions. Each Markdown download preserves the
instructions from the checkout used to build this book. To follow
relative links in the file or run the commands, use the corresponding
example directory in that checkout.

.. list-table:: Examples and their companion labs
   :header-rows: 1
   :widths: 28 51 21

   * - Repository
     - Manual lab
     - Download
   * - `CoAP <https://github.com/mgonzalezlopezudc/MIoT/blob/main/examples/coap/README.md>`__
     - :doc:`lab-coap`
     - :download:`Markdown </examples/coap/README.md>`
   * - `DTLS <https://github.com/mgonzalezlopezudc/MIoT/blob/main/examples/dtls/README.md>`__
     - :doc:`lab-dtls`
     - :download:`Markdown </examples/dtls/README.md>`
   * - `CoAP over DTLS <https://github.com/mgonzalezlopezudc/MIoT/blob/main/examples/coapdtls/README.md>`__
     - :doc:`lab-dtls`
     - :download:`Markdown </examples/coapdtls/README.md>`
   * - `MQTT <https://github.com/mgonzalezlopezudc/MIoT/blob/main/examples/mqtt/README.md>`__
     - :doc:`lab-mqtt`
     - :download:`Markdown </examples/mqtt/README.md>`
   * - `MQTT 5 <https://github.com/mgonzalezlopezudc/MIoT/blob/main/examples/mqtt5/README.md>`__
     - :doc:`lab-mqtt5`
     - :download:`Markdown </examples/mqtt5/README.md>`
   * - `MQTT-SN <https://github.com/mgonzalezlopezudc/MIoT/blob/main/examples/mqttsn/README.md>`__
     - :doc:`lab-mqtt-sn`
     - :download:`Markdown </examples/mqttsn/README.md>`
   * - `LwM2M <https://github.com/mgonzalezlopezudc/MIoT/blob/main/examples/lwm2m/README.md>`__
     - :doc:`lab-lwm2m`
     - :download:`Markdown </examples/lwm2m/README.md>`
   * - `IEEE 802.15.4 <https://github.com/mgonzalezlopezudc/MIoT/blob/main/examples/wireless/ieee802154managed/README.md>`__
     - :doc:`lab-ieee802154`
     - :download:`Markdown </examples/wireless/ieee802154managed/README.md>`
   * - `6LoWPAN <https://github.com/mgonzalezlopezudc/MIoT/blob/main/examples/lowpan/README.md>`__
     - :doc:`lab-6lowpan`
     - :download:`Markdown </examples/lowpan/README.md>`
   * - `RPL <https://github.com/mgonzalezlopezudc/MIoT/blob/main/examples/rpl/README.md>`__
     - :doc:`lab-rpl`
     - :download:`Markdown </examples/rpl/README.md>`
   * - `TSCH <https://github.com/mgonzalezlopezudc/MIoT/blob/main/examples/wireless/tsch/README.md>`__
     - :doc:`lab-tsch`
     - :download:`Markdown </examples/wireless/tsch/README.md>`
   * - `6TiSCH <https://github.com/mgonzalezlopezudc/MIoT/blob/main/examples/sixtisch/README.md>`__
     - :doc:`lab-sixtisch`
     - :download:`Markdown </examples/sixtisch/README.md>`
   * - `6TiSCH join <https://github.com/mgonzalezlopezudc/MIoT/blob/main/examples/sixtisch/join.md>`__
     - :doc:`lab-sixtisch`
     - :download:`Markdown </examples/sixtisch/join.md>`
   * - `6TiSCH scheduling comparison <https://github.com/mgonzalezlopezudc/MIoT/blob/main/examples/sixtisch/comparison.md>`__
     - :doc:`lab-sixtisch`
     - :download:`Markdown </examples/sixtisch/comparison.md>`
   * - `Radio energy <https://github.com/mgonzalezlopezudc/MIoT/blob/main/examples/energy/README.md>`__
     - :doc:`lab-energy`
     - :download:`Markdown </examples/energy/README.md>`
   * - `Thread <https://github.com/mgonzalezlopezudc/MIoT/blob/main/examples/thread/README.md>`__
     - :doc:`lab-thread`
     - :download:`Markdown </examples/thread/README.md>`
   * - `BLE <https://github.com/mgonzalezlopezudc/MIoT/blob/main/examples/ble/README.md>`__
     - :doc:`lab-ble`
     - :download:`Markdown </examples/ble/README.md>`
   * - `LoRaWAN <https://github.com/mgonzalezlopezudc/MIoT/blob/main/examples/lorawan/README.md>`__
     - :doc:`lab-lorawan`
     - :download:`Markdown </examples/lorawan/README.md>`
   * - `SCHC <https://github.com/mgonzalezlopezudc/MIoT/blob/main/examples/schc/README.md>`__
     - :doc:`lab-schc`
     - :download:`Markdown </examples/schc/README.md>`
