# OI-5 Rust 1.77 target results

**Date supplied:** 2026-07-18  
**Toolchain:** `rustc 1.77.0 (aedd173a2 2024-03-17)`  
**Result:** PASS, no warnings reported

The target operator ran:

```bash
cd orthad-engine
cargo test --workspace --all-targets
cargo test --workspace --doc
```

Unit-test results:

| Crate | Passed |
|---|---:|
| `cortex-port` | 3 |
| `cortex-world-admission` | 8 |
| `orthad-arithmetic` | 4 |
| `orthad-core` | 41 |
| `orthad-read-contract` | 3 |
| **Total** | **59** |

Doctest results:

| Crate | Compile-fail controls passed |
|---|---:|
| `cortex-port` | 3 |
| `cortex-world-admission` | 2 |
| `orthad-core` | 2 |
| **Total** | **7** |

This result closes OI-5 target confirmation. It does not ratify a production
world policy; `EmptyPolicyRegistry` remains the only production registry.
