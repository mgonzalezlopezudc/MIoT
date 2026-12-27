Which PAN did a beacon announce?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

A beacon describes a coordinator and can carry information about its
network. A legacy beacon supplies both a PAN identifier and a sequence
number. An enhanced beacon can omit either. Check that
``coordinatorPanId`` and ``sequenceNumber`` are present in
:cpp:`Ieee802154PanDescriptor` before using them.
Read ``sourcePanId`` for the actual
wire field. A valid context, such as a carried destination PAN, can
supply an effective coordinator PAN while the source field stays
absent. Check the optional ``destinationPanId`` of a beacon request
indication in the same way.

In an active enhanced scan the request includes the local extended
address. When replying manually, copy the requester address from
the indication to the destination. A one-shot discovery beacon and
a periodic schedule are separate operations.

Read copied enhanced Header and Payload IEs separately. Legacy
``contentAvailable`` remains false. The MAC information base (PIB)
supplies the enhanced beacon sequence number and IE configuration.
Update visitors for :cpp:`Ieee802154MacPibValue` to handle both
typed IE vectors. These alternatives belong only to the MAC.
