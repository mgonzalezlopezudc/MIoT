Was an empty acknowledgement received?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Inspect the optional enhanced ACK content in
:cpp:`Ieee802154MacDataConfirm`. Absence means the MAC accepted no
enhanced ACK. A present value with empty lists and payload still
represents an ACK.

Configure the receiver with :par:`enhancedAckHeaderIes`,
:par:`enhancedAckPayloadIes` and :par:`enhancedAckPayload`.
These typed module parameters default to empty and are separate from
the standard information base. Supply three bytes per vendor ID.
Keep the encoded body within 104 bytes so the largest supported MAC
header and FCS fit the 127-byte frame.
