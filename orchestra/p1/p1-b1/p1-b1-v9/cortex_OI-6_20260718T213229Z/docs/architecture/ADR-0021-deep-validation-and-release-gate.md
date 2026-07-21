# ADR-0021: Deep validation and release gate

**Status:** Accepted  
**Date:** 2026-07-18

## Context

OI-1 through OI-5 implement the exact lifted-state core, typed views,
persistence and residency, the execution-free Cortex read port, and a
transactional world-admission mechanism with an empty production policy
registry. ADR-0008 still requires the accepted one-billion-tick aggregate
record and all completed-layer checkpoints before the integration substrate is
sealed.

The v1.3 rule lock is explicit about the scope of that record. It verifies
self-selection, layer growth, aggregate relation cardinalities, word hashes,
and boundary grammar. It does not prove that hundreds of millions of complete
chart and transfer images were materially retained. Full six-component
behavior remains covered by exact finite-state queries, fingerprints,
snapshots, continuation, and negative controls.

## Decision

OI-6 uses two independent executable paths for the deep aggregate gate:

1. a standalone Rust validator outside `orthad-engine/`; and
2. a freshly compiled copy of the accepted v22 C deep runner retained as
   research input.

Both paths execute exactly 1,000,000,000 internally generated ticks. Each must
match all 21 accepted final fields and the complete 26-row L-checkpoint CSV.
The CSV comparison is byte-for-byte. JSON comparison is byte-for-byte for the
canonical Rust output and key/value exact after whitespace and ordering
normalization for the accepted C emitter.

The standalone Rust validator is validation code only. It is not linked by the
engine, does not expose a recurrence API, and cannot replace `LiftedState`.
The bit-window selector proposal from Fable remains deferred by ADR-0012; OI-6
does not silently promote it into engine code.

The full exact engine has a separate `oi6_characterize` example. It executes
ordinary `LiftedState::tick` transitions and reports retained-state size,
fingerprint, and observed throughput. Its observations are descriptive, not a
latency budget, capacity promise, alternate recurrence, or authority to drop
logical components.

An OI-6 release candidate must also pass:

- the warning-free Rust 1.77 workspace unit and doctest suites;
- the complete CP0 through CP20 native and Rust regression suite;
- every offline OI-1 through OI-5 validation suite;
- the independent deep Rust and accepted C comparisons;
- all nested checksum inventories; and
- the package-wide `RELEASE_MANIFEST_SHA256.txt` inventory.

The root release manifest is sorted by repository-relative path and covers
every regular release file except itself. It records logical package content,
not ZIP container metadata. The timestamped ZIP receives its own external
SHA-256 after construction and integrity testing.

## Authority boundary

Passing OI-6 closes M6 and M7 for the Orthad integration substrate. It does not
ratify a production gameplay mapping. M5 remains governed by ADR-0007 and
ADR-0020, and the production policy registry remains empty until a separate
domain-policy ADR is accepted.

## Consequences

- Deep aggregate recurrence drift is caught independently of the engine.
- Finite full-object validation and billion-tick aggregate validation remain
  distinct evidence classes.
- Performance measurements cannot become silent storage or semantic budgets.
- The release archive has one deterministic logical-content inventory plus an
  independently reported container hash.

## Verification

- `offline-dev-validation/oi6_deep_release_validation.sh` compiles both deep
  paths from source, executes one billion ticks, and rejects any differing
  field or checkpoint byte.
- `cargo test --workspace --all-targets` compiles and exercises the full Rust
  workspace, including the characterization example.
- `cargo test --workspace --doc` retains the capability-boundary compile-fail
  controls.
- `sha256sum -c` verifies the root and all nested manifests.
- ZIP integrity, expected workspace paths, and the absence of engine build
  products and Python files are checked before delivery.
