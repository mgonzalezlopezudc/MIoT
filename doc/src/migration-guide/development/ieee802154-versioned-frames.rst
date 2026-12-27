Distinguish a missing field from a zero
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Enhanced frame formats can omit fields that older formats carry. A missing
field is different from a present field whose value happens to be zero.
Zero and ``0xffff`` can both appear on the wire. Test whether a
field is present before interpreting its value. Use the frame
codec's :cpp:`sequenceNumber()`, :cpp:`destinationPanField()` and
:cpp:`sourcePanField()`. Update users of :cpp:`Ieee802154Frame` for
sequence suppression and the information element (IE) presence flag.

:cpp:`Ieee802154InformationElements::inspect()` locates the fixed
prefix, auxiliary fields, IEs, data and FCS in the stored payload
without owning another frame. Use the ordered element values for
inspection or encoding. Protected payloads and message integrity codes
stay opaque. A reserved security level has no operational support.

Use :cpp:`inspectNested()` and :cpp:`encodeNested()` for short and long
nested IEs within an MLME Payload IE. Stay inside its length. Preserve
the order, form and contents of unknown sub-IDs. Decoding an IE does
not activate the feature it describes.
