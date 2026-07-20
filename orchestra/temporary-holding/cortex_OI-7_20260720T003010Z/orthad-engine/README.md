# Orthad OI-1 through OI-6 engine workspace

This workspace implements the OI-1 core, OI-2 exact read-only view contract,
OI-3 exact persistence, OI-4 read-only Cortex port, and OI-5 world-admission
mechanism beside the frozen CP0 through CP20 package. OI-6 adds only a
full-engine characterization example here; its compact deep validator remains
outside the workspace. The engine begins from the
complete retained state:

```text
LiftedState = (
    Xi,
    P,
    OmegaPlus,
    OmegaMinus,
    TransferPlusToMinus,
    TransferMinusToPlus,
)
```

The production transition is `LiftedState::tick(&self, workspace)`. There is no
operator parameter. `Xi_t` self-emits one `B`, `Q`, or `L`; every candidate
component is computed from the same immutable pre-tick state. A `B` structural
update uses `q_t` while custody advances in the same atomic candidate.

## Crates

- `orthad-arithmetic`: internal arbitrary-width natural, integer, rational, and
  Gaussian-rational arithmetic with canonical normalization.
- `orthad-read-contract`: execution-free, persistence-free exact query,
  binding, value, observation, error, and source capability types.
- `orthad-core`: exact word custody, six-component lifted state, atomic tick,
  `OrthadCanonicalV1` SHA-256 fingerprint, provisioning workspace, receipts,
  deterministic runner, and typed exact point, relation, chart, and transfer
  queries bound to one state version and fingerprint. Its persistence module
  adds full-state snapshot/restore, an append-only CP12 extension boundary, and
  independent residency without a primitive input.
- `cortex-port`: gameplay-facing immutable read port. Its production
  dependency graph ends at `orthad-read-contract` and exact arithmetic; it has
  no dependency on `orthad-core`, runner, persistence, primitive receipts, or
  component accessors.
- `cortex-world-admission`: versioned admission validation and transactional
  world-candidate publication over the read-only port. It has no dependency on
  `orthad-core`, exposes no Orthad execution capability, and ships with an
  empty production policy registry.

All five crates have no third-party dependencies. The workspace targets Rust
1.77 and supports `no_std` plus `alloc` in its library code.

## Validation

```bash
cargo test --workspace --all-targets
cargo test --workspace --doc
```

The release-mode full-state characterization surface is:

```bash
cargo run --release -p orthad-core --example oi6_characterize -- 1000
```

It executes the ordinary exact public tick and reports observations only. It
does not define a performance budget or alternate recurrence.

The Rust tests cover the initial fingerprint, pre-tick first `B`, first `Q`,
first `L`, post-`L B`, post-`L Q`, second `L`, exact CP4 word packing,
provisioning rollback and retry, runner composition, the accepted 10,000-tick
custody oracle, exhaustive finite exact-view checks, golden persistence
round-trips, semantic corruption rejection, continuation, and residency
controls. OI-4 adds dependency-cut, stale-binding, typed-observation,
source-substitution, and query-cadence controls plus compile-fail checks for an
advancement method, host-input query argument, and source accessor.
OI-5 adds empty-registry, exact-identity, cause, participant, provisioning,
rollback, staged-publication, deterministic-replay, and dependency-cut
controls. Synthetic admission policies exist only in test code; there is no
production world mapping.

The existing `../qbl-engine-cp20/` workspace remains the unchanged regression
substrate. OI-1 does not rewrite its ABI, assembly, snapshots, tests, or
historical manifests. The frozen CP12 bytes are not rewritten; OI-3 appends a
length-delimited full-Orthad block and returns the exact prefix to the existing
decoder. Offline development and differential-validation tools remain outside
this workspace and are not engine dependencies.

## OI-7 first-L research example

The nonproduction first-L relation/QGT probe is available as:

```bash
cargo run --release -p orthad-core --example oi7_first_l_qgt_probe -- \
  103 ../research/first-l-qgt-probe/results/rust-engine
```

It uses the ordinary self-emitted `LiftedState::tick` path and does not accept
an operator. The independent exact companion, tables, notebook, figures, and
scope statement are under `../research/first-l-qgt-probe/`.
