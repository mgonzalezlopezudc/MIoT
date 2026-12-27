Start a superframe
~~~~~~~~~~~~~~~~~~

A superframe divides a coordinator's schedule into access periods.
Starting one is an asynchronous management operation: admission and its
terminal confirmation are separate. Implement :cpp:`submitStartSuperframe()` in the management provider
and :cpp:`handleStartSuperframeConfirm()` in its client. Use the paired
types in ``Ieee802154MacStartSuperframeRequest.h``. Expect one terminal
confirmation per admitted operation. A client that never requests this
service can flag a confirmation as unexpected.

Implement :cpp:`handleSuperframeCapEnd()` on the superframe client.
The provider prepares and converts clock targets and schedules
the end of the contention access period (CAP). Preparation starts
one physical readiness interval before the target. Measure the
transmission from the actual start event.
