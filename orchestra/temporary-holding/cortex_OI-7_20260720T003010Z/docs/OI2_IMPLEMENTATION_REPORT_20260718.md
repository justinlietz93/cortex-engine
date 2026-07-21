# OI-2 implementation report

**Date:** 2026-07-18  
**Checkpoint:** OI-2  
**Decision:** ADR-0017 accepted  
**Implementation status:** accepted; M2 passed

## Outcome

OI-2 adds an exact read-only query module to `orthad-core` without changing the
accepted lifted-state encoding, tick signature, primitive recurrence, or
physical ownership of the six retained components.

The public identity and receipt types are:

```text
LayerRef
PointRef = (layer_ordinal, point_ordinal)
PlusPointRef
MinusPointRef
ExactQuery
ExactObservation<T> = (state_version, state_fingerprint, normalized_query, value)
QueryError
```

The query surface provides exact layer summaries, point counts, primary
points, same-layer membership, cross-layer membership, opposed chart images,
both directed transfer images, and factorwise images of complete relation
pairs.

No query accepts an operator, requests a tick, calls the runner, exposes a
setter, or mutates retained state. Invalid references, wrong relation domains,
nonrelation pairs, stale observations, and direction mismatches cannot become
ordinary negative membership.

## Warning correction

The target-validated OI-1 checkpoint passed all Rust tests but emitted one
`dead_code` warning during the doctest build for
`PrimitiveState::self_emitted_tick`.

That method is a unit-test helper. OI-2 gates it with `cfg(test)`, so it remains
available to the 10,000-tick custody test and is absent from the production and
doctest library builds. No recurrence path or public API was changed for this
correction.

## Verification implemented

The Rust suite adds nine OI-2 tests that:

- exhaust points and same-layer membership at ticks 0, 1, 2, 15, 16, 17, and
  45;
- exhaust both directed cross-layer Cartesian placements at those checkpoints;
- compare every plus image, minus image, and typed transfer image with the
  retained exact hierarchy;
- map all 810 primary-relation pairs at tick 45 factorwise through both charts
  and transfers;
- preserve distinct layer identity for equal coordinates;
- bind every observation to one version and full-state fingerprint;
- prove repeated and reordered queries publish no state;
- preserve completed layers across active `B` and `Q` ticks;
- reject invalid references, domain substitutions, stale observations,
  corrupted retained points, reversed plus views, stale minus views, and
  swapped transfer direction types.

The second compile-fail doctest proves a `MinusPointRef` cannot be supplied to
the plus-to-minus API.

The independent offline model at
`offline-dev-validation/oi2_view_reference.py` passes 11 of 11 controls:

```text
queries_executed = 2101
normalized_observation_records = 1937
factorwise_relation_pairs_tick_45 = 810
normalized_observation_sha256 = 5bf1530d3ac7d6d362c87e7cac77386f927d98f95e3935776505e2febe307347
```

It remains outside `orthad-engine/` and is not an engine dependency, Cargo
input, linked component, runtime surface, or recurrence authority.

## Rust validation

An isolated Rust 1.85 toolchain compiled the updated workspace. All 4
`orthad-arithmetic` tests, all 23 `orthad-core` tests, and both compile-fail
doctests passed with zero failures. The doctest build emitted no
`self_emitted_tick` warning.

The updated OI-2 workspace passed on the target with Rust 1.77.0:

```bash
cd orthad-engine
cargo test --workspace --all-targets
cargo test --workspace --doc
```

All 4 `orthad-arithmetic` unit tests, all 23 `orthad-core` unit tests, and both
compile-fail doctests passed with zero failures and zero warnings. The complete
target evidence is retained at
`../offline-dev-validation/OI2_RUST_1_77_TARGET_RESULTS_20260718.md`. The same
run passed CP0 through CP20 and both offline validation suites. OI-2 is accepted
and M2 is closed.
