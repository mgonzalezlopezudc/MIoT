Match a scheduled frame to its reception
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Update :cpp:`IIeee802154SuperframeProvider::recordReceptionStart()`
to copy the optional CAP window and bounded CFP candidates. Save
the original activity end and guarded ACK end with the PHY
transmission ID. Return them with the matching reception anchor
and clear them when that anchor retires.

If several grants overlap during readiness, keep all candidates.
At delivery the MAC rechecks the PAN, device identities, direction
and current binding. The original end bounds DATA activity. The
guarded end bounds ACK completion. A missing identity cannot use
another reception's reservation. The live schedule remains authoritative.

Check for the optional simplified enhanced superframe and GTS values
in :cpp:`Ieee802154PanDescriptor`. Only use the legacy body when
``contentAvailable`` is true.
