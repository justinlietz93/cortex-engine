# CP17.1 hotfix

## Defect

The `phase-return` test module imported `phase_completions`, but the crate manifest
did not declare the corresponding test-only path dependency. Native CP17 validation
passed, while `cargo test --workspace` failed with Rust error `E0432`.

## Correction

`crates/phase-return/Cargo.toml` now declares:

```toml
[dev-dependencies]
phase-completions = { path = "../phase-completions" }
```

The dependency is used only by CP17 tests. Production code, runtime dependency
surfaces, native code, ABIs, snapshots, and causal semantics are unchanged.
