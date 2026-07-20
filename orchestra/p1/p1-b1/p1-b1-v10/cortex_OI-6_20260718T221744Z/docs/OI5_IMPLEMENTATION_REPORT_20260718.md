# OI-5 implementation report

**Date:** 2026-07-18  
**Checkpoint:** OI-5 admission mechanism  
**Decision:** ADR-0020  
**Implementation status:** accepted; production registry empty; Rust 1.77 target confirmation passed

## Outcome

OI-5 implements the versioned, transactional world-admission mechanism required
by ADR-0007 without inventing a production domain mapping. The Rust workspace
adds:

```text
cortex-world-admission
```

The crate depends on `cortex-port`, whose read-only dependency graph cannot
reach `orthad-core`, execution, persistence, or residency. Admission can consume
only typed exact observations at one captured Orthad version and fingerprint.
It has no tick, primitive, runner, component setter, snapshot, frame, time,
scheduler-order, or asset-completion input.

## Admission transaction

Each request binds a stable policy ID and version, registered external cause,
exact Orthad identity, and canonical participant versions. Each policy declares
its exact queries and maximum intent count before evaluation.

The mechanism validates identities, declarations, cause registration,
participant ordering, stale Orthad bindings, and pre-provisioned capacities
before mapping. The policy receives only the cause and the observations already
issued for its declaration. It cannot access the port or request another
query.

The reducer stages and validates a complete world candidate before an
infallible publish operation. Any admission, read, policy, provisioning, or
world-stage failure publishes nothing and clears the reusable workspace.
Successful admission returns a receipt containing the exact policy, cause,
Orthad binding, participant count, intent count, and world receipt.

## Production authority

The shipped `EmptyPolicyRegistry` contains zero production policies. Synthetic
policy and reducer implementations exist only under `#[cfg(test)]` and in the
offline validation directory. They are mechanism fixtures, not ratified world
semantics.

No M5 policy gate is claimed. A concrete mapping still requires its own ADR,
typed intents, policy-specific query declaration, cause and participant
semantics, and deterministic replay fixtures.

## Verification implemented

The Rust controls add:

- 8 `cortex-world-admission` tests for the empty production registry,
  descriptor and identity validation, cause registration, stale binding,
  participant canonicalization, both capacity boundaries, policy rollback,
  world-stage rollback, successful staged publication, and deterministic
  replay;
- 1 `orthad-core` integration test using a real lifted state and read port to
  prove admission changes no canonical Orthad byte, fingerprint, version, or
  later explicitly executed operator prefix; and
- 2 compile-fail controls proving an admission request has no tick method and
  a policy input has no port query surface.

The independent offline OI-5 model is outside `orthad-engine/` and contains no
runtime authority. It passes 17 of 17 controls and locks:

```text
production_policy_count = 0
normalized_test_admissions = 4
normalized_test_admission_sha256 = b507402dc9f6eb8d18faf4632a7e85226da7daaabc040d20db3c23ac6086d6c2
```

## Validation status

An isolated Rust 1.85 toolchain compiles the updated workspace with no
warnings. The local results are:

```text
cortex-port                  3 passed
cortex-world-admission       8 passed
orthad-arithmetic            4 passed
orthad-core                 41 passed
orthad-read-contract         3 passed
compile-fail doctests        7 passed
```

The unchanged CP0 through CP20 native `make check` suite, Rust workspace, and
doctests pass. The OI-1 through OI-5 offline suites pass at 12 of 12, 11 of 11,
10 of 10, 12 of 12, and 17 of 17 controls respectively. A byte comparison
after those regressions confirms the frozen CP0 through CP20 tree is unchanged
from the accepted OI-4 package.

Rust 1.77 target confirmation was supplied with:

```bash
cd orthad-engine
rustc --version
cargo test --workspace --all-targets
cargo test --workspace --doc
```

The passing unit-test counts are 3, 8, 4, 41, and 3 for `cortex-port`,
`cortex-world-admission`, `orthad-arithmetic`, `orthad-core`, and
`orthad-read-contract`, plus 7 compile-fail doctests, with no warnings. The
target evidence is retained at
`../offline-dev-validation/OI5_RUST_1_77_TARGET_RESULTS_20260718.md`.
