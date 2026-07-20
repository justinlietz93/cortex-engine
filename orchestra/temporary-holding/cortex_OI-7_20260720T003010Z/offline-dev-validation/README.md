# Offline development and validation

This directory is intentionally outside `orthad-engine/`. Nothing here is an
engine dependency, Cargo build input, linked component, runtime surface, or
source of recurrence authority.

- `oi1_reference.py` is an independent exact-integer and exact-rational oracle
  used only for offline differential validation.
- `oi2_view_reference.py` is an independent ADR-0017 view model used to
  exhaust finite point, relation, chart, transfer, receipt, and negative
  controls.
- `oi3_persistence_reference.py` independently encodes, decodes, corrupts, and
  continues ADR-0018 snapshots and locks their exact hashes.
- `oi4_cortex_port_reference.py` independently models the ADR-0019 immutable
  binding and exact Cortex read surface, including stale, primitive, host-input,
  mutation, and cadence negative controls.
- `oi5_world_admission_reference.py` independently models the ADR-0020
  versioned admission transaction, empty production registry, rollback, and
  synthetic test-only replay controls.
- `oi6_compact_deep_validator.rs` independently reproduces the accepted v22
  one-billion-tick aggregate fields and all 26 L checkpoints. It is not an
  engine component and does not claim full map materialization at that depth.
- `oi6_deep_release_validation.sh` compiles the independent Rust validator and
  accepted C source into a temporary directory, runs both deep paths, and
  rejects any compiler warning, field difference, or checkpoint difference.
- `OI1_RUST_1_77_TARGET_RESULTS_20260718.md` records the native Rust target
  result supplied for the timestamped OI-1 package.
- `OI2_RUST_1_77_TARGET_RESULTS_20260718.md` records the warning-free Rust 1.77,
  CP0 through CP20, and offline validation result that closed M2.
- `OI3_RUST_1_77_TARGET_RESULTS_20260718.md` records the warning-free Rust 1.77,
  CP0 through CP20, and three-suite result that closed M3.
- `OI4_RUST_1_77_TARGET_RESULTS_20260718.md` records the warning-free Rust 1.77
  result that closed OI-4 target confirmation.
- `OI5_RUST_1_77_TARGET_RESULTS_20260718.md` records the warning-free Rust 1.77
  result that closed OI-5 target confirmation.
- `OI6_DEEP_RELEASE_RESULTS_20260718.md` records the deep artifact hashes,
  reproduction contract, and rebuilt-container validation commands.
- `OI6_RUST_1_77_TARGET_RESULTS_20260718.md` records the warning-free OI-6
  workspace, doctest, example-target, and full-state characterization result.

Run the optional offline oracle from the repository root:

```bash
python3 offline-dev-validation/oi1_reference.py
python3 offline-dev-validation/oi2_view_reference.py
python3 offline-dev-validation/oi3_persistence_reference.py
python3 offline-dev-validation/oi4_cortex_port_reference.py
python3 offline-dev-validation/oi5_world_admission_reference.py
bash offline-dev-validation/oi6_deep_release_validation.sh
```

Production and target validation for the engine itself remain the Rust
commands documented inside `orthad-engine/`.
