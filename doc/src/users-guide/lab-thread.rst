Reject an old parent response
=============================

:doc:`Thread <ch-thread>` · :doc:`Lab setup </README>`

A child starts a second search before a response to its first arrives.
Predict whether receiving a response during the second window is enough
to make the responder a candidate.

Start at the repository root with a release build.

.. code-block:: bash

   source setenv
   out=$(mktemp -d "$MIOT_ROOT/out/book-thread-XXXXXXXX")
   cd examples/thread
   for cfg in Discovery DelayedReply DifferentContext; do
       mkdir "$out/$cfg"
       miot --release -u Cmdenv -f omnetpp.ini -c "$cfg" -r 1 \
           --result-dir="$out/$cfg" > "$out/$cfg/log" 2>&1 || exit 1
   done
   grep -E 'Parent|MLE' "$out"/*/log | grep -E '\[(INFO|WARN)\]'
   grep -E 'parentCandidates|staleResponses|expiredWindows|discoveryRejected' "$out"/*/*.sca

In ``Discovery`` the child records one candidate at about 1.029 s.
Check the recorded locator. The value 1024 belongs to the Leader.
The child has yet to obtain a short address. Now compare the two
unsuccessful searches.

Follow the two windows
----------------------

In ``DelayedReply`` the child sends a new challenge 50 ms after its first
search begins. The Leader schedules the first response 60 ms after
receiving that request. It therefore arrives after the second search has
started. The child checks the echoed value, not just the arrival time,
and increments ``staleResponses``. The Leader rejects the second request
because its single pending-response slot is occupied. Consequently no
matching response is available for the second search.

In ``DifferentContext`` there is no delayed response to reject at the
child. Inspect ``discoveryRejected`` at the Leader and the child's expired
window instead. In ``Discovery`` inspect ``candidateRloc16`` at the child
and ``parentResponsesSent`` at the Leader. A candidate counter of one
shows that the response passed the model's discovery checks. It does not
show a completed Child ID exchange.


Find the return path
--------------------

In :download:`omnetpp.ini </examples/thread/omnetpp.ini>`, the domain
lists two radios but supplies no static neighbor mappings. How can the
Leader address its unicast reply? Follow
:download:`ThreadDiscovery.cc </src/miot/routing/thread/ThreadDiscovery.cc>`.
The Leader joins the IPv6 group ``ff02::2`` and recovers the child's
extended radio address from the link-local source address. It checks
membership and installs a temporary mapping. This relies on the way
these nodes derive their interface identifiers.

Repeat with ``-r 0`` in a fresh directory. Run 0 passes structured
frames. Run 1 serializes them into bytes. Which observations should
remain the same? Compare candidate and rejection counts at both ends.
The `Thread plan <https://github.com/mgonzalezlopezudc/MIoT/blob/main/doc/project/plans/thread.md>`__
also discusses attachment and later traffic. Those steps lie beyond
this discovery experiment.
