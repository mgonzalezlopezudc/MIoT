Conformance dashboard
=====================

Choose a protocol or search for a clause, fixture or claim. Open an entry to
see exactly what the test observes. The figures describe the selected profiles
in the latest full qualification. The `report index <https://github.com/mgonzalezlopezudc/MIoT/blob/main/tests/reports/README.md>`_
also lists corrections and partial reruns after the audit.
A passing simulation can still miss a defect. **Review flags** identify
observations the independent audit challenged.

.. raw:: html

   <link rel="stylesheet" href="../_static/conformance.css">
   <div id="qualification">
     <noscript>Enable JavaScript to filter the evidence or use the linked CSV files below.</noscript>
     <p id="q-snapshot"></p>
     <div class="q-stats"></div>
     <details id="q-catalogs"><summary>Coverage by protocol and edition</summary>
       <p>Each row counts selected requirements. “Clear” requires at least one linked example without a review flag. Other examples on the same row may still be challenged. Select a protocol to inspect its evidence.</p>
     </details>
     <div class="q-fields">
       <label>Evidence<select id="q-view"></select></label>
       <label>Protocol or edition<select id="q-edition"></select></label>
       <label>Status<select id="q-status"></select></label>
       <label>Search<input id="q-query" type="search" placeholder="e.g. 4.5 or RC_RESET"></label>
     </div>
     <p id="q-guide"></p>
     <div class="q-bar"><strong id="q-count" role="status"></strong><button id="q-reset">Clear filters</button></div>
     <div id="q-list"></div>
     <button id="q-next" hidden>Show more</button>
     <details id="q-history"><summary>Coverage by review</summary></details>
   </div>

.. raw:: html
   :file: qualification.html

.. raw:: html

   <script src="../_static/conformance.js"></script>

How to read the evidence
------------------------

The requirements in the selected qualification describe protocol decisions. For instance, an overlap check on IPv6 fragments
cannot tell you when an incomplete datagram expires. Those two decisions have
separate entries even though both refer to RFC 8200 section 4.5.

A review flag concerns a test or its description. It does not by itself
establish an implementation discrepancy. The *Profile gaps* view distinguishes
unsupported operations, exclusions and unresolved observations. The
`model corrections <https://github.com/mgonzalezlopezudc/MIoT/blob/main/tests/reports/black-box/34/README.md>`_
and the `MQTT 5 follow-up <https://github.com/mgonzalezlopezudc/MIoT/blob/main/tests/reports/black-box/35/README.md>`_
give the failing inputs and the verified corrections.

An **example** links to one or more reviewed observations. A **regression**
guards a local behavior or a narrower result. The debug and release labels
come from the archived native runs. The release libraries use their ordinary
build settings and the test probes retain their assertions.

Use the `standards index <https://github.com/mgonzalezlopezudc/MIoT/tree/main/doc/project/evidence/conformance>`_
to investigate additional clauses. Its locations are candidates for review.
They never increase the count of tested requirements. The
`packet recipes <https://github.com/mgonzalezlopezudc/MIoT/tree/main/tests/interop>`_
explain which fields came from another implementation and which inputs the
simulation supplies.
