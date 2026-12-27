Was an empty acknowledgement received?
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

An enhanced acknowledgement (ACK) can carry information elements (IEs),
but it need not contain any. An enhanced ACK can arrive with empty lists
and an empty payload.
Check whether the optional content in :cpp:`Ieee802154MacDataConfirm`
is present. Only an absent value means the MAC accepted no enhanced ACK.

Configure the receiver with :par:`enhancedAckHeaderIes`,
:par:`enhancedAckPayloadIes` and :par:`enhancedAckPayload`.
These typed module parameters default to empty and are separate from
the standard information base. Supply three bytes per vendor ID.
Keep the encoded body within 104 bytes so the largest supported MAC
header and FCS fit the 127-byte frame.
