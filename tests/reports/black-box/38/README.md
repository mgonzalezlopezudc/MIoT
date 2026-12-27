# Review 38 · Production faults and verification controls

**All seven isolated production faults were detected in release.**
The four original fixtures passed. Each faulty build then failed at
the [expected diagnostic](mutations.csv). The production sources and
four fixtures match revision `818c9af`. The [driver](../../../runner/check_model_mutations.py)
and its [review record](reviews.csv) accompany this report.

## What failed

A one-tick delay changed the observed expiry time. Both accepting a
zero UDP checksum and duplicating local delivery changed the delivery
list. Changing the ICMPv6 pointer changed an octet of the error packet.
The 6P peer saw the wrong conflict response. The MQTT 5 publisher saw
a different three-byte reply. With the immediate MAC acknowledgment
disabled, the receiver reported the wrong acknowledgment state.

The first run of the last control looked for a sender failure. The
receiver's check fired first. After correcting that expected diagnostic,
the complete rerun detected all seven faults. The checks use diagnostic
substrings, so a different failure at the same comparison can also match.
The seven results establish sensitivity only to these substitutions.

## Reproduce the checks

After loading the [build environment](../../../../README.md), run

```bash
make check-python
source setenv
JOBS=4 python3 tests/runner/check_model_mutations.py
```

The Python suite passed 25 tests. The new controls use temporary Git
repositories and synthetic requirement rows. A production or runtime
input change requests every native fixture. An example README edit alone
selects the integration list. Losing one of two direct examples still
requires a reason naming the removed claim, just as losing the last
example does. The checker compares the latest historical row for each
requirement. Preserving that history and judging the reason remain
[review responsibilities](../../../quality/README.md).

The [reviewed claims](claims.csv) distinguish the configured workflow
from hosted execution. The scheduled and full manual release jobs request
the production checks. This report records a local run.
