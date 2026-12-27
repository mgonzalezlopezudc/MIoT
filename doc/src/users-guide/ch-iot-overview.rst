The reading that nobody saw
===========================

.. figure:: figures/landscapes/iot-overview.webp
   :figclass: chapter-scene
   :alt: A gardener checks the temperature record beside a greenhouse vent.
   :width: 100%

   **The greenhouse.** A vent needs a timely warning. A gardener
   checking the crop later needs a record of what happened.

Put yourself in charge of the vent. You have a temperature probe,
a motor and a small computer that can switch the motor on. You can
write the control rule in one line. Open at 28 °C or above, close at
25 °C or below, and otherwise leave the vent alone. The gap prevents
a small fluctuation near one threshold from reversing the motor.

Now put the probe at the far end of the greenhouse. Which end should
start the conversation? How often should the two ends talk? If they
lose contact, what should each remember?

These are design questions for the **Internet of Things (IoT)**.
A **sensor** turns a physical quantity into data. An **actuator**,
such as the motor, changes the physical world. A **controller** uses
the data to decide what to do. The three roles can share one enclosure
or be distributed among devices. Even a system that operates entirely
on a local network can use the protocols in this book.

Three clocks in one greenhouse
------------------------------

Start with the record on the :doc:`opening page </index>`. At 5 s the
controller asks for the temperature and learns that it is 24 °C.
At 9 s it asks again and gets 23 °C. This repeated asking is called
**polling**. Suppose you could make both network round trips take
zero time. Would the vent open?

The probe reported 30 °C at 6.1 s and replaced it with 23 °C at 8.2 s.
The entire 2.1 s interval fell between polls. Faster delivery of those
two replies would still leave the vent shut. Three different clocks
govern this decision.

* **Sampling.** When does the probe measure the air? A spike between
  samples leaves no trace in the measurements.
* **Reporting.** Which measurements travel to the controller, and when?
  A probe can see a spike even when the controller misses it.
* **Actuation.** After a report arrives, how long does the controller
  have to decide and the motor to move?

The :doc:`vent experiment </showcases/applications/greenhouse/README>`
supplies the probe readings and simulates the network. The replay applies
the control rule at the time of delivery. The temperature follows the
same script whichever way the vent moves. Predicting how fast the room
would cool would require a thermal model.

What should the probe remember?
-------------------------------

Before increasing the polling rate, ask the gardener a more precise
question. Does she want today's maximum, the time the first hot spell
began, or the complete temperature history?

For the maximum, the probe could keep a single running value and the
time it occurred. After a network outage the gardener could retrieve
both. That tiny record loses the duration of the hot spell and every
lower peak. For the history, the probe could keep a log instead.
At one four-byte value every ten seconds, a day brings 8,640 samples,
or 34,560 bytes before timestamps and bookkeeping. A finite buffer
needs a policy for the day it fills.

A device with little memory, limited energy or modest processing capacity
is called **constrained**. Consider a battery-powered probe that switches
its receiver on for 10 ms in each second. Its receive **duty cycle** is
1%. A request that arrives during the remaining 990 ms goes unheard.
Even a probe with enough memory to answer every question needs a way
to agree with its peers on when to listen.

Two ways to ask for a temperature
---------------------------------

The vent needs to hear about a hot spell **while it is happening**.
Let's give the network two different jobs.

.. figure:: figures/telemetry-paths.svg
   :alt: A controller requests a resource from a sensor. In a second arrangement a sensor publishes to a broker which forwards the reading.
   :width: 100%

   Follow the first arrow in each panel. In A the controller starts
   the read. In B the sensor initiates each publication. The reading
   travels from sensor to consumer in both cases.

In A, the probe offers a named **resource**, such as
``/sensors/temp``. The controller acts as a client. It sends a GET
request to the probe, which acts as a server and returns a representation
of the resource, perhaps the text ``21C``. The **Constrained Application
Protocol (CoAP)** supports this exchange. With its **Observe** option,
the client can also ask to hear about later changes. The server then
remembers which clients are interested.

In B, the sensor **publishes** each reading under a name called a
**topic**, perhaps ``sensor/temperature``. An intermediary called a
**broker** receives the publication. A display and a recorder have
each given the broker a **subscription** describing which topics
they want. The broker matches the name and forwards a copy to each.
This is the arrangement used by **MQTT**.

.. figure:: /miot-telemetry.svg
   :alt: A gateway takes readings from a radio sensor to a broker serving both a recorder and a display.
   :width: 100%

   A gateway can translate between the sensor's protocol and the broker's
   protocol. The sensor knows one destination even when a new recorder
   joins the network.

Both arrangements can deliver updates. The difference becomes apparent
when we add a hundred probes. With direct observation the controller
needs to register its interest at each server. With a broker, a single
subscription can cover a whole family of topics. The broker now holds
state that matters to all those deliveries. After an outage, ask where
a copy of each outstanding reading survived.

Was it fresh? Was it complete?
------------------------------

Suppose the controller asks at 12:11:00 and receives a reply 8 ms
later. The probe took the measurement at 12:10:00. On a common clock,
the **request latency** is 8 ms and the **age of the reading** at
delivery is 60.008 s. A timestamp added when the server sends the reply
would conceal almost all that age.

Now give successive samples sequence numbers. A recorder gets 10, 10
and 12. It has three deliveries, two distinct samples and a gap where
11 should be. A late arrival could still fill that gap. Specify the
deadline before declaring 11 missing. Comparing temperature values
alone would fail here because two samples can have the same value.

.. _reading-on-the-radio:

What does it cost to send four bytes?
-------------------------------------

Follow a single publication through the layers. In the
:doc:`first simulation </README>` the reading is the text ``23.5``.
The decimal point occupies a byte just like each digit. The sensor
uses **MQTT for Sensor Networks (MQTT-SN)**, a relative of MQTT that
can travel in UDP datagrams. A gateway already knows which number
stands for the topic name.

.. figure:: figures/reading-on-the-radio.svg
   :alt: The four bytes become 11 with MQTT-SN, 19 with UDP, 59 with IPv6, 20 after compression and 43 in the link frame.
   :width: 100%

   Read down the rows. Each row describes the same publication on
   node 0 in AssociatedGateway, run 1. Adding the rows would count the
   same four bytes six times.

#. **Identify the publication.** Seven bytes of control information
   include the topic number and a message identifier. The resulting
   message occupies 11 bytes.
#. **Reach the gateway.** UDP adds eight bytes, including destination
   port 1884. IPv6 adds 40, including the address of the destination
   node. That brings us to 59 bytes.
#. **Use what the receiver already knows.** The adaptation layer
   called **6LoWPAN** represents those 48 header bytes in nine bytes
   on this link. The message itself still takes 11. The receiver can
   reconstruct the omitted fields from information such as the radio
   addresses.
#. **Transmit one frame.** The IEEE 802.15.4 medium access control
   (MAC) layer adds a 21-byte header and a two-byte frame check
   sequence. All 43 bytes fit in one frame.

Would ten readings occupy 430 bytes on the air? That multiplication
accounts for ten such data frames. The physical layer adds its own
preamble and header. Registering a topic, acknowledging frames and
retrying losses all take time too. A change of addresses can even
change how small the compressed header is. We'll
:ref:`check this frame in a trace <publication-trace>` after learning
how the peers cooperate.

Suppose every frame reaches its destination. Would that be enough to
keep the vent working through a whole season? In :doc:`ch-constraints`
we'll put numbers on the time, reliability and energy the job requires.
