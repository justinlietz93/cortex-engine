# OI-6 Rust 1.77 target results

**Date supplied:** 2026-07-18  
**Target:** Acer Aspire A315-24P  
**Package:** `cortex_OI-6_20260718T213229Z`  
**Result:** engine workspace and full-state characterization PASS, no warnings reported

The target operator ran the complete Rust workspace and the OI-6 full-state
characterization surface:

```bash
cd orthad-engine
cargo test --workspace --all-targets
cargo test --workspace --doc
cargo run --release -p orthad-core --example oi6_characterize -- 1000
```

## Test results

| Crate or target | Passed |
|---|---:|
| `cortex-port` unit tests | 3 |
| `cortex-world-admission` unit tests | 8 |
| `orthad-arithmetic` unit tests | 4 |
| `orthad-core` unit tests | 41 |
| `orthad-read-contract` unit tests | 3 |
| `oi6_characterize` example test target | 0, compiled and executed successfully |
| **Unit-test total** | **59** |

| Doctest crate | Compile-fail controls passed |
|---|---:|
| `cortex-port` | 3 |
| `cortex-world-admission` | 2 |
| `orthad-core` | 2 |
| **Doctest total** | **7** |

## Full exact-state characterization

The release-mode example produced:

```text
ticks = 1000
B = 590
Q = 404
L = 6
active_points = 47
completed_layers = 6
completed_points = 557
packed_word_bytes = 250
canonical_bytes = 54163
fingerprint = c9c2174eff88b6c0e4cfb7ec7acffe06b664e6917a8ad7082b16d325b3441332
elapsed_seconds = 0.694610161
ticks_per_second = 1439.656
```

This observation characterizes the full exact public `LiftedState::tick` path
for that target and prefix. It is not a compact-oracle throughput result,
latency budget, capacity guarantee, or authorization to change representation.

## Standalone deep validation

The target operator separately ran
`oi6_deep_release_validation.sh`. The independent Rust and fresh C paths both
executed 1,000,000,000 ticks and reproduced the two accepted artifact hashes
and all 26 L checkpoints exactly. The independent Rust path observed
212,299,168.670 aggregate ticks per second; the fresh C path observed
186,885,863.816 aggregate ticks per second.

That run exposed one inert `unused_assignments` warning in the offline Rust
validator. The corrected package removes the assignment and promotes all
standalone Rust warnings to errors. A corrected-container rerun is required to
close warning-free release confirmation.

These results do not populate the empty production world-policy registry or
ratify a gameplay mapping.
