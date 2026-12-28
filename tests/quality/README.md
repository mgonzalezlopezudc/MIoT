# Reviewing a MIoT test

Suppose a test observes the broker receiving CONNECT and then the sensor
receiving a successful CONNACK. Could the gateway have accepted the
sensor before the broker replied?

Yes. The missing observation is the broker's successful reply arriving
at the gateway. [MqttSnConnect](../protocol/mqttsn/MqttSnConnect.test)
checks that event before the gateway sends acceptance. Its second run
delays broker traffic by 50 ms, and packet counts rule out an extra
early reply. The test associates replies by order. It leaves TCP socket
identity unchecked.

In a black-box review, work out what a passing test establishes from
the fixture, its inputs, test helpers and the applicable specification.
Keep model implementation code, proposed fixes and previous assessments
out of the review.

## Review a change

Each added, renamed or modified file needs **one fresh review**. Changing a
configuration, assertion, method or [claim](claims.csv) also counts. Choose
the reviewer by the hardest question in the file.

| Difficulty | Model | Effort | Examples |
| --- | --- | --- | --- |
| `routine` | `gpt-6.1-terra` | `high` | A fixed byte sequence, a scalar count or a configuration error |
| `complex` | `gpt-6.2-sol` | `medium` | Retries, racing timers, multiple peers, ambiguous requirements or consequential disagreements |

1. Describe each distinct behavior in [claims.csv](claims.csv). Preserve IDs
   for existing claims. On rename, change the file path. On deletion, remove
   the claims and any review record for the deleted file.
2. Run `python3 tests/quality/report.py`. Once all files have claims, it lists
   each pending review with its current fingerprint.
3. Start a reviewer in a new context for each file. In Codex set
   `fork_turns="none"`. Supply the exact test snapshot, test-side dependencies
   and references. Ask which stimulus reaches which role, which runs execute,
   what observation would fail the test and what incorrect behavior could
   pass. Check the effect of build mode and any deadlines or silence windows.
4. Show the proposed claims to the reviewer after that analysis. Resolve
   findings and ask the same reviewer to verify the final inputs. Escalate
   to Sol if a routine review uncovers a complex question. Keep only the
   final review for that file.
5. Add or replace the row in [reviews.csv](reviews.csv) with the repository
   path, reviewed SHA-256 fingerprint, difficulty, model, effort, unique
   context ID, a concrete observation and a limitation. Rerun the checker
   to confirm that the fingerprint still describes the reviewed snapshot.
   Never refresh a stale hash without a review.
6. Regenerate the [status report](../STATUS.md), inspect the diff and run
   the affected tests. Commit the test, claims, review and report together.

```bash
python3 tests/quality/report.py --write
make check-python
```

The fingerprint covers the source and every field of that file's claims,
including its path. The checker normalizes CRLF in text sources and keeps
every byte of a PCAP capture. CSV quoting and claim row order do not affect
the fingerprint. The [initial baseline](baseline.sha256) is frozen. A
changed baseline file needs a review in the same way as a new file.
The checker validates records, reviewer settings and distinct context IDs.
The reviewer and maintainer are responsible for independence, choosing the
right difficulty and assessing the evidence. Git cannot authenticate those
decisions.

## Classify a claim

| Field | What to record |
| --- | --- |
| `id` | Unique, stable identifier |
| `file` | Repository-relative path with Git's spelling |
| `verdict` | One of the four verdicts below |
| `claim` | Behavior the test distinguishes, including the relevant role or scenario |
| `reference` | Model or tool contract, peer version, or a standard's edition and clause |
| `evidence` | Specific comparison and its limits, including a passing counterexample for a weak claim |
| `next_check` | Required for weak or unresolved claims. Identify the missing observation, control or reference. |

Choose **supported** when the test directly checks a requirement and
you've verified the citation. Choose **regression** for a model choice
or a narrower observed outcome.

If an incorrect result could pass, mark the claim **weak** and describe
how. If the expectation itself needs clarification, use **unresolved**.
A test can still be useful with an open finding. It needs a review
regardless of the verdict.

### Check a standards claim

Start with the exact edition and clause. Use a requirement catalog to locate
the rule and read the original text, including its conditions, exceptions and
whether it is mandatory, recommended or optional. Identify the endpoint under
test. A scripted peer sending the correct bytes says nothing about whether
the endpoint would generate them. Check that the input actually reaches the
endpoint and that a wrong response would fail the test.

Keep local timing tolerances, configured policy and unrelated codec behavior
separate from the requirement. For example, the
[ACK checksum vector](../unit/Ieee802154Fcs_1.test) checks one result of the
IEEE 802.15.4-2024 §7.2.11 calculation. How the decoder represents a corrupt
frame is a separate claim. A passing run alone cannot establish either claim.

Use the [requirements matrix](../reports/black-box/03/requirements.csv)
to find related checks. The [individual reviews](../reports/black-box/03/README.md)
show how to distinguish a supported example from a related observation.
The reports are historical snapshots. When updating the register, review
the final claims for the whole file even if a report discusses the example.

## Keep requirement links current

Use [the live standards table](../STANDARDS.md) to find a clause and
[requirements.csv](requirements.csv) to see every link. A direct example
requires a supported claim that observes the rule under the stated
conditions. A related claim can point to a fixture worth extending.
A model document naming a test is a lead until the assertion is verified.

