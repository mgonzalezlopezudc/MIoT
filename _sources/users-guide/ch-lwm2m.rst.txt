Manage a device with LwM2M
==========================

.. figure:: figures/landscapes/lwm2m.webp
   :figclass: chapter-scene
   :alt: A technician checks a battery reading on a tablet beside a dockside sensor.
   :align: center
   :width: 100%

   **On the quay.** The technician can check the battery here. How
   could the port office learn when it needs replacing?

A port operator may need more than a temperature reading. A device must
identify itself, report battery state and accept maintenance commands.
**Lightweight Machine to Machine (LwM2M)** defines a device management
model and exchanges for these tasks. In the CoAP binding, an LwM2M
client runs on the device and a management server sends operations to it.
This role naming can seem backwards. The device first contacts the server,
but the server later acts as CoAP client for a Read.

What does the server address?
-----------------------------

LwM2M organizes information into **objects**, their **instances**, and
**resources** within an instance. A path identifies each level. For
example, ``/3/0/0`` is the Manufacturer resource (0) of Device object
instance 0 (object 3). A Read can return its value. Other resources allow
operations such as Write or Execute. The resource definition determines
which operations make sense, and access control can restrict the server.

.. figure:: figures/lwm2m-management.svg
   :alt: A device registers with a management server, which reads object 3, instance 0, resource 0 and receives the manufacturer value.
   :align: center
   :width: 100%

   Registration gives the server a reachable device and an inventory.
   A later Read addresses a particular resource on that device.

The device registers an endpoint and supported objects. The server
returns a registration location and keeps the registration for a stated
lifetime. An Update refreshes it. If that lifetime expires, a stale
Update can fail and the device needs to register again. Registration is
not a guarantee that the device is continuously reachable.

Read once or observe changes?
-----------------------------

A Read answers one question at one time. To follow a battery level, the
server can instead establish an Observe relation for ``/3/0/9``. The
device returns an initial value and later sends notifications according
to the observation attributes. A minimum period can limit reporting
frequency. A maximum period can request a periodic report even if the
value does not change. A threshold can make a change relevant, but it does
not override the minimum period in the example.

For instance, in the ``Reporting`` configuration the level begins at
95 and falls to 80 three seconds after the registration response.
The threshold is 90 and the minimum period
is 10 s. The change crosses the threshold, yet the device waits until
10 s after Observe to send 80. The configured 60 s maximum period then
produces another report at 70 s. These times describe this model and
configuration, not universal sampling guarantees. Cancelling Observe
ends that relation. A registration Update alone need not cancel it.

When a device sleeps
--------------------

In **Queue Mode**, the server defers
management work while the device is unavailable and sends it when
contact resumes. For example, a Read due at 120 s can wait until an
Update at 180 s. If registration expires first, queued work associated
with that registration may be discarded. A new registration is not the
same as completion of the old Read. Queue capacity and the application's
own deadline also matter. The model's sleep behavior does not measure
radio energy.

LwM2M also supports observation of changing resources, configuration,
firmware update and bootstrap provisioning. These procedures build on
the resource model, but a successful Read alone does not demonstrate a
successful firmware update or secure provisioning. DTLS can protect the
CoAP transport. The simulated security profile is not real cryptography.
The `OMA LwM2M 1.2.2 Core specification <https://www.openmobilealliance.org/release/LightweightM2M/V1_2_2-20240613-A/HTML-Version/OMA-TS-LightweightM2M_Core-V1_2_2-20240613-A.html>`__
defines the management model. See :doc:`lab-lwm2m` for the sleeping-device
experiment and :doc:`ch-coap` for the underlying request and response.
Continue to :doc:`ch-ieee802154` to examine a low-power link.
