Capture the clock at the first symbol
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

A completed reception arrives too late to sample the clock at its first
symbol. To timestamp that symbol, sample the clock as soon as reception
starts. Add this callback to each :cpp:`IIeee802154PhyServiceClient`.
Clients that don't need the timestamp can supply an empty body.

.. code-block:: c++

   void handleReceiveStarted(const Ieee802154PhyReceiveStart& start) override;

With :par:`enableSuperframe`, the PHY provider calls it at the first
arrival symbol. The record is borrowed
during the call. Copy the transmission ID and any values needed later.
Report the same ID at reception completion so the client can retrieve
the original sample without reconstructing a past clock reading.
