# OI-3 Rust 1.77 target results

**Date:** 2026-07-18  
**Accepted package:** `cortex_OI-3_20260718T180339Z`  
**Toolchain:** `rustc 1.77.0 (aedd173a2 2024-03-17)`  
**Verdict:** PASS, no warnings

The supplied target transcript records:

- `cargo test --workspace --all-targets`: PASS;
- `orthad-arithmetic`: 4 passed;
- `orthad-core`: 35 passed;
- `cargo test --workspace --doc`: 2 compile-fail doctests passed;
- CP0 through CP20 `make check`: PASS;
- CP0 through CP20 Rust workspace tests and doctests: PASS;
- OI-1 offline validation: 12 of 12;
- OI-2 offline validation: 11 of 11; and
- OI-3 offline validation: 10 of 10.

No Rust warning appears in the supplied transcript. This closes M3 for the
accepted OI-3 package.
