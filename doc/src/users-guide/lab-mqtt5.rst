Find a missing temperature spike
================================

:doc:`MQTT 5 <ch-mqtt5>` · :doc:`Lab setup </README>`

A container publishes a normal reading, a warm spike, and a recovery.
The monitor disconnects at 2 s and returns at 7 s. Before running, predict
which readings arrive after reconnection if (1) the session and messages
survive, (2) the spike expires but the session survives, or (3) the
session expires while the broker retains the latest reading. Which case
can you identify from the last payload alone?

Run the three cases
-------------------

Start at the repository root with a release build available. Each run
gets its own directory, printed for later inspection.

.. code-block:: bash

   source setenv
   mkdir -p "$MIOT_ROOT/out/book-mqtt5"
   cd examples/mqtt5
   for config in History FreshOnly LostSession; do
       run_dir=$(mktemp -d "$MIOT_ROOT/out/book-mqtt5/$config.XXXXXX")
       miot --release -u Cmdenv -f omnetpp.ini -c "$config" -r 0 \
           --result-dir="$run_dir" --cmdenv-express-mode=false \
           '--cmdenv-log-prefix=[%l] event=%e time=%t module=%M: ' > "$run_dir/run.log" 2>&1
       echo "$config: $run_dir"
       grep 'MQTT ' "$run_dir/run.log"
   done

The workload in :download:`omnetpp.ini </examples/mqtt5/omnetpp.ini>`
labels the publications with User Property ``seq``. Sequence 1 is 4.0 °C, 2 is
the 12.0 °C spike, and 3 is the 4.1 °C recovery. Workload offsets are
relative to the publisher's first accepted CONNACK, not time zero. The
payloads contain extra marker bytes. The spike has nine bytes and the
recovery four. The delivery log reports payload size, so those sizes
help identify them even without decoding properties.

.. list-table:: Expected run 0 observations after reconnection
   :header-rows: 1

   * - Configuration
     - Session Present / new subscription
     - Deliveries and RETAIN
   * - History
     - 1 / no
     - 2, 3 / both 0
   * - FreshOnly
     - 1 / no
     - 3 / 0
   * - LostSession
     - 0 / yes
     - 3 / 1

Search the log for ``MQTT delivered``, ``MQTT subscribe``, ``MQTT
expired`` and ``type = 2 (CONNACK)``. The latter packet trace includes
``sessionPresent``. Select the subscriber trace after 7 s, as initial
connection traces also appear. In FreshOnly the broker records
expiry of a nine-byte payload before the monitor returns. In LostSession
it records another subscription after reconnecting, followed by a
retained four-byte delivery. The earlier first delivery is common to all
three. Compare the table with your prediction. The last value alone
cannot distinguish FreshOnly from LostSession.

Calculate the expiry boundary
-----------------------------

Use the broker's timestamp for the nine-byte publication in the log.
In run 0 it arrives near 3.110 s. Add the configured three seconds and
compare 6.110 s with the reconnect around 7.006 s. The expiry comes
first. Repeat for the four-byte recovery, received near 5.110 s. Its
boundary is near 8.110 s, after reconnect. The broker's send log also
reports ``expirySeconds=1`` for that delivery, after rounding the
remaining interval down. The arithmetic explains why the two publications
are treated differently despite sharing a subscription.

Change the question
-------------------

Will a Topic Alias make all three PUBLISH packets smaller?
Run ``-c Aliases`` using the same command. Compare the broker's
``MQTT send`` entries for ``client=monitor type=3`` with History.
The counts cover MQTT bytes and exclude TCP/IP headers.

History sends 45, 51 and 46 bytes. Aliases sends 48, 54 and 23.
The broker spends three extra bytes binding the alias to the topic
on the first connection. Reconnecting clears the mapping, so the
second publication pays that cost again. Only the third can omit
the topic name. Aliases also limits the monitor to one outstanding
publication. The final message has to wait for an acknowledgement,
so any change in latency has more than one possible explanation.

The broker's state is in memory, and this is a selected MQTT 5 profile
without TLS or durable storage. The `MQTT 5 example README <https://github.com/mgonzalezlopezudc/MIoT/blob/main/examples/mqtt5/README.md>`__
lists other scenarios, including packet limits and shared workers. For a
larger operational setting see the :doc:`port showcase </showcases/applications/port/README>`.
