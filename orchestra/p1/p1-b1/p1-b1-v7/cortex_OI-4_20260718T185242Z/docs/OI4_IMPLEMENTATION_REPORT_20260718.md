# OI-4 implementation report

**Date:** 2026-07-18  
**Checkpoint:** OI-4  
**Decision:** ADR-0019  
**Implementation status:** complete; Rust 1.77 target confirmation pending

## Outcome

OI-4 adds a read-only Cortex integration port without adding Orthad execution,
persistence, primitive, or host-scheduling capability to the gameplay-facing
dependency graph.

The Rust workspace adds:

```text
orthad-read-contract
cortex-port
```

`orthad-read-contract` owns the versioned typed query, value, binding,
observation, error, and read-source contract. `orthad-core` implements that
contract for a validated committed `LiftedState` by translating the accepted
OI-2 exact query surface.

`cortex-port` depends only on `orthad-read-contract`. Its transitive production
dependency graph reaches exact arithmetic but not `orthad-core`. The port
stores a private immutable read-source reference and one complete version and
fingerprint binding. It exposes only `bind`, `bind_at`, `binding`, and
`observe`.

It has no tick, runner, primitive, primitive word, receipt, component setter,
snapshot, residency, world intent, host time, frame, job, or asset-completion
surface.

## Exact observation contract

Read contract version 1 carries checked `u64` layer and point ordinals and all
thirteen exact OI-2 query variants. Each response contains the contract
version, state version, state fingerprint, normalized query, and a matching
typed value.

Construction rejects a query/value substitution. Port publication rejects a
stale expected version or fingerprint. Observation returns reject a source
that substitutes the binding or query. Plus and minus transfer sources remain
type-distinct.

Queries execute no tick and publish no state. Query cadence is observational:
interleaving exact reads between explicitly requested ticks produces the same
version, fingerprint, and operator prefix as uninterrupted execution.

## Proxy retirement

The active integration surface is now `cortex-port::CortexReadPort`. The
`InertXiPort` and legacy `NotDerived` enum inside the frozen
`qbl-engine-cp20` package remain unchanged only so the CP7 through CP20
regression baseline stays executable. They are not an active source or a
permitted dependency of the OI-4 workspace.

No global world query whitelist or domain mapping is introduced. Those remain
outside OI-4 under ADR-0013 and ADR-0007.

## Verification implemented

The Rust controls add:

- 3 `orthad-read-contract` tests for exact binding identity, typed direction,
  and query/value substitution;
- 3 `cortex-port` tests for binding, stale identity, and hostile source
  substitution;
- 5 `orthad-core` integration tests covering all thirteen queries, read-only
  behavior, stale binding, cadence independence, invalid indices, and the
  dependency cut; and
- 3 compile-fail port controls proving no advancement method, host-input query
  argument, or source accessor exists.

The independent offline OI-4 model passes 12 of 12 controls and locks:

```text
read_contract_version = 1
queries_executed = 25530
normalized_port_observations = 25530
normalized_port_sha256 = 1a2d1b0b5830512c83d98836f6928dbc373c94af40940cecbea7032d7095dd9a
```

The offline model remains entirely outside `orthad-engine/` and has no runtime
or engine authority.

## Validation status

An isolated Rust 1.85 toolchain compiled the updated workspace with no
warnings. The local results are:

```text
cortex-port                 3 passed
orthad-arithmetic           4 passed
orthad-core                40 passed
orthad-read-contract        3 passed
compile-fail doctests       5 passed
```

The unchanged CP0 through CP20 native `make check` suite and Rust workspace
also pass. The OI-1, OI-2, OI-3, and OI-4 offline suites pass at 12 of 12, 11
of 11, 10 of 10, and 12 of 12 controls respectively.

The accepted OI-3 Rust 1.77, M3, CP0 through CP20, and prior offline evidence is
recorded at
`../offline-dev-validation/OI3_RUST_1_77_TARGET_RESULTS_20260718.md`.

OI-4 target confirmation requires:

```bash
cd orthad-engine
cargo test --workspace --all-targets
cargo test --workspace --doc
```

The Rust 1.77 run should report 3, 4, 40, and 3 unit tests by crate, plus 5
compile-fail doctests, with no warnings.
