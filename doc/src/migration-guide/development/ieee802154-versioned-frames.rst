Distinguish a missing field from a zero
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Update users of :cpp:`Ieee802154Frame` for sequence suppression and
the information element (IE) presence flag. Use the frame codec's
:cpp:`sequenceNumber()`, :cpp:`destinationPanField()` and
:cpp:`sourcePanField()`. A value of zero or ``0xffff`` can be present
on the wire. Test presence separately.

:cpp:`Ieee802154InformationElements::inspect()` locates the fixed
prefix, auxiliary fields, IEs, data and FCS in the stored payload
without owning another frame. Use the ordered element values for
inspection or encoding. Protected payloads and message integrity codes
stay opaque. A reserved security level has no operational support.

Use :cpp:`inspectNested()` and :cpp:`encodeNested()` for short and long
nested IEs within an MLME Payload IE. Stay inside its length. Preserve
the order, form and contents of unknown sub-IDs. Decoding an IE does
not activate the feature it describes.
