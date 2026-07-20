# OI-1 Rust 1.77 target result

**Date:** 2026-07-18  
**Source package:** `cortex_OI-1_20260718T143330Z.zip`  
**Toolchain:** Rust 1.77.0 (`aedd173a2`, 2024-03-17)  
**Result:** PASS

The user executed these commands from `orthad-engine/`:

```bash
cargo test --workspace --all-targets
cargo test --workspace --doc
```

Results:

| Surface | Passed | Failed | Ignored | Result |
|---|---:|---:|---:|---|
| `orthad-arithmetic` unit tests | 4 | 0 | 0 | PASS |
| `orthad-core` unit tests | 14 | 0 | 0 | PASS |
| `orthad-arithmetic` doctests | 0 | 0 | 0 | PASS |
| `orthad-core` compile-fail doctest | 1 | 0 | 0 | PASS |

The doctest build emitted one non-failing `dead_code` warning for the internal
`PrimitiveState::self_emitted_tick` test helper. No Rust source was changed in
response to that warning.
