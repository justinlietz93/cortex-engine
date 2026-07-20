# OI-6 implementation report

**Date:** 2026-07-18  
**Checkpoint:** OI-6 deep validation and release  
**Decision:** ADR-0021  
**Implementation status:** complete; target revalidation required for each rebuilt container

## Outcome

OI-6 adds the independent deep-oracle and release-sealing layer without
changing the accepted engine recurrence or frozen CP0 through CP20 substrate.
The release begins from the accepted OI-5 tree and adds:

- a standalone Rust compact deep validator outside `orthad-engine/`;
- a release script that independently builds Rust and the accepted v22 C
  source, executes one billion self-emitted ticks, and compares every accepted
  deep field and L checkpoint;
- a full `LiftedState` performance-characterization example inside the Rust
  workspace;
- ADR-0021 and separate deep-oracle and performance reports; and
- a package-wide deterministic SHA-256 inventory.

No production crate dependency was added. The compact validator is offline
development evidence and cannot be imported by the engine. No Python file,
Python command, build product, Cargo target directory, or cache directory is
contained in `orthad-engine/`.

## Deep gate

The locked outputs are:

```text
ticks                         1000000000
B                              590234483
Q                              409765491
L                                     26
A                                     26
k                                7112339
j                              409765518
total_points                   590234537
word_hash_a             8edf5369b510d266
word_hash_b             d3859d4775f7288a
L checkpoints                          26
threshold ambiguities                    0
completed-layer mutation residual        0
```

The deep aggregate gate is not substituted for full lifted-object evidence.
OI-1 through OI-5 retain the exact finite component, query, fingerprint,
persistence, Cortex-boundary, and admission controls required by the v1.3 rule
lock.

## Regression and release scope

The expected Rust 1.77 result remains 59 unit tests and 7 compile-fail
doctests with no warnings. The CP0 through CP20 package and its 502-file
inventory remain unchanged. The five existing offline suites remain outside
the engine and retain their accepted control counts.

OI-6 closes the deep-oracle and package-release work. It does not populate the
empty production world-policy registry and does not claim the separately
ratified M5 policy gate.

Every rebuilt delivery must be timestamped anew, regenerated from the current
OI-6 tree, ZIP-tested, and reported with the SHA-256 of that exact container.
