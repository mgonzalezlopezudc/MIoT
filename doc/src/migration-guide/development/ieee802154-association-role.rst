Did the device join the PAN coordinator?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Read the association confirmation to find out whether the device
joined. A device can associate through an ordinary coordinator and
still report ``macAssociatedPanCoord = false``.

Set ``Ieee802154MacAssociateRequest::coordinatorIsPanCoordinator``
to false for that parent. The default true preserves the original
PAN coordinator declaration. The selected beacon can supply the role.
When tracking beacons, a matching acquired beacon establishes the
actual role. This is local context. Association commands carry no
extra field.

Writing a PAN or coordinator address alone cannot establish association.
A successful public SET that changes a parent reference retires the
existing binding, tracker and linked outgoing schedule before confirming
the change.
