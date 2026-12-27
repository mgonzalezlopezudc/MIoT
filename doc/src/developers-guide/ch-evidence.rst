Can we trust the simulator?
===========================

.. figure:: figures/landscapes/dev-evidence.webp
   :figclass: chapter-scene
   :alt: An engineer compares two traces that diverge at the peak during a greenhouse field trial.
   :align: center
   :width: 100%

   **In the field.** The simulation and the site measurements disagree
   at the peak. Which observations would help explain the gap?

A greenhouse designer wants to use a passing radio test as evidence
that the vent will open in time. What would you ask to see before
agreeing? Start with the exact sentence the designer hopes to defend.
Three quite different questions can hide in that sentence.

* **Verification.** Does the implementation do what its model says?
  For example, does a frame occupy the radio for the calculated time?
* **Validation.** Is that model an adequate description of this
  greenhouse? Do measured losses at the site resemble the simulated
  losses under comparable conditions?
* **Conformance.** For a specific protocol edition and set of options,
  does the observed exchange satisfy the applicable requirement?

A correct calculation can be a poor prediction about an actual device.
A simulation can also reproduce one measured delay while using a
different exchange to achieve it. Let's take apart some evidence.

Which packet would settle the question?
---------------------------------------

A sensor gateway accepts an MQTT-SN connection over IPv6. You see the
connection acknowledgement, CONNACK, in a capture. You also see the
correct binary payload at the application. Can you conclude that the
PUBLISH carrying those bytes crossed the IPv6 link?

.. figure:: figures/publish-evidence.svg
   :alt: A connection acknowledgement and an application delivery leave a gap between them. Inspecting the intervening PUBLISH reveals its addresses and payload.
   :width: 100%

   The two outer observations can both be true even if a different
   path carried the data. Look inside the middle packet to connect
   the address claim and the payload claim.

To support that conclusion, inspect the IP addresses of the PUBLISH
itself and identify the payload in that packet. The two MQTT-SN cases
in `review 44 <https://github.com/mgonzalezlopezudc/MIoT/blob/main/tests/reports/black-box/44/README.md>`__
illustrate why that extra observation matters. A packet capture still
leaves the application outcome open, so keep the delivery observation
too. An intermediary might receive the packet and discard it.

Try the same reasoning on a DTLS reconnect. You see a full handshake
after a server restart. Did the server refuse to resume the old session?
Before assigning the decision to the server, find out whether the client
offered the old ticket at all. In
`review 43 <https://github.com/mgonzalezlopezudc/MIoT/blob/main/tests/reports/black-box/43/README.md>`__
one expiry case omitted the expired session identifier at the client.
The server never had to decide. Even if you see an offer and a full
handshake, the reason for declining may still be unknown.

Would the check notice a defect?
--------------------------------

Two queued requests are admitted by the end of a run. One was due when
a timer expired and the other one simulation tick later. A tick is the
smallest time step the configured simulation clock can represent.
Imagine delaying the first admission by one tick. The observed total is
still two. Which observation would distinguish these histories?

.. list-table:: Two possible histories, both with two admissions
   :header-rows: 1

   * - History
     - At expiry
     - One tick later
     - Total
   * - Expected
     - 1
     - 1
     - 2
   * - Delayed
     - 0
     - 2
     - 2

The `6LoWPAN tag exhaustion case in review 42 <https://github.com/mgonzalezlopezudc/MIoT/blob/main/tests/reports/black-box/42/README.md>`__
checks each instant. Its downstream queue discards the fragments.
It can tell us when the sender admitted work. It cannot tell us when
a destination reassembled a datagram.

One way to evaluate a check is to introduce a controlled fault into an
isolated copy and see whether the expected diagnostic appears. This is
called **mutation testing**. In
`review 38 <https://github.com/mgonzalezlopezudc/MIoT/blob/main/tests/reports/black-box/38/README.md>`__,
the four original fixtures passed, and the checks detected seven
individual changes in release builds. One disabled an immediate radio
acknowledgement. The receiver's check failed first, ahead of the
anticipated sender failure. A failing run is most useful when we know
which observation changed and why.

Where does the physical model stop?
-----------------------------------

Return to :doc:`/users-guide/ch-ieee802154`. At 250 kbit/s a byte takes
32 µs. A 20-byte frame plus six physical-layer bytes should occupy
**832 µs**. Compare this with the duration of a transmission. You have
a useful check on the model's clock and byte accounting.

Now suppose the model predicts a bit error probability of 0.001 and
treats errors as independent. The chance of at least one error in 160
data bits is 1 − 0.999 raised to the power 160, about **14.8%**.
That expression covers only the data bits in the example. Which bits
the receiver models, whether it can detect the signal and whether
errors occur in bursts all affect the result.

The `physical-layer comparison <https://github.com/mgonzalezlopezudc/MIoT/blob/main/doc/project/evidence/model/ieee802154/external-validation.md>`__
compares calculations with published targets from another simulator.
It documents a constant signal-to-noise-and-interference ratio, ideal
symbol timing and the modeled bits. Agreement checks the calculation
under those assumptions. For the greenhouse, measure reception at the
intended antenna locations over the relevant operating conditions.
Keep packet lengths, offered traffic and receiver settings comparable.
Reserve some observations for checking the prediction after choosing
the model parameters.

Read a qualification report
---------------------------

In `qualification 36 <https://github.com/mgonzalezlopezudc/MIoT/blob/main/tests/reports/black-box/36/README.md>`__,
all 793 native fixtures passed in both builds. Independent reviewers
challenged 165 of the 1,319 descriptions of what those fixtures
established. How can both statements be true?

A **fixture** supplies a particular setup, stimulus and observations.
A **claim** says what those observations establish. One fixture can
support several claims, and one claim can contribute evidence to
several protocol decisions. A passing count can coexist with a weak
claim about timing, as the two histories above illustrate. The report
refers to revision ``3c65689``. The
`follow-up reports <https://github.com/mgonzalezlopezudc/MIoT/blob/main/tests/reports/README.md>`__
record later corrections and their reruns. Check
`current test status <https://github.com/mgonzalezlopezudc/MIoT/blob/main/tests/STATUS.md>`__
before applying an old finding to a newer checkout.

Choose one result you used in the :doc:`greenhouse design
</users-guide/ch-design>`. Write down the configuration, stimulus,
observation point, time interval and one alternative explanation.
Then use the :doc:`conformance` dashboard to look for evidence about
the underlying protocol decision. If the experiment tests a design
choice, such as a 250 ms deadline, state who chose it. A protocol need
never specify the gardener's deadline.
