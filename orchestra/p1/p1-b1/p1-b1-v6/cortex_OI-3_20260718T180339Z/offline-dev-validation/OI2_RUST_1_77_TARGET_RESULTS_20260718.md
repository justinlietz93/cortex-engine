# OI-2 Rust 1.77 target validation

**Date supplied:** 2026-07-18  
**Validated package:** `cortex_OI-2_20260718T172400Z`  
**Target toolchain:** `rustc 1.77.0 (aedd173a2 2024-03-17)`  
**Verdict:** PASS, zero warnings

The target commands were:

```bash
cd orthad-engine
cargo test --workspace --all-targets
cargo test --workspace --doc
```

Results:

- `orthad-arithmetic`: 4 passed, 0 failed;
- `orthad-core`: 23 passed, 0 failed;
- `orthad-core` compile-fail doctests: 2 passed, 0 failed;
- no compiler or doctest warnings.

The same supplied validation run also passed:

- the complete native CP0 through CP20 `make check` suite;
- the CP0 through CP20 Rust workspace tests and doctests;
- the OI-1 offline oracle, 12 of 12 controls;
- the OI-2 offline view oracle, 11 of 11 controls.

This closes M2 and establishes the accepted input baseline for OI-3.