1. Review the fixture and its claims first. Update its review record.
2. Run `python3 tests/quality/check_standards.py`. Each direct mapping binds
   the sorted claim IDs, paths and approved file fingerprints. A reviewed
   change to a file can therefore affect several rows. Confirm the scope
   of each affected link, including unchanged claims in a revised file.
3. Edit the register. Use space-separated IDs. If direct evidence no longer
   holds, remove that link, record any remaining lead under `related` and
   change the scope when the last example is lost. For each direct link
   removed since the latest historical row, include a sentence in the
   reviewed `basis` of the form `Retired claim-id because reason.` Replace
   the ID and reason with the specific evidence. For example, a probe
   that measures only local time cannot prove alignment with a peer clock.
   The reviewer checks the reason. The gate checks the ID and presence of
   an explanation. Run it before archiving the new snapshot. For a reviewed
   direct link, record the digest printed by the checker. A gap uses an
   empty digest. The checker never writes approvals or evidence digests.
4. Obtain an independent review of the final register and its claim. Run
   `python3 tests/quality/check_standards.py --write`, regenerate the
   status report, then run `make check-python`. Include both generated
   reports with the register and approvals.

The checker compares the current set with the latest historical row for
each identifier in the numbered review snapshots. Historical tables
preserve what was known at the time. A gap can be honest and useful.
Deleting the identifier, pointing to an unknown claim or counting a
regression as direct evidence fails validation.

## What the checker finds

Under `tests/`, `examples/`, `showcases/` and `python/`, the checker finds
tracked and non-ignored untracked files matching `*.test`, `test*.py`,
`*_test.py`, `check.py`, `check_*.py`, `check-*.py`, `verify.py`, `verify_*.py`,
`verify-*.py` or `scenario.py`. The inventory also covers the following inputs.

- Under `tests/` it includes all Python files, C++ sources and headers
  (`.cc`, `.cpp`, `.h`, `.hpp`), NED, INI, XML, patches, PCAP and JSON files.
- The [native runner](../run-test), [harness builder](../build-protocol-lib),
  [integration list](../integration-tests.txt), `tests/smoke`, the
  [requirement register](requirements.csv) and the
  [verification workflow](../../.github/workflows/verification.yml) have
  explicit entries.
- The [replay runner](../../showcases/applications/run.py) and the four
  application INI files and firmware XML input also have explicit entries.

Extend [discovery](report.py) and its [tests](../runner/test_quality.py)
together for new naming conventions.

A shared helper receives its own review. Check its effect on the fixtures
that use it. Each fingerprint covers one file, so a change to an external
network, INI file, vector, generator, test runner or library does not
automatically invalidate its consumers. Review affected expectations and
update their claims whenever the meaning changes.

## Repeat the suite audit

Repeat the independent audit at least quarterly and when a change to
shared test infrastructure could affect the meaning of many existing
claims. The weekly CI run exercises native fixtures and fault controls.
It cannot decide whether a passing assertion supports its description.

1. Choose a clean Git revision. Record the full commit hash, tool versions,
   test inventory, file hashes, claim rows and requirement register before
   starting. Keep working files in `out/`. Include helpers, captures,
   workflow files and the Python runners in the inventory.
2. Partition the inventory into disjoint batches by protocol. Assign each
   batch to a fresh independent reviewer. Supply the pinned sources,
   dependencies and original editions. Collect an observation and limit
   for each file before revealing its claims. Then ask for one assessment
   per claim, with a specific counterexample for each challenge.
3. Reconcile the exact path and ID sets, hashes and review contexts.
   Resolve discrepancies with the reviewer. Report any remaining challenge
   against each directly linked requirement, including when another
   unchallenged example survives. Keep indirect leads separate.
4. Run all native files in both modes, check selected run counts and record
   failures and exceptions. Record scenario and peer results separately.
   Preserve the source revision, audit, findings, coverage and execution
   tables in the next numbered [report](../reports/README.md).
   Write `revision.txt` only for a complete qualification. The manual uses
   that file to select the latest snapshot.
5. Link the report from the report index and [test status](../STATUS.md).
   Rebuild the dashboard and verify that the displayed revision, counts,
   findings and links match the tables. Keep fixes in subsequent reports.
   The per-file review rule still applies to every changed test or claim.

A batch assessment is historical evidence. It never replaces a per-file
approval or extends the review baseline.

## Before pushing

Inspect `git config --get core.hooksPath` and the current hooks directory.
If there are no custom hooks, enable the [hook](../../.githooks/pre-push)
once per clone.

```bash
git config --local core.hooksPath .githooks
```

If you have custom hooks, integrate this script into your existing pre-push
hook and pass it the same ref lines on standard input. Changing the hooks
path replaces the directory for all Git hooks.

The hook checks each outgoing branch tip using the local checker with a
temporary index. Uncommitted approvals cannot satisfy it. Reproduce the
check with `python3 tests/quality/report.py --revision HEAD` after committing.
The final tree must contain the reviewed inputs and current report, including
when pushing a branch created before the register. A later commit in the same
push can supply a review. Tags, deletions and a generated documentation tree
on `gh-pages` are exempt. GitHub Actions repeats the check on pull requests
and pushes to main. Making the job a required merge check is a repository
setting.
