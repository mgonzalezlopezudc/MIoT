# Review 65 · Detect the wrong 6P conflict response

At `11b60720` the [full run](https://github.com/mgonzalezlopezudc/MIoT/actions/runs/52999102568)
passed 811 native fixtures in each mode and the separate generated CoAP
replay. The release job then failed during fault injection.

[Review 64](../64/README.md) distinguished a second request from a
duplicate. The first COUNT carries sequence number 0 and the conflicting
ADD carries 1. When the substituted responder returned code 8 instead of
RC_RESET (3), the fixture rejected the reply and reported sequence number
1. The driver still required 0 and classified that failure as inconclusive.

The [reviewed driver](reviews.csv) now matches the complete diagnostic
substring for code 8 and sequence number 1. The [claim](claims.csv),
native fixture and protocol behavior are unchanged. The control checks
detection of this particular substitution. It does not establish that
every erroneous reply would trigger the same diagnostic.

The [local release run](controls.txt) used a clean export of
`f92a83c4fc9f99dfaa1654292f344e3e45c76af6` with only the driver replaced
by the reviewed file (SHA-256
`ac0da640f30ffbeb3e2b7dcae05afa1aac6dd4d220075f1bd3533962bb2b246d`).
All four original fixtures passed and the driver detected all seven faults.
