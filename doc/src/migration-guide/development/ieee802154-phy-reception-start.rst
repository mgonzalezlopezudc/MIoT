Capture the clock at the first symbol
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

Add this callback to each :cpp:`IIeee802154PhyServiceClient`.
Clients that do not use the information can supply an empty body.

.. code-block:: c++

   void handleReceiveStarted(const Ieee802154PhyReceiveStart& start) override;

With :par:`enableSuperframe`, the PHY provider calls it at the first
arrival symbol. Sample the local clock then. The record is borrowed
during the call. Copy the transmission ID and any values needed later.
Report the same ID at reception completion so the client can retrieve
the original sample without reconstructing a past clock reading.
