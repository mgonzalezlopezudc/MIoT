Updating a DTLS application
===========================

A source queues a 775-byte sample. The client moves to a new path and
the application limit falls to 770 bytes. The sample can fail while
the association stays open. Which part of the application should
handle the failure?

.. figure:: /developers-guide/figures/dev-dtls.svg
   :align: center
   :width: 100%
   :alt: The DTLS engine checks a queued sample again before handing a record to UDP.

   Keep the packet ID for a send error and the association handle for
   the next sample. The two lifetimes can end at different times.

Use these notes when bringing an engine or callback from the original
INET branches into MIoT. Rebuild against the
:download:`current interface </src/miot/transportlayer/contract/dtls/IDtls.h>`.
The notes describe changes introduced at different times. A custom
engine must implement the full interface even with optional features
disabled. For a first application, start with :doc:`/developers-guide/ch-dtls`.

Choose the handshake and the delivery policy
--------------------------------------------

.. include:: development/dtls-extension-profiles.rst

.. include:: development/dtls-session-resumption.rst

.. include:: development/dtls-early-data.rst

.. include:: development/dtls-post-handshake-authentication.rst

Move an established association
-------------------------------

.. include:: development/dtls-connection-id-updates.rst

.. include:: development/dtls-validated-migration.rst

.. include:: development/dtls-path-mtu.rst
