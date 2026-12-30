# MIoT test reviews

For each new, renamed or edited test, test helper or claim, automatically
dispatch one independent black-box reviewer per affected file before committing
or pushing. This includes new assertions, configurations and cases inside an
existing file. Follow [the review workflow](tests/quality/README.md#review-a-change).

- Start a fresh agent with `fork_turns="none"` for each file. Choose
  `gpt-6.1-terra` at `high` for direct checks or `gpt-6.2-sol` at `medium`
  for complex timing, concurrency, interacting roles, ambiguous requirements
  or consequential disagreements. Use the hardest claim to choose.
- Supply the exact snapshot, permitted test-side helpers and applicable
  references. Withhold implementation code, fix descriptions and previous
  verdicts. Ask the reviewer to derive the stimulus, active configuration,
  observations, failure conditions and limits before showing the claims.
- For a standards claim, verify the rule and its conditions against the
  original edition and clause. Distinguish requirements, recommendations
  and local choices. Follow the [standards checklist](tests/quality/README.md#check-a-standards-claim).
- Resolve findings and have the reviewer verify the final source and claims.
  Record the result in `tests/quality/reviews.csv`. If the reviewer is
  unavailable, report the pending review. Never invent a review, refresh a
  fingerprint without review, extend the initial baseline or bypass the hook.
- Run `python3 tests/quality/report.py --write`, `make check-python` and the
  affected tests. Include the sources, claims, reviews and report together.
  Check the [pre-push hook setup](tests/quality/README.md#before-pushing)
  when working in a new clone.

## Suite reports

Keep completed suite reviews and their follow-ups under
[tests/reports/black-box](tests/reports/README.md). Link the latest evidence
from the report index and the introduction to `tests/STATUS.md`. Preserve
earlier results with their input revisions and keep generated runs under
`out/`.

## Preparing review inputs

Read managed skills from the registered workspace, since a clean source
export can omit the links under `.agents/skills`. Give reviewers the resolved
skill paths and the exact approved reference files. Locate each RFC by its
full filename within the assigned evidence roots before dispatch. Temporary
paths from a previous review may have expired.

To locate a file at a particular revision, use
`../worktree-tools/bin/tree-file . REVISION BASENAME` when available, or
filter the output of `git ls-tree -r --name-only REVISION` by exact basename.
Git rejects glob pathspec magic for this subcommand. Use `tail -n COUNT`
when inspecting multiple build logs.
