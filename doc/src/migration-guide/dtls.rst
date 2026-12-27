Updating a DTLS application
===========================

.. figure:: figures/landscapes/migration-dtls.webp
   :figclass: chapter-scene
   :alt: A researcher on a boat watches two shore stations across a narrow channel.
   :align: center
   :width: 100%

   **Between headlands.** The boat changes its route to the server.
   What should the application check before sending the next sample?

A migration must preserve both the lifetime of an association and the
lifetime of each packet submitted to it. Consider an application whose
source queues a 775-byte sample. The client moves to a new path and
the application limit falls to 770 bytes. The sample can fail while
the association stays open. Which part of the application should
handle the failure?

.. figure:: /developers-guide/figures/dev-dtls.svg
   :align: center
   :width: 100%
   :alt: The DTLS engine checks a queued sample again before handing a record to UDP.

   Keep the packet ID for a send error and the association handle for
   the next sample. The two lifetimes can end at different times.

If you're porting a callback or engine from the original INET
branches, rebuild against the
:download:`current interface </src/miot/transportlayer/contract/dtls/IDtls.h>`.
The branches added these features at different times. A custom
engine must implement the full interface even with optional features
disabled. For a first application, start with :doc:`/developers-guide/ch-dtls`.

Choose the handshake and the delivery policy
--------------------------------------------

A version choice determines the available handshake and record behavior.
Resumption and early data then add distinct decisions about what a new
association may reuse and when the application may act.

.. include:: development/dtls-extension-profiles.rst

.. include:: development/dtls-session-resumption.rst

.. include:: development/dtls-early-data.rst

.. include:: development/dtls-post-handshake-authentication.rst

Move an established association
-------------------------------

A stable association handle can survive a path change, but the engine
needs suitable connection IDs and a validated path. Once the move is
complete, the application must also respect the current datagram limit.

.. include:: development/dtls-connection-id-updates.rst

.. include:: development/dtls-validated-migration.rst

.. include:: development/dtls-path-mtu.rst
