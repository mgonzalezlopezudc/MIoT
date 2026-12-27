Trace a LoRaWAN reply
=====================

:doc:`LoRaWAN <ch-lorawan>` · :doc:`Lab setup </README>`

A sensor sends once and two gateways hear it. Predict how many gateway
reports and application readings appear. The server has a reply ready.
Will it arrive in RX1, RX2, or neither when the return path takes 10 ms,
1.2 s, and 2.2 s? Write down one prediction for each delay before running.

Run the three cases
-------------------

With MIoT built and active, start at the repository root. The temporary
directory keeps these results separate from other runs.

.. code-block:: bash

   source setenv
   results=$(mktemp -d "$MIOT_ROOT/out/lorawan-lab-XXXXXXXX")
   cd examples/lorawan
   for cfg in FirstWindow SecondWindow TooLate; do
       mkdir "$results/$cfg"
       miot --release -u Cmdenv -f omnetpp.ini -c "$cfg" -r 0 \
           --result-dir="$results/$cfg" > "$results/$cfg/log" 2>&1 || break
   done
   echo "$results"

Open each ``log`` and find ``LoRa TX``, ``Report``, ``Reserved`` and
``Delivery``. The first uplink ends at 1.061696 s. Both gateways report
it and the application gets one reading. The server collects reports for
20 ms and decides in 5 ms, after a 10 ms report path. A gateway needs
10 ms to prepare. Subtracting these 45 ms from the 1 s and 2 s delays
leaves return-path budgets of 955 ms and 1955 ms. Thus the cases use RX1,
RX2 and neither, respectively. ``TooLate`` leaves the reply queued for a
later uplink. This run has no later reading to trigger it.

Compare the scalar files too. Find ``reports`` and ``uniqueReadings`` at
the network server, ``receiverOn`` at the device MAC and ``airtime`` at
the radios. RX2 uses DR0 while RX1 uses DR5, so a successful RX2 reply
occupies the radio longer. Receiver-on time is not a battery-life estimate.

Try the boundary
----------------

Before running, predict whether a return delay exactly at 955 ms fits
RX1 and what happens one picosecond later. Repeat the loop with
``AtFirst PastFirst AtSecond PastSecond``. Equality fits. One tick after
the first deadline moves the reply to RX2, and one tick after the second
leaves it queued. Check ``Reserved`` in the logs rather than inferring the
outcome from the delay alone. The examples use picosecond resolution.

What if the acknowledgement is lost?
-------------------------------------

Confirmed uplinks ask the server to acknowledge receipt. The device
cannot tell whether its uplink or the returning acknowledgement was lost.
Predict how many device attempts, gateway reports and application readings
appear if the first acknowledgement fades but the uplink was heard.

From ``examples/lorawan``, run two more configurations into the same
result directory. ``Confirmed`` provides the control and ``Retry`` fades
the first downlink at gateway A.

.. code-block:: bash

   for cfg in Confirmed Retry; do
       mkdir "$results/$cfg"
       miot --release -u Cmdenv -f omnetpp.ini -c "$cfg" -r 0 \
           --result-dir="$results/$cfg" > "$results/$cfg/log" 2>&1 || break
   done

Find ``LoRa TX`` and ``Report`` in both logs. The ``-160`` dBm downlink in
``Retry`` is the injected fade. The device then transmits the same uplink
again. In the scalar files compare the device MAC's ``attempts`` with the
server's ``reports`` and ``uniqueReadings``. The control records 1, 2 and
1. With the faded acknowledgement it records 2, 4 and 1. Each attempt
reaches both gateways, while the server does not deliver the retransmission
as a new reading. The attempt count also distinguishes the device's radio
transmissions from the downlinks in the log.

In this particular seed and configuration the device's uplink airtime
grows from 61.696 ms to 123.392 ms. That is a cost of recovering from this
lost acknowledgement, not a prediction of loss probability or lifetime in
a deployment.

The model uses fixed locations, simplified propagation, simulation
integrity markers and an idealized gateway backhaul. The deadlines and
rate choices are scenario settings. See the
`example guide <https://github.com/mgonzalezlopezudc/MIoT/tree/main/examples/lorawan>`__
for the exact assumptions and more experiments, or explore the
:doc:`field studies </showcases/lorawan/doc/index>`.
