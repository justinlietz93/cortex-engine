# CP17.1 hotfix report

## Trigger

Acer target validation found Rust error `E0432` in the `phase-return` test module:
`phase_completions` was imported without being declared as a test dependency.

## Correction

Added the local `phase-completions` crate under `[dev-dependencies]` in
`crates/phase-return/Cargo.toml`.

## Scope

No runtime code, native code, ABI, state schema, persistence encoding, or causal
behavior changed.

## Validation

The corrected archive is required to pass the complete CP17.1 target script,
including native regressions, sanitizers, Rust workspace tests, CLI scenarios, and
benchmarks.
