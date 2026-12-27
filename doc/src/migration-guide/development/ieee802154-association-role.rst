Did the device join the PAN coordinator?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Association records the chosen parent; the parent need not be the PAN
coordinator, the coordinator responsible for the personal area network.
A device can join through an ordinary coordinator and still report
``macAssociatedPanCoord = false``. That flag describes the parent's
role. Read the association confirmation to find out whether the
device joined.

Set ``Ieee802154MacAssociateRequest::coordinatorIsPanCoordinator``
to false for that parent. The default true preserves the original
PAN coordinator declaration. The selected beacon can supply the role.
When tracking beacons, a matching acquired beacon establishes the
actual role. The device keeps that role locally.
Association commands carry no extra field.

Writing a PAN or coordinator address alone cannot establish association.
A successful public SET that changes a parent reference retires the
existing binding, tracker and linked outgoing schedule before confirming
the change.
