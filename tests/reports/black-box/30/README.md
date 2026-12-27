# Release checks and standards evidence

The first release run exposed missing operations in native probes.
For example, the DATA/ACK fixture submitted its MAC requests inside
`ASSERT`. With `NDEBUG` those expressions disappeared and the protocol
tester timed out waiting for the first frame. The same fixture now
passes all 16 cases against the release libraries. The [runner
override](../../../runner/ProbeAssertions.h) applies to temporary probes,
including headers they parse after the override. Debug and release
model libraries retain their own compilation flags.

## Controls

- The [release probe](../../../runner/check_probe.py) requires `NDEBUG`,
  observes two increments and then requires the altered assertion to fail
  with its own diagnostic. Both observations passed.
- The [Git selection checks](../../../runner/test_selection.py) passed
  for claim edits, renames, additions, deletions and shared input changes.
  The selector uses committed trees. It excludes a worktree-only change.
- The [standards controls](../../../runner/test_standards.py) rejected
  duplicate and unknown links, a changed review, a downgraded claim and
  missing requirements. A related-only row containing a space in its
  example field still counts as a gap.

## Standards matrix

[The matrix](../../../STANDARDS.md) retained the 494 earlier IDs, added
13 selected topics and gained 18 entries with direct examples. The total
rose from 189 to 207. Among the 300 remaining entries, 182 have model
records naming a candidate, 30 have partial evidence, four concern
unsupported capabilities, four require WebSockets and 80 have unverified
applicability. The last category includes IPv6 obligations for which a
6LoWPAN result alone would be insufficient.

The [source hashes](affected.csv) identify tooling inputs. These files
have no standalone simulator verdict. Each [claim](evidence.csv) has an
[independent review](reviews.csv). Source dependencies were pinned to
`6a5961d` or `76be61a` plus the listed companion file hashes.
