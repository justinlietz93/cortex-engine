# Orthad OI-1 core and OI-2 exact views

This workspace implements the OI-1 core and OI-2 exact read-only view contract
beside the frozen CP0 through CP20 package. It begins from the complete retained
state:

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
- `orthad-core`: exact word custody, six-component lifted state, atomic tick,
  `OrthadCanonicalV1` SHA-256 fingerprint, provisioning workspace, receipts,
  deterministic runner, and typed exact point, relation, chart, and transfer
  queries bound to one state version and fingerprint.

Both crates have no third-party dependencies. The workspace targets Rust 1.77
and supports `no_std` plus `alloc` in its library code.

## Validation

```bash
cargo test --workspace --all-targets
cargo test --workspace --doc
```

The Rust tests cover the initial fingerprint, pre-tick first `B`, first `Q`,
first `L`, post-`L B`, post-`L Q`, second `L`, exact CP4 word packing,
provisioning rollback and retry, runner composition, the accepted 10,000-tick
custody oracle, and exhaustive finite exact-view checks with negative controls.

The existing `../qbl-engine-cp20/` workspace remains the unchanged regression
substrate. OI-1 does not rewrite its ABI, assembly, snapshots, tests, or
historical manifests. Offline development and differential-validation tools
remain outside this workspace and are not engine dependencies.
