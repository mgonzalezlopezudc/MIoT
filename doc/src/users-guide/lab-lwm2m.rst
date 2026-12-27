Manage a sleeping device
========================

:doc:`LwM2M <ch-lwm2m>` · :doc:`Lab setup </README>`

A server plans two Reads of Manufacturer, ``/3/0/0``. The second is due
120 seconds after registration. Before running, predict what happens if
the device wakes after 180 seconds, and if it instead wakes after the
300-second registration has expired. Does a later registration prove
the queued Read completed?

Run and follow the operation
----------------------------

With a release build available, start at the repository root.

.. code-block:: bash

   source setenv
   mkdir -p "$MIOT_ROOT/out/book-lwm2m"
   cd examples/lwm2m
   for config in TimelyWake Expired; do
       run_dir=$(mktemp -d "$MIOT_ROOT/out/book-lwm2m/$config.XXXXXX")
       miot --release -u Cmdenv -f omnetpp.ini -c "$config" -r 0 \
           --result-dir="$run_dir" --cmdenv-express-mode=false \
           '--cmdenv-log-prefix=[%l] event=%e time=%t module=%M: ' > "$run_dir/run.log" 2>&1
       echo "$config: $run_dir"
       grep 'LwM2M ' "$run_dir/run.log"
   done

Trace ``Register``, ``enqueue``, ``downlink``, ``response`` and
``retire`` using registration location and operation number together.
The server accepts the first registration around simulation time 1 s,
so the second command is due around 121 s. The command's ``after`` is
relative to registration acceptance. The wake timer starts when the
client receives Created. These clocks have slightly different origins.

.. list-table:: Expected wired run 0
   :header-rows: 1

   * - Configuration
     - Observation for operation 2
   * - TimelyWake
     - Queued at 121.001 s and sent after the Update at 181.003 s with
       ``wait=60.002`` s. Response code 69 and value ``MIoT`` follow.
   * - Expired
     - Queued at 121.001 s. Registration ``/rd/a1`` retires at 301.001 s
       with one queued operation. No downlink for operation 2 follows.
       The late Update gets code 132 and a new Register creates ``/rd/a2``.

Wire code 69 is CoAP 2.05 Content. Code 132 is 4.04 Not Found. In the timely
case, the response duration is about 2 ms *after transmission*, separate
from the 60 s queue wait. The late registration does not complete the
retired operation. In this experiment the device becomes unavailable
93 s after its last transmission. The model infers availability from
traffic and suppresses application delivery during sleep.

Try a bounded queue
-------------------

Predict what happens to a third Read due at 121 s when the server holds
only one queued command. Repeat with ``-c QueueFull`` and compare the
enqueue and downlink records. Then search the resulting ``.sca`` file for
``commandsDiscarded``. Its value is 1. The log shows operation 3 becoming
due but no downlink for it. The queue admits the first waiting Read and
discards the new arrival. Queue capacity is a local model choice,
not a universal LwM2M guarantee.

Observe a changing battery
---------------------------

The battery level falls three seconds after the client receives
Created, around 4.002 s on the simulation clock. Predict whether the
device can report that change immediately with a 10 s minimum period. Repeat the command with
``-c Reporting`` and search for ``LwM2M Notify``. Run 0 sends 80 at
about 11.006 s simulation time and repeats 80 at 71.006 s. These are 10
and 70 seconds after Observe. The extra second comes from the initial
registration and setup. The first wait enforces the minimum period, and
the 60-second gap demonstrates the configured maximum period. Compare
``sent`` and ``accepted`` timestamps to distinguish device transmission
from server arrival. A later change produces 96 at 81.006 s.

The `LwM2M example README <https://github.com/mgonzalezlopezudc/MIoT/blob/main/examples/lwm2m/README.md>`__ describes
additional reporting, firmware and loss experiments. The wired model does
not calculate radio power or energy. :download:`lowpan.ini </examples/lwm2m/lowpan.ini>`
provides a separate wireless scenario. See the
:doc:`port showcase </showcases/applications/port/README>` for the wider setting.
