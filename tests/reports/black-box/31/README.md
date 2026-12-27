# Reviewing shared test inputs

A change to a shared network can redirect traffic without touching the
fixture. The review gate now includes 34 additional files. They cover
network definitions and configuration, capture inputs and generators,
the harness builder and patch, the integration list and the verification
workflow. Four inventory and selection scripts also changed. Each of the
38 files received an independent review.

## What was checked

- The inventory checks exercised tracked, untracked and ignored inputs.
  A PCAP containing the byte pair 0D 0A received a different fingerprint
  when the pair was replaced with 0A. This pair can be part of a payload.
- Regenerating all four IEEE 802.15.4 captures reproduced every byte.
  Scapy 2.8.0 also decoded the two M1 vectors with and without a frame
  check sequence. The E102 review checked capture layout only.
- The Git selection controls added and removed eight shared inputs in
  temporary commits. Each change selected every native fixture there.
  A claim-only edit selected its corresponding fixture. The checker
  ignored an uncommitted fixture edit.
- The workflow parsed as YAML and each shell step passed Bash syntax
  checks. The review covered the configured jobs. Local checks do not
  establish that a hosted runner has executed them.

## Evidence

[Source hashes](affected.csv) identify each input. The two build columns
are empty because these files have no standalone simulator verdict.
The [49 claims](evidence.csv) and [reviews](reviews.csv) record each
observation and its limits. Dependencies came from `0309c7b` and
`0d3d566` with the listed companion snapshots. For the release probe
and runner inputs see [review 30](../30/README.md).
