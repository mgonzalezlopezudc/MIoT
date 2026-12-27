Match a scheduled frame to its reception
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

A reception can begin while more than one scheduled grant is a candidate.
Keep the candidates until the received frame supplies enough identity
to check the correct grant. Update
:cpp:`IIeee802154SuperframeProvider::recordReceptionStart()`
to copy the optional CAP window and bounded CFP candidates. Save
the original activity end and guarded ACK end with the PHY
transmission ID. Return them with the matching reception anchor
and clear them when that anchor retires.

If several grants overlap during readiness, keep all candidates.
At delivery the MAC checks the PAN, device identities, direction
and binding again against the current schedule. The original end
limits DATA activity. The guarded end limits ACK completion. If
the identity is missing, the MAC can't borrow another reception's
reservation.

Check for the optional simplified enhanced superframe and GTS values
in :cpp:`Ieee802154PanDescriptor`. Only use the legacy body when
``contentAvailable`` is true.
