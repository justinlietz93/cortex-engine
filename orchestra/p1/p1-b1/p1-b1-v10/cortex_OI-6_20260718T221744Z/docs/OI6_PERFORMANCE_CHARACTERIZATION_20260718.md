# OI-6 performance characterization

**Date:** 2026-07-18  
**Status:** descriptive evidence, not a budget

## Two deliberately different measurements

OI-6 keeps aggregate deep recurrence and the full lifted engine separate.

The offline deep validator measures the compact aggregate fields accepted by
the v22 billion-tick oracle. It is suitable for a one-billion-tick drift gate,
but it is not the engine and cannot establish the cost of full exact state.

The engine example runs ordinary `LiftedState::tick` transitions, including
the retained word, exact point hierarchy, all six logical components,
validation, and canonical fingerprint publication:

```bash
cd orthad-engine
cargo run --release -p orthad-core --example oi6_characterize -- 1000
```

The tick count is explicit. The example reports B/Q/L counts, active and
completed points, packed-word bytes, canonical encoding bytes, final
fingerprint, elapsed time, and observed ticks per second.

## Interpretation rules

- A compact-validator throughput number is never reported as full-engine
  throughput.
- A local full-engine observation is not a latency SLO or capacity guarantee.
- Host, compiler, thermal state, allocator, and requested prefix must accompany
  any retained measurement.
- No observation authorizes a bit-window selector, zero-byte views, tiered
  persistence, dropped canonical component, or altered fingerprint encoding.
- Optimization requires a superseding ADR and exact positive and negative
  controls.

The accepted C aggregate runner was freshly rebuilt during the repackaging
check and completed one billion ticks in 5.201654803 seconds on that container,
or 192,246,513 observed aggregate ticks per second. This number characterizes
only that compact validation run.

On the Acer target, the independent Rust compact validator completed one
billion ticks in 4.710334036 seconds, or 212,299,168.670 observed aggregate
ticks per second. The freshly built C path completed the same prefix in
5.350859501 seconds, or 186,885,863.816 observed aggregate ticks per second.
Both produced the accepted JSON and checkpoint hashes. These remain compact
aggregate-validator measurements, not full-engine measurements.

On the Acer Aspire A315-24P target, the release-mode full exact engine example
completed 1,000 ticks in 0.694610161 seconds, or 1,439.656 observed ticks per
second. Its resulting state was:

```text
B = 590
Q = 404
L = 6
active_points = 47
completed_layers = 6
completed_points = 557
packed_word_bytes = 250
canonical_bytes = 54163
fingerprint = c9c2174eff88b6c0e4cfb7ec7acffe06b664e6917a8ad7082b16d325b3441332
```

The characterization example compiled through `cargo test --workspace
--all-targets` and executed through the release command. This target-local
measurement changes no architecture authority or accepted budget.
